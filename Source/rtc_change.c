// rtc_change.c
// RTC Time, Date and Laboratory Working-Time Editing Module
// LPC2148 - SmartLab Guardian Project

#include <LPC214x.H>
#include "rtc.h"
#include "rtc_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "rtc_change.h"

/*
   GetNumber()

   Reads a specified number of digits from the keypad.

   digits : Maximum number of digits to accept

   Returns:
   - Entered numeric value when '#' is pressed
   - 9999 when 'C' is pressed (cancel operation)

   Example:
   GetNumber(2) accepts a maximum of 2 digits.
*/
u32 GetNumber(u8 digits)
{
    u8 key, count = 0;
    u32 value = 0;

    while(1)
    {
        // Read a keypad key and wait for its release
        key = GetKeyPressed();

        // Cancel the current number entry
        if(key == 'C')
            return 9999;

        // Accept numeric keys only, up to the specified digit count
        if(key >= '0' && key <= '9' && count < digits)
        {
            // Append the entered digit to the current value
            value = value * 10 + (key - '0');

            // Display the entered digit on the LCD
            CharLCD(key);

            count++;
        }

        // Press '#' to confirm the entered number
        if(key == '#' && count > 0)
            return value;
    }
}

/*
   TimeEditMenu()

   Displays the time-editing menu.

   Options:
   1 - Edit RTC hour
   2 - Edit RTC minute
   3 - Edit RTC second
   4 - Exit time-editing menu
   C - Exit time-editing menu

   Valid time ranges:
   Hour   : 0 to 23
   Minute : 0 to 59
   Second : 0 to 59

   Existing RTC values are preserved when updating one field.
*/
void TimeEditMenu(void)
{
    u8 key;
    u32 value;
    s32 hour, min, sec;

    while(1)
    {
        // Display time-editing menu
        CmdLCD(CLEAR_LCD);
        StrLCD("1.Hour  2.Min");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.Sec   4.Exit");

        // Read the selected menu option
        key = GetKeyPressed();

        // Return to the previous menu
        if(key == '4' || key == 'C')
            return;

        // Accept only options 1, 2 and 3
        if(key < '1' || key > '3')
            continue;

        // Clear LCD before displaying the selected field
        CmdLCD(CLEAR_LCD);

        // Display the corresponding input message
        if(key == '1')
            StrLCD("Enter Hour:");
        else if(key == '2')
            StrLCD("Enter Minute:");
        else
            StrLCD("Enter Second:");

        // Move cursor to the second LCD line
        CmdLCD(GOTO_LINE2_POS0);

        // Read a maximum of two digits
        value = GetNumber(2);

        // Return to menu if the operation is cancelled
        if(value == 9999)
            continue;

        // Read the current RTC values
        GetRTCTimeInfo(&hour, &min, &sec);

        // Update hour if the entered value is valid
        if(key == '1' && value <= 23)
            SetRTCTimeInfo(value, min, sec);

        // Update minute if the entered value is valid
        else if(key == '2' && value <= 59)
            SetRTCTimeInfo(hour, value, sec);

        // Update second if the entered value is valid
        else if(key == '3' && value <= 59)
            SetRTCTimeInfo(hour, min, value);

        // Display an error message for an invalid value
        else
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Value");
            delay_ms(1000);
            continue;
        }

        // Display successful update message
        CmdLCD(CLEAR_LCD);
        StrLCD("Time Updated!");
        delay_ms(700);
    }
}

/*
   DateEditMenu()

   Displays the date-editing menu.

   Options:
   1 - Edit date
   2 - Edit month
   3 - Edit year
   4 - Exit date-editing menu
   C - Exit date-editing menu

   Valid ranges:
   Date  : 1 to 31
   Month : 1 to 12
   Year  : 2000 to 2099

   Existing date, month and year values are preserved
   when updating an individual field.
*/
void DateEditMenu(void)
{
    u8 key;
    u32 value;
    s32 date, month, year;

    while(1)
    {
        // Display date-editing menu
        CmdLCD(CLEAR_LCD);
        StrLCD("1.Date  2.Month");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.Year  4.Exit");

        // Read the selected menu option
        key = GetKeyPressed();

        // Return to the previous menu
        if(key == '4' || key == 'C')
            return;

        // Accept only options 1, 2 and 3
        if(key < '1' || key > '3')
            continue;

        // Display the selected date field
        CmdLCD(CLEAR_LCD);

        if(key == '1')
            StrLCD("Enter Date:");
        else if(key == '2')
            StrLCD("Enter Month:");
        else
            StrLCD("Enter Year:");

        // Move cursor to the second LCD line
        CmdLCD(GOTO_LINE2_POS0);

        // Read four digits for year and two digits for date/month
        value = GetNumber(key == '3' ? 4 : 2);

        // Return to menu if the operation is cancelled
        if(value == 9999)
            continue;

        // Read the existing RTC date information
        GetRTCDateInfo(&date, &month, &year);

        // Update date if the entered value is valid
        if(key == '1' && value >= 1 && value <= 31)
            SetRTCDateInfo(value, month, year);

        // Update month if the entered value is valid
        else if(key == '2' && value >= 1 && value <= 12)
            SetRTCDateInfo(date, value, year);

        // Update year if the entered value is valid
        else if(key == '3' && value >= 2000 && value <= 2099)
            SetRTCDateInfo(date, month, value);

        // Display an error message for an invalid value
        else
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Value");
            delay_ms(1000);
            continue;
        }

        // Display successful update message
        CmdLCD(CLEAR_LCD);
        StrLCD("Date Updated!");
        delay_ms(700);
    }
}

/*
   LabTimeEditMenu()

   Allows the user to configure laboratory working hours.

   Options:
   1 - Edit laboratory start time
   2 - Edit laboratory end time
   3 - Exit laboratory time menu
   C - Exit number entry or current menu

   Call-by-reference parameters:
   start_hour : Pointer to laboratory start hour
   start_min  : Pointer to laboratory start minute
   end_hour   : Pointer to laboratory end hour
   end_min    : Pointer to laboratory end minute

   Valid ranges:
   Hour   : 0 to 23
   Minute : 0 to 59

   Changes are directly applied through the supplied pointers.
*/
void LabTimeEditMenu(unsigned char *start_hour,
                     unsigned char *start_min,
                     unsigned char *end_hour,
                     unsigned char *end_min)
{
    u8 key;
    u32 value;

    while(1)
    {
        // Display laboratory time-editing menu
        CmdLCD(CLEAR_LCD);
        StrLCD("1.Start  2.End");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.Exit");

        // Read the selected menu option
        key = GetKeyPressed();

        // Return to the previous menu
        if(key == '3' || key == 'C')
            return;

        // Edit laboratory start time
        if(key == '1')
        {
            // Ask the user to enter the start hour
            CmdLCD(CLEAR_LCD);
            StrLCD("Start Hour:");

            CmdLCD(GOTO_LINE2_POS0);

            // Read a maximum of two digits
            value = GetNumber(2);

            // Reject invalid hour or cancelled entry
            if(value > 23 || value == 9999)
                continue;

            // Update start hour through the pointer
            *start_hour = value;

            // Ask the user to enter the start minute
            CmdLCD(CLEAR_LCD);
            StrLCD("Start Minute:");

            CmdLCD(GOTO_LINE2_POS0);

            // Read a maximum of two digits
            value = GetNumber(2);

            // Reject invalid minute or cancelled entry
            if(value > 59 || value == 9999)
                continue;

            // Update start minute through the pointer
            *start_min = value;
        }

        // Edit laboratory end time
        else if(key == '2')
        {
            // Ask the user to enter the end hour
            CmdLCD(CLEAR_LCD);
            StrLCD("End Hour:");

            CmdLCD(GOTO_LINE2_POS0);

            // Read a maximum of two digits
            value = GetNumber(2);

            // Reject invalid hour or cancelled entry
            if(value > 23 || value == 9999)
                continue;

            // Update end hour through the pointer
            *end_hour = value;

            // Ask the user to enter the end minute
            CmdLCD(CLEAR_LCD);
            StrLCD("End Minute:");

            CmdLCD(GOTO_LINE2_POS0);

            // Read a maximum of two digits
            value = GetNumber(2);

            // Reject invalid minute or cancelled entry
            if(value > 59 || value == 9999)
                continue;

            // Update end minute through the pointer
            *end_min = value;
        }

        // Ignore unsupported menu keys
        else
            continue;

        // Display successful update message
        CmdLCD(CLEAR_LCD);
        StrLCD("Lab Time Saved");
        delay_ms(700);
    }
}

/*
   RTC_EditMode()

   Main RTC configuration menu.

   Options:
   1 - Edit RTC time
   2 - Edit RTC date
   3 - Edit laboratory working time
   4 - Exit RTC editing mode
   C - Exit RTC editing mode

   Laboratory time values are passed by reference from main.c.
   Therefore, changes made in LabTimeEditMenu() are reflected
   directly in the main program variables.
*/
void RTC_EditMode(unsigned char *start_hour,
                  unsigned char *start_min,
                  unsigned char *end_hour,
                  unsigned char *end_min)
{
    u8 key;

    while(1)
    {
        // Display the main RTC editing menu
        CmdLCD(CLEAR_LCD);
        StrLCD("1.Time  2.Date");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.LabTime 4.Exit");

        // Read the selected menu option
        key = GetKeyPressed();

        // Exit RTC editing mode
        if(key == '4' || key == 'C')
            return;

        // Execute the selected submenu
        switch(key)
        {
            case '1':
                // Open time-editing menu
                TimeEditMenu();
                break;

            case '2':
                // Open date-editing menu
                DateEditMenu();
                break;

            case '3':
                // Open laboratory working-time menu
                // Pass the main program variables by reference
                LabTimeEditMenu(start_hour,
                                start_min,
                                end_hour,
                                end_min);
                break;
        }
    }
}
