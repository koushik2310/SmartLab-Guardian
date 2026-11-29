
// lcd.c
// 8-bit LCD driver for LPC2148

#include <LPC214x.h>
#include "lcd_defines.h"
#include "defines.h"
#include "types.h"
#include "delay.h"

/*
   Write a byte (command or data) to the LCD.

   RW = 0   : Write operation
   LCD_DATA : LCD data pins D0-D7
   EN       : Enable pulse to latch the byte
*/
void WriteLCD(u8 byte)
{
    // Select LCD write operation
    IOCLR0 = (1U << LCD_RW);

    // Place the 8-bit byte on LCD data pins D0-D7
    WRITEBYTE(IOPIN0, LCD_DATA, byte);

    // Generate enable pulse to latch the data/command
    IOSET0 = (1U << LCD_EN);
    delay_us(1);
    IOCLR0 = (1U << LCD_EN);

    // Allow LCD time to process the byte
    delay_ms(2);
}

/*
   Send a command instruction to the LCD.

   RS = 0 : Command register selected
*/
void CmdLCD(u8 cmd)
{
    // Select LCD command register
    IOCLR0 = (1U << LCD_RS);

    // Send command byte to LCD
    WriteLCD(cmd);
}

/*
   Initialize the LCD in 8-bit, 2-line mode.
*/
void InitLCD(void)
{
    // Configure LCD data pins D0-D7 as GPIO outputs
    WRITEBYTE(IODIR0, LCD_DATA, 0xFF);

    // Configure RS, RW and EN pins as GPIO outputs
    SETBIT(IODIR0, LCD_RS);
    SETBIT(IODIR0, LCD_RW);
    SETBIT(IODIR0, LCD_EN);

    // Wait for LCD power supply to stabilize
    delay_ms(15);

    // LCD initialization sequence for 8-bit interface
    CmdLCD(0x30);
    delay_ms(4);

    delay_us(100);
    CmdLCD(0x30);
    delay_us(100);

    CmdLCD(0x30);

    // Configure 8-bit interface and 2-line display
    CmdLCD(MODE_8BIT_2LINE);

    // Switch display ON and cursor OFF
    CmdLCD(DSP_ON_CUR_OFF);

    // Clear LCD display
    CmdLCD(CLEAR_LCD);

    // Set cursor movement direction to right
    CmdLCD(SHIFT_CUR_RIGHT);
}

/*
   Display a single character on the LCD.

   RS = 1 : Data register selected
*/
void CharLCD(u8 asciiVal)
{
    // Select LCD data register
    IOSET0 = (1U << LCD_RS);

    // Send character to LCD
    WriteLCD(asciiVal);
}

/*
   Display a null-terminated string on the LCD.
*/
void StrLCD(s8 *s)
{
    // Continue until the null character is encountered
    while(*s)
    {
        CharLCD(*s++);
    }
}

/*
   Display an unsigned 32-bit integer.

   Digits are extracted from right to left and
   displayed in reverse order to obtain the correct number.
*/
void U32LCD(u32 n)
{
    s32 i = 0;
    u8 a[10];

    // Handle zero separately
    if(n == 0)
    {
        CharLCD('0');
    }
    else
    {
        // Extract individual decimal digits
        while(n > 0)
        {
            a[i++] = (n % 10) + 48;
            n /= 10;
        }

        // Display digits from most significant to least significant
        for(--i; i >= 0; i--)
        {
            CharLCD(a[i]);
        }
    }
}

/*
   Display a signed 32-bit integer.
*/
void S32LCD(s32 n)
{
    // Display minus sign for negative numbers
    if(n < 0)
    {
        CharLCD('-');
        n = -n;
    }

    // Display the integer part
    U32LCD(n);
}

/*
   Display a floating-point number with the requested
   number of decimal places.
*/
void F32LCD(f32 fn, u8 nDP)
{
    u32 n, i;

    // Handle negative values
    if(fn < 0.0)
    {
        CharLCD('-');
        fn = -fn;
    }

    // Display integer part
    n = fn;
    U32LCD(n);

    // Display decimal point
    CharLCD('.');

    // Extract and display decimal digits
    for(i = 0; i < nDP; i++)
    {
        fn = (fn - n) * 10;
        n = fn;
        CharLCD(n + 48);
    }
}

/*
   Create custom characters in LCD CGRAM.

   p      : Pointer to custom character pattern bytes
   nBytes : Number of pattern bytes to write
*/
void BuildCGRAM(u8 *p, u8 nBytes)
{
    u32 i;

    // Select the starting address of LCD CGRAM
    CmdLCD(GOTO_CGRAM_START);

    // Select write operation and data register
    IOCLR0 = (1U << LCD_RW);
    IOSET0 = (1U << LCD_RS);

    // Write custom character pattern bytes into CGRAM
    for(i = 0; i < nBytes; i++)
    {
        WriteLCD(p[i]);
    }

    // Return LCD address counter to DDRAM (display memory)
    CmdLCD(GOTO_LINE1_POS0);
}
