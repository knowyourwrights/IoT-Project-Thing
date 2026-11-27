//#include <SoftwareSerial.h>





//READ THAT VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV




//THIS IS THE GITHUB VERSION!!!! IM TOO SCARED TO RENAME THE FILE BUT THIS IS FOR GITHUB/GIT BASH! DO NOT!!! CHANGR ANYTHING!!!! GIT IS SCARY





// READ THAT &^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^








/*
LCD STUFF:
GND = ground
VCC = vcc
SDA = pin 21
SCL = pin 22

they might come out of the box theyre kept in ugh
videos in outlook mail on how to set up lcd but it requires an i2c which i dont.  have, sio

if standing in a crowded area (canteen, sofas), distance should return distance from nearest
  person in front, and sound should detect people talking. figure out limits later because
  this has to be working before anything else can be done
*/
#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

#define LCD_ADDR 0x3E
#define SDA_PIN 21
#define SCL_PIN 22

#define SoundSensorPin 34  //this pin read the analog voltage from the sound level meter
#define VREF 5.0           //voltage on AREF pin,default:operating voltage                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
const int receiver = 26;  // receives echo back, output, is trig on the component itself                                                                                                                                                                                        //alan was heore
const int echo = 25;      // transmission of echo, input                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
unsigned long duration;                                                                                                                                                                                        //alan was heore
float distInCm, distInInches, voltageValue, dbValue;  // first 2 for dist, last 2 for sound                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
unsigned long previousMillis = 0;  // will store last time LED was updated                                                                                                                                                                                        //alan was heore
unsigned long previousMillis2 = 0;  // will store last time LED was updated                                                                                                                                                                                        //alan was heore
unsigned long currentMillis = 0;                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
void setup() {                                                                                                                                                                                        //alan was heore
  // put your setup code here, to run once:                                                                                                                                                                                        //alan was heore
  //lcd.init;                                                                                                                                                                                        //alan was heore
  //lcdInit();                                                                                                                                                                                        //alan was heore
  lcd.begin(16, 2);                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
  Serial.begin(115200);  // sets up sending and receiving pulses                                                                                                                                                                                        //alan was heore
  pinMode(receiver, OUTPUT);                                                                                                                                                                                        //alan was heore
  digitalWrite(receiver, LOW);                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
  pinMode(echo, INPUT);                                                                                                                                                                                        //alan was heore
}                                                                                                                                                                                        //alan was heore
// imx9341 = microphone                                                                                                                                                                                        //alan was heore
void loop() {                                                                                                                                                                                        //alan was heore
  // put your main code here, to run repeatedly:                                                                                                                                                                                        //alan was heore
  // call detection                                                                                                                                                                                        //alan was heore
  currentMillis = millis();                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
  SoundDetect();                                                                                                                                                                                        //alan was heore
                                                                                                                                                                                        //alan was heore
  if (currentMillis - previousMillis2 >= 100) {                                                                                                                                                                                        //alan was heore
    // save the last time you blinked the LED                                                                                                                                                                                        //alan was heore
    previousMillis2 = currentMillis;                                                                                                                                                                                        //alan was heore
    DetectionDistance();
    
  }

  if (currentMillis - previousMillis >= 500) {
    // save the last time you blinked the LED
    previousMillis = currentMillis;
    lcd.setCursor(0, 0);  //reset cursor
    //lcdSetCursor(0,0);

   

    // print to lcd

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("dB: "); //"dB: "
    lcd.setCursor(5, 0);
    lcd.print(dbValue); //"dbValue"
  }// end of interval 

 //printing distance detection
    Serial.print(distInCm);
    Serial.print("cm, ");
    Serial.print(distInInches);
    Serial.print("inches, ");
    //Serial.println();

    // print to lcd
    /*
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("cm: " + distInCm);*/


    //printing sound detection. may not be very sensitive to sound. will test
    Serial.print("dB: ");
    Serial.print(dbValue, 1);
   // Serial.println();
    Serial.println();
  //delay(100); // consistent updating. set to 100 for the ideal
  // output for the monitor. lcd slightly slower/has fade.
}

void DetectionDistance()  // distance sensor
{
  digitalWrite(receiver, LOW);
  delayMicroseconds(5);
  digitalWrite(receiver, HIGH);
  delayMicroseconds(10);
  digitalWrite(receiver, LOW);

  //digitalWrite(echo, HIGH);
  //delayMicroseconds(1000);
  //digitalWrite(echo, LOW);

 duration = pulseIn(echo, HIGH);  // measures time signal pin is high
  // divide by 2 otherwise time is doubled since signal only goes low when receiver retu
  distInCm = (duration / 2) / 29.1;
  distInInches = (duration / 2) / 74;
}

void SoundDetect() {
  voltageValue = (analogRead(SoundSensorPin) / 1024.0) * VREF;
  dbValue = voltageValue * 50.0;  //convert voltage to decibel value
}

// lcd functions below
/*
void lcdInit()
{
  delay(50);

  lcdCommand(0x38); // Function set
  lcdCommand(0x39); // Extended Instruction set
  
  lcdCommand(0x70); // Contrast setting
  lcdCommand(0x56); // Power control
  
  lcdCommand(0x38); // Normal intstruction set
  lcdCommand(0x0C); // Display ON, cursor OFF
  lcdCommand(0x01); // Clear display
  delay(5);
}
*/

/*
void lcdSetCursor(uint8_t col, uint8_t row)
{
  uint8_t address;

  if (row == 0)
  {
    address = 0x00;
  }
  else
  {
    address = 0x40;
  }
  lcdCommand(0x80 | address);
}
*/

/*
void lcdPrint(const char *text)
{
  while (*text)
  {
    lcdData((uit8_t)*text++);
  }
}
*/