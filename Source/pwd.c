
// pwd.c
// Password verification module for SmartLab Guardian

#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "kpm.h"
#include "kpm_defines.h"

// Define the correct password
#define PASSWORD "5555"

/*
   CheckPassword()

   1. Display password prompt on LCD.
   2. Accept a 4-digit password from the keypad.
   3. Display '*' instead of the entered digits.
   4. Compare the entered password with the stored password.
   5. Allow access if the password matches.
   6. Ask again if the password is incorrect.

   Pressing 'C' cancels the current password entry.
*/
void CheckPassword(void)
{
    u8 key, i;
    u8 flag;
    u8 entered[4];

    // Repeat password verification until the correct password is entered
    while(1)
    {
        // Clear LCD and display password prompt
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter Password:");

        // Move cursor to the second LCD line
        CmdLCD(GOTO_LINE2_POS0);

        // Initialize digit counter and validation flag
        i = 0;
        flag = 1;

        // Accept exactly four numeric digits
        while(i < 4)
        {
            // Read a key and wait until it is released
            key = GetKeyPressed();

            // Cancel password entry if C is pressed
            if(key == 'C')
            {
                flag = 0;
                break;
            }

            // Accept only numeric keys (0-9)
            if(key >= '0' && key <= '9')
            {
                // Store the entered digit
                entered[i] = key;

                // Display '*' to hide the password digit
                CharLCD('*');

                // Move to the next password position
                i++;
            }
        }

        // Compare password only if four digits were entered
        // and password entry was not cancelled
        if(flag && i == 4)
        {
            // Compare each entered digit with the stored password
            for(i = 0; i < 4; i++)
            {
                if(entered[i] != PASSWORD[i])
                {
                    // Password mismatch
                    flag = 0;
                    break;
                }
            }

            // Password is correct; allow program execution
            if(flag)
                return;
        }

        // Display error message for incorrect or cancelled entry
        CmdLCD(CLEAR_LCD);
        StrLCD("Wrong Password");

        // Keep error message visible for one second
        delay_ms(1000);
    }
}
