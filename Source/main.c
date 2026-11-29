#include <LPC214X.H>
#include "defines.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "pwd.h"
#include "rc5.h"
#include "rtc_change.h"

/* Device and buzzer pin definitions */
#define DEVICE1 4  //P0.4
#define DEVICE2 5  //P0.5
#define BUZZER  30 //P0.30

/*
   DEVICE1 and DEVICE2 are active-LOW LEDs/devices.

   GPIO output LOW  = Device ON
   GPIO output HIGH = Device OFF

   BUZZER operation is based on its existing hardware connection.
*/


/* Lab working time variables */
u8 lab_start_hour = 9;
u8 lab_start_min  = 0;

u8 lab_end_hour   = 17;
u8 lab_end_min    = 0;


/* RTC display control */
u8 rtc_display_enable = 1;
u32 previous_sec = 60;


/* RTC time and date variables */
s32 hour, min, sec, date, month, year, day;


/* Interrupt request flags */
volatile unsigned int rtc_edit_request  = 0;
volatile unsigned int emergency_request = 0;


/* RC5 remote received data */
unsigned int address, command, toggle;


/*------------------------------------------------
  EINT0 ISR - Emergency Switch

  Active-LOW switch connected to P0.1.

  Switch pressed  = LOW
  Falling edge    = Interrupt generated

  ISR only sets the emergency request flag.
------------------------------------------------*/
void EINT0_ISR(void) __irq
{
    emergency_request = 1;

    /* Clear EINT0 interrupt flag */
    EXTINT = (1 << 0);

    /* Acknowledge VIC interrupt */
    VICVectAddr = 0;
}


/*------------------------------------------------
  Initialize EINT0

  P0.1 configured as EINT0.
  Active-LOW switch triggers falling-edge interrupt.
------------------------------------------------*/
void init_EINT0(void)
{
		/* Configure P0.1 as EINT0 (Function 11) */
		PINSEL0 &= ~(3U << 2);       // Clear P0.1 function-selection bits
		PINSEL0 |=  (1U << 2);       // Select EINT0 function (as configured)

		/* Configure EINT0 for falling-edge detection */
		EXTMODE  |=  (1U << 0);      // Enable edge-sensitive interrupt for EINT0
		EXTPOLAR &= ~(1U << 0);      // Select falling edge (HIGH to LOW)

		/* Clear any pending EINT0 interrupt */
		EXTINT = (1U << 0);

		/* Configure VIC for EINT0 (Interrupt Channel 14) */
		VICIntSelect &= ~(1U << 14); // Select IRQ mode for EINT0
		VICVectAddr0 = (unsigned long)EINT0_ISR; // Set ISR address in VIC vector slot 0
		VICVectCntl0 = (1U << 5) | 14; // Enable vector slot 0 and assign channel 14

		/* Enable EINT0 interrupt in VIC */
		VICIntEnable |= (1U << 14);
}


/*------------------------------------------------
  Emergency Mode

  Turns OFF both active-LOW devices.
  Activates buzzer and displays emergency message.
------------------------------------------------*/
void EmergencyMode(void)
{
    /* HIGH output turns OFF active-LOW devices */
    IOSET0 = (1 << DEVICE1) | (1 << DEVICE2);

    /* Activate buzzer */
    IOSET0 = (1 << BUZZER);

    CmdLCD(CLEAR_LCD);
    StrLCD("EMERGENCY");

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("ALL DEVICES OFF");
}


/*------------------------------------------------
  EINT2 ISR - RTC Editing Switch

  Active-LOW switch connected to P0.7.

  Switch pressed  = LOW
  Falling edge    = RTC edit interrupt

  ISR only sets the RTC edit request flag.
------------------------------------------------*/
void EINT2_ISR(void) __irq
{
    rtc_edit_request = 1;

    /* Clear EINT2 interrupt flag */
    EXTINT = (1 << 2);

    /* Acknowledge VIC interrupt */
    VICVectAddr = 0;
}


/*------------------------------------------------
  Initialize EINT2

  P0.7 configured as EINT2.
  Active-LOW switch triggers falling-edge interrupt.
------------------------------------------------*/
void init_EINT2(void)
{
    /* Configure P0.7 as EINT2 (Function 11) */
		PINSEL0 &= ~(3U << 14);          // Clear P0.7 function-selection bits (15:14)
		PINSEL0 |=  (3U << 14);          // Select EINT2 function

		/* Configure EINT2 for falling-edge triggering */
		EXTMODE  |=  (1U << 2);          // Enable edge-sensitive interrupt
		EXTPOLAR &= ~(1U << 2);          // Select falling edge (HIGH to LOW)

		/* Clear any pending EINT2 interrupt */
		EXTINT = (1U << 2);

		/* Configure VIC for EINT2 (Interrupt Channel 16) */
		VICIntSelect &= ~(1U << 16);     // Select IRQ mode for EINT2
		VICVectAddr2 = (unsigned long)EINT2_ISR; // Assign ISR to VIC vector slot 2
		VICVectCntl2 = (1U << 5) | 16;  // Enable vector slot 2 and assign channel 16

		/* Enable EINT2 interrupt in VIC */
		VICIntEnable |= (1U << 16);
}


/*------------------------------------------------
  Check Lab Working Time

  Returns 1 = Lab OPEN
  Returns 0 = Lab CLOSED

  Converts current time and lab timings into minutes.
------------------------------------------------*/
u8 CheckWorkingTime(void)
{
    u32 current_time, start_time, end_time;

    GetRTCTimeInfo(&hour, &min, &sec);

    current_time = (hour * 60) + min;
    start_time = (lab_start_hour * 60) + lab_start_min;
    end_time = (lab_end_hour * 60) + lab_end_min;

    if((current_time >= start_time) &&
       (current_time < end_time))
    {
        return 1;
    }

    return 0;
}


/*------------------------------------------------
  Initialize Devices

  DEVICE1 and DEVICE2 are active-LOW.
  Initially both devices are turned OFF.
------------------------------------------------*/
void InitDEVICES(void)
{
    /* Configure GPIO pins as outputs */
    IODIR0 |= (1 << DEVICE1) | (1 << DEVICE2);
    IODIR0 |= (1 << BUZZER);

    /* HIGH = OFF for active-LOW devices */
    IOSET0 = (1 << DEVICE1) | (1 << DEVICE2);

    /* Buzzer initial state */
    IOCLR0 = (1 << BUZZER);
}


/*------------------------------------------------
  Display Lab Status

  Lab OPEN:
      Display device ON/OFF status.

  Lab CLOSED:
      Turn OFF both devices and display LAB CLOSED.
------------------------------------------------*/
void DisplayLabStatus(void)
{
    CmdLCD(CLEAR_LCD);

    if(CheckWorkingTime())
    {
        StrLCD("LAB OPEN");

        CmdLCD(GOTO_LINE2_POS0);

        /* LOW means device ON */
        if(READBIT(IOPIN0, DEVICE1) == 0)
            StrLCD("D1 ON ");
        else
            StrLCD("D1 OFF");

        if(READBIT(IOPIN0, DEVICE2) == 0)
            StrLCD(" D2  ON");
        else
            StrLCD(" D2 OFF");
    }

    if(!CheckWorkingTime())
    {
        /* Turn OFF both active-LOW devices */
        IOSET0 = (1 << DEVICE1) | (1 << DEVICE2);

        StrLCD("LAB CLOSED");

        delay_s(1);
        CmdLCD(CLEAR_LCD);
    }
}


/*------------------------------------------------
  RC5 Remote Device Control

  Device control is permitted only during lab hours.

  D1_ON  = Device 1 ON
  D1_OFF = Device 1 OFF
  D2_ON  = Device 2 ON
  D2_OFF = Device 2 OFF

  LOW  = ON
  HIGH = OFF
------------------------------------------------*/
void RC5_DeviceControl(void)
{
    /* Check lab working time */
    if(!CheckWorkingTime())
        return;

    /* Device 1 control */
    if(command == D1_ON)
    {
        IOCLR0 = (1U << DEVICE1);
    }
    else if(command == D1_OFF)
    {
        IOSET0 = (1U << DEVICE1);
    }

    /* Device 2 control */
    if(command == D2_ON)
    {
        IOCLR0 = (1U << DEVICE2);
    }
    else if(command == D2_OFF)
    {
        IOSET0 = (1U << DEVICE2);
    }
    else
    {
        return;
    }
}


/*------------------------------------------------
  MAIN FUNCTION
------------------------------------------------*/
int main(void)
{
    /* Initialize RTC */
    RTC_Init();

    /* Initialize LCD */
    InitLCD();

    /* Initialize keypad */
    InitKPM();

    /* Initialize RC5 IR receiver */
    RC5_Init();

    /* Initialize emergency switch interrupt */
    init_EINT0();

    /* Initialize RTC editing switch interrupt */
    init_EINT2();

    /* Initialize active-LOW devices */
    InitDEVICES();
	
    StrLCD("SMART LAB");
		delay_s(1);
		CmdLCD(CLEAR_LCD);

    /* Password authentication */
    CheckPassword();

    /* Display initial lab status */
    DisplayLabStatus();


    /* Main Super Loop */
    while(1)
    {
        /*----------------------------------------
          1. Emergency operation
          Highest priority
        ----------------------------------------*/
        if(emergency_request)
        {
            emergency_request = 0;

            EmergencyMode();

            /* Remain in emergency mode */
            while(1);
        }


        /*----------------------------------------
          2. RTC editing operation
          Activated by active-LOW EINT2 switch
        ----------------------------------------*/
        if(rtc_edit_request)
        {
            rtc_edit_request = 0;

            /* Enable RTC display after editing */
            rtc_display_enable = 1;

            RTC_EditMode(&lab_start_hour,
                         &lab_start_min,
                         &lab_end_hour,
                         &lab_end_min);

            /* Display updated lab status */
            DisplayLabStatus();
        }


        /*----------------------------------------
          3. RC5 remote control operation
        ----------------------------------------*/
        if(RC5_GetCommand(&address, &command, &toggle))
        {
            /* Stop RTC display after remote operation */
            rtc_display_enable = 0;

            /* Control devices using received command */
            RC5_DeviceControl();

            /* Display updated device status */
            DisplayLabStatus();
        }


        /*----------------------------------------
          4. RTC time display

          Display RTC only when enabled.
          Update LCD when seconds change.
        ----------------------------------------*/
        if(rtc_display_enable)
        {
            GetRTCTimeInfo(&hour, &min, &sec);

            if(sec != previous_sec)
            {
                previous_sec = sec;

                DisplayRTCTime(hour, min, sec);
            }
        }
    }
}
