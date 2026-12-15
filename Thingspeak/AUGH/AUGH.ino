/*
  WriteSingleField
  
  Description: Writes a value to a channel on ThingSpeak every 20 seconds.
  
  Hardware: ESP32 based boards
  
  !!! IMPORTANT - Modify the secrets.h file for this project with your network connection and ThingSpeak channel details. !!!
  
  Note:
  - Requires installation of EPS32 core. See https://github.com/espressif/arduino-esp32/blob/master/docs/arduino-ide/boards_manager.md for details. 
  - Select the target hardware from the Tools->Board menu
  - This example is written for a network using WPA encryption. For WEP or WPA, change the WiFi.begin() call accordingly.
  
  ThingSpeak ( https://www.thingspeak.com ) is an analytic IoT platform service that allows you to aggregate, visualize, and 
  analyze live data streams in the cloud. Visit https://www.thingspeak.com to sign up for a free account and create a channel.  
  
  Documentation for the ThingSpeak Communication Library for Arduino is in the README.md folder where the library was installed.
  See https://www.mathworks.com/help/thingspeak/index.html for the full ThingSpeak documentation.
  
  For licensing information, see the accompanying license file.
  
  Copyright 2020, The MathWorks, Inc.
*/

#include <WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" // always include thingspeak header file after other header files and custom macros
#include <Wire.h>
#include "rgb_lcd.h"
#include "homepage.h"

rgb_lcd lcd;

#define LCD_ADDR 0x3E
#define SDA_PIN 21
#define SCL_PIN 22

#define SoundSensorPin 34  //this pin read the analog voltage from the sound level meter
#define VREF 5.0           //voltage on AREF pin,default:operating voltage

const int receiver = 26;  // receives echo back, output, is trig on the component itself
const int echo = 25;      // transmission of echo, input

unsigned long duration;
float distInCm, distInInches, voltageValue, dbValue;  // first 2 for dist, last 2 for sound

unsigned long previousMillis = 0;  // will store last time LED was updated 
unsigned long previousMillis2 = 0;  // will store last time LED was updated
unsigned long currentMillis = 0;

char ssid[] = SECRET_SSID;   // your network SSID (name) 
char pass[] = SECRET_PASS;   // your network password
int keyIndex = 0;            // your network key Index number (needed only for WEP)
WiFiClient  client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

int number = 0;

void setup() {
  Serial.begin(115200);  // sets up sending and receiving pulses
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo native USB port only
  }
  
  WiFi.mode(WIFI_STA);   
  ThingSpeak.begin(client);  // Initialize ThingSpeak

  lcd.begin(16, 2);
  Serial.begin(115200);  // sets up sending and receiving pulses
  pinMode(receiver, OUTPUT);
  digitalWrite(receiver, LOW);
  pinMode(echo, INPUT);
}

void loop() {

  // Connect or reconnect to WiFi
  if(WiFi.status() != WL_CONNECTED){
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(SECRET_SSID);
    while(WiFi.status() != WL_CONNECTED){
      WiFi.begin(ssid, pass); // Connect to WPA/WPA2 network. Change this line if using open or WEP network
      Serial.print(".");
      delay(5000);     
    } 
    Serial.println("\nConnected.");
  }

  // Write to ThingSpeak. There are up to 8 fields in a channel, allowing you to store up to 8 different
  // pieces of information in a channel.  Here, we write to field 1.
  int x = ThingSpeak.writeField(myChannelNumber, 1, number, myWriteAPIKey);
  if(x == 200){
    Serial.println("Channel update successful.");
  }
  else{
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
  
  // change the value

  currentMillis = millis();
  SoundDetect();
  if (currentMillis - previousMillis2 >= 100) {
    previousMillis2 = currentMillis;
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
    lcd.print("cm: "); //"dB: "
    lcd.setCursor(5, 0);
    if (distInCm < 10)
    {
      lcd.print("Too close");
    }
    else
    {
      lcd.print(distInCm);
    }
    //lcd.print(distInCm); //"dbValue"
    lcd.setCursor(0, 1);
    lcd.print("dB: "); //"dB: "
    lcd.setCursor(5, 1);
    if (dbValue > 100)
    {
      lcd.print("Too loud");
    }
    else
    {
      lcd.print(dbValue);
    }
    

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

  number = distInCm;

  delay(5000);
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

 
