
// rc5.c
// RC5 Infrared Remote Control Receiver Driver for LPC2148

#include <LPC214X.H>
#include "rc5.h"
#include "delay.h"

// TSOP1738 receiver output connected to P0.20
#define TSOP_PIN  20

// Read the current logic level of the TSOP receiver output
// 0 = Infrared signal detected
// 1 = Idle state
#define RC5_PIN   ((IO0PIN >> TSOP_PIN) & 1)

// RC5 protocol timing values (in microseconds)
#define RC5_T     1778    // Duration of one complete bit
#define RC5_H     889     // Half-bit duration
#define RC5_Q     444     // Quarter-bit duration
#define STEP_US   20      // Delay interval used while checking signal edges

/*
   Variables used to identify repeated RC5 frames.

   RC5 uses a toggle bit to distinguish a new key press
   from a key that is being held down.
*/
static unsigned int last_address = 0;
static unsigned int last_command = 0;
static unsigned int last_toggle = 0;
static unsigned char previous_key_valid = 0;

/*
   Initialize the RC5 infrared receiver.

   P0.20 is configured as GPIO input.
   The TSOP1738 output is connected to this pin.
*/
void RC5_Init(void)
{
    // Configure P0.20 as GPIO function (00)
    PINSEL1 &= ~(3U << 8);

    // Configure P0.20 as input
    IO0DIR &= ~(1U << TSOP_PIN);
}

/*
   Wait for a change in the TSOP output signal.

   lvl    : Previous logic level
   max_us : Maximum time to wait for an edge

   Returns:
   1 = Signal edge detected
   0 = Timeout; no edge detected
*/
static unsigned char WaitEdge(unsigned int lvl,
                              unsigned int max_us)
{
    unsigned int t = 0;

    // Continue checking until the maximum waiting time expires
    while(t < max_us)
    {
        // Check whether the TSOP output has changed its logic level
        if(RC5_PIN != lvl)
            return 1;

        // Wait for the next sampling interval
        delay_us(STEP_US);
        t += STEP_US;
    }

    // No signal transition detected within the allowed time
    return 0;
}

/*
   Wait until the TSOP output remains HIGH for approximately 4 ms.

   HIGH indicates that the receiver is in its idle state.
   If the output becomes LOW, restart the idle-time count.
*/
static void WaitIdle(void)
{
    unsigned int t = 0;

    while(t < 4000)
    {
        // LOW indicates an incoming infrared signal
        if(RC5_PIN == 0)
            t = 0;

        // HIGH indicates idle time
        else
            t += STEP_US;

        // Sample the receiver after the specified interval
        delay_us(STEP_US);
    }
}

/*
   Receive and decode one RC5 frame.

   address : Pointer to store the remote address
   command : Pointer to store the received command
   toggle  : Pointer to store the toggle bit

   Returns:
   1 = Valid RC5 frame received
   0 = Invalid or incomplete frame
*/
static unsigned char RC5_Receive(unsigned int *address,
                                 unsigned int *command,
                                 unsigned int *toggle)
{
    unsigned int data = 1;
    unsigned int i, lvl;

    // Wait for the approximate first data-bit sampling position
    delay_us(RC5_T - RC5_Q);

    // Receive all 13 bits of the RC5 frame
    for(i = 0; i < 13; i++)
    {
        // Read the current TSOP output level
        lvl = RC5_PIN;

        // Wait for the next signal transition
        if(!WaitEdge(lvl, RC5_T))
            return 0;

        // Wait for the bit sampling position
        delay_us(RC5_Q);

        // Decode the received Manchester-encoded bit
        if(RC5_PIN == 0)
            data = (data << 1) | 1;
        else
            data = (data << 1);

        // Move to the next bit sampling interval
        delay_us(RC5_H);
    }

    // Validate the first start bit
    if(((data >> 12) & 1) != 1)
        return 0;

    // Extract the toggle bit (bit 11)
    *toggle = (data >> 11) & 1;

    // Extract the 5-bit remote address (bits 10 to 6)
    *address = (data >> 6) & 0x1F;

    // Extract the 6-bit command (bits 5 to 0)
    *command = data & 0x3F;

    // Frame successfully decoded
    return 1;
}

/*
   Check for a new RC5 command.

   address : Pointer to store the received remote address
   command : Pointer to store the received command
   toggle  : Pointer to store the toggle bit

   Returns:
   1 = New valid command received
   0 = No new command or duplicate frame
*/
unsigned char RC5_GetCommand(unsigned int *address,
                             unsigned int *command,
                             unsigned int *toggle)
{
    // TSOP output HIGH means no incoming signal
    if(RC5_PIN == 1)
        return 0;

    // Receive and decode the RC5 frame
    if(RC5_Receive(address, command, toggle))
    {
        // Wait for the receiver to return to idle state
        // Disabled to avoid blocking the main program for 4 ms
        //WaitIdle();

        /*
           Check whether the received frame is identical to
           the previous frame, including its toggle bit.

           Ignore duplicate frames to avoid repeated execution
           of the same remote command.
        */
        if(previous_key_valid &&
           *address == last_address &&
           *command == last_command &&
           *toggle == last_toggle)
        {
            return 0;
        }

        // Store the current frame information
        last_address = *address;
        last_command = *command;
        last_toggle = *toggle;

        // Indicate that a valid previous frame is available
        previous_key_valid = 1;

        // A new command has been received
        return 1;
    }

    // Wait for the receiver to return to idle after an invalid frame
    WaitIdle();

    return 0;
}
