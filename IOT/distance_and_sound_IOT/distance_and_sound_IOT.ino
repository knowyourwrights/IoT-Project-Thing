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

#define SDA_PIN 21
#define SCL_PIN 22

#define SoundSensorPin 34  //this pin read the analog voltage from the sound level meter
#define VREF  5.0  //voltage on AREF pin,default:operating voltage

const int receiver = 26; // receives echo back, output, is trig on the component itself
const int echo = 25; // transmission of echo, input

unsigned long duration;
float distInCm, distInInches, voltageValue, dbValue; // first 2 for dist, last 2 for sound

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200); // sets up sending and receiving pulses
  pinMode(receiver, OUTPUT);
  digitalWrite(receiver, LOW); 

  pinMode(echo, INPUT);
}
// imx9341 = microphone
void loop() {
  // put your main code here, to run repeatedly:
  // call detection
  DetectionDistance();
  SoundDetect();


  //printing distance detection
  Serial.print(distInCm);
  Serial.print("cm, ");
  Serial.print(distInInches);
  Serial.print("inches");
  Serial.println();
  

  //printing sound detection. may not be very sensitive to sound. will test
  Serial.print("dB: ");
  Serial.print(dbValue, 1);
  Serial.println();

  delay(100); // consistent updating. set to 100
}

void DetectionDistance() // distance sensor
{
  digitalWrite(receiver, LOW);
  delayMicroseconds(5);
  digitalWrite(receiver, HIGH);
  delayMicroseconds(10);
  digitalWrite(receiver, LOW);

  //digitalWrite(echo, HIGH);
  //delayMicroseconds(1000);
  //digitalWrite(echo, LOW);

  duration = pulseIn(echo, HIGH); // measures time signal pin is high
  // divide by 2 otherwise time is doubled since signal only goes low when receiver returns

  distInCm = (duration / 2) / 29.1;
  distInInches = (duration / 2) / 74;
}

void SoundDetect()
{
    voltageValue = (analogRead(SoundSensorPin) / 1024.0) * VREF;
    dbValue = voltageValue * 50.0;  //convert voltage to decibel value
}