




//READ THAT VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV




//THIS IS THE GITHUB VERSION!!!! IM TOO SCARED TO RENAME THE FILE BUT THIS IS FOR GITHUB/GIT BASH! DO NOT!!! CHANGR ANYTHING!!!! GIT IS SCARY





// READ THAT &^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^








/*
    Blink.ino
    2013 Copyright (c) Seeed Technology Inc.  All right reserved.

    Author:Loovee
    2013-9-18

    Grove - Serial LCD RGB Backlight demo.

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public
    License along with this library; if not, write to the Free Software
    Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
*/

#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;


void setup() {
    // set up the LCD's number of columns and rows:
    lcd.begin(16, 2);

    // Print a message to the LCD.
    

    delay(1000);
}

void loop() {
    /*
    lcd.setCursor(0,0);
    lcd.clear();
    lcd.setCursor(5, 0);
    lcd.print("hello");
    lcd.setCursor(5, 1);
    for (int i = 0; i <= 10; i++)
        {
            lcd.print(i);
        }
    delay(1000);
    lcd.clear();
    */
    

    
    for (int i = 0; i < 36; i++)
    {
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("meow: ");
        lcd.setCursor(0,1);
        lcd.print(i);
        delay(500);
    }
}

/*********************************************************************************************************
    END FILE
*********************************************************************************************************/