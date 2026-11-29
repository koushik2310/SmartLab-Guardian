// kpm.c
// 4x4 Matrix Keypad Driver for LPC2148

#include <LPC214x.h>
#include "types.h"
#include "defines.h"
#include "delay.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"

// Keypad lookup table
// Rows represent keypad rows and columns represent keypad columns
u8 kpmLUT[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

/*
   Initialize the 4x4 keypad.

   P1.16-P1.19 : Row lines (outputs)
   P1.20-P1.23 : Column lines (inputs)

   Rows are configured as outputs.
   Columns remain inputs and should stay HIGH when no key is pressed.
*/
void InitKPM(void)
{
    // Configure all four row pins as outputs
    WRITENIBBLE(IODIR1, ROW0, 0x0F);

    // Column pins are inputs by default (assuming no prior configuration)
}

/*
   Check whether any keypad column is LOW.

   If a key is pressed, its row and column become connected.
   Returns 0 when a key is detected, otherwise returns 1.
*/
u8 ColScan(void)
{
    u8 t;

    // Read all four column pins
    // A value less than 15 means at least one column is LOW
    t = (READNIBBLE(IOPIN1, COL0) < 15) ? 0 : 1;

    return t;
}

/*
   Identify the row in which a key is pressed.

   One row is driven LOW at a time.
   The remaining rows are driven HIGH.
   The pressed key pulls its corresponding column LOW.
*/
u8 RowCheck(void)
{
    u8 r;

    for(r = 0; r < 4; r++)
    {
        // Drive the selected row LOW and other rows HIGH
        WRITENIBBLE(IOPIN1, ROW0, ~(1U << r));

        // Check whether a key is pressed in this row
        if(!ColScan())
            break;
    }

    // Return all rows to LOW, as in the original code
    WRITENIBBLE(IOPIN1, ROW0, 0);

    return r;
}

/*
   Identify the column in which a key is pressed.

   Returns the column index from 0 to 3.
*/
u8 ColCheck(void)
{
    u8 c;

    for(c = 0; c < 4; c++)
    {
        // Check whether the current column is LOW
        if(READBIT(IOPIN1, COL0 + c) == 0)
            break;
    }

    return c;
}

/*
   Scan the keypad and return the pressed key.

   1. Wait for a key press.
   2. Identify the pressed row.
   3. Identify the pressed column.
   4. Return the corresponding character from the lookup table.
*/
u8 KeyScan(void)
{
    u8 r, c, keyV;

    // Wait until any keypad key is pressed
    while(ColScan());

    // Identify the pressed row
    r = RowCheck();

    // Identify the pressed column
    c = ColCheck();

    // Get the key character from the lookup table
    keyV = kpmLUT[r][c];

    return keyV;
}

/*
   Read a multi-digit number from the keypad.

   Numeric keys are accumulated into a number.
   C clears the LCD.
   Any non-numeric key terminates number entry.
*/
u32 ReadNum(void)
{
    u32 keyV, sum = 0;

    while(1)
    {
        keyV = KeyScan();

        // Check whether the pressed key is a digit
        if((keyV >= '0') && (keyV <= '9'))
        {
            // Append the digit to the number
            sum = (sum * 10) + (keyV - '0');

            // Display the entered number on the second LCD line
            CmdLCD(GOTO_LINE2_POS0);
            U32LCD(sum);

            // Wait until the key is released
            while(ColScan() == 0);
        }
        else
        {
            // Clear LCD if C is pressed
            if(keyV == 'C')
            {
                CmdLCD(CLEAR_LCD);
            }

            // Wait until the key is released
            while(ColScan() == 0);

            // Stop number entry
            break;
        }
    }

    return sum;
}

/*
   Read a number using call-by-reference.

   num     : Pointer to the number being entered
   lastKey : Pointer to store the last pressed key

   Numeric keys are appended to the existing value.
*/
void ReadNum2(u32 *num, u8 *lastKey)
{
    while(1)
    {
        // Read a key and store it through the pointer
        *lastKey = KeyScan();

        // Check whether the key is a digit
        if((*lastKey >= '0') && (*lastKey <= '9'))
        {
            // Append the digit to the number
            *num = (*num * 10) + (*lastKey - '0');

            // Display the updated number
            CmdLCD(GOTO_LINE2_POS0);
            U32LCD(*num);

            // Wait until the key is released
            while(ColScan() == 0);
        }
        else
        {
            // Clear LCD if C is pressed
            if(*lastKey == 'C')
            {
                CmdLCD(CLEAR_LCD);
            }

            // Wait until the key is released
            while(ColScan() == 0);

            // Stop number entry
            break;
        }
    }
}

/*
   Read one keypad key and wait for its release.

   Returns the pressed key after release and debounce delay.
*/
u8 GetKeyPressed(void)
{
    u8 key;

    // Read the pressed key
    key = KeyScan();

    // Wait until the key is released
    while(ColScan() == 0);

    // Small delay for switch debounce
    delay_ms(20);

    return key;
}
