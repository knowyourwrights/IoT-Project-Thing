//#include <SoftwareSerial.h>





//READ THAT VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV




//THIS IS THE GITHUB VERSION!!!! IM TOO SCARED TO RENAME THE FILE BUT THIS IS FOR GITHUB/GIT BASH! DO NOT!!! CHANGR ANYTHING!!!! GIT IS SCARY





// READ THAT &^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^








const int receiver = 26; // receives echo back, output, is trig
const int echo = 25; // transmission of echo, input

unsigned long duration;
float distInCm, distInInches;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); // sets up sending and receiving pulses
  pinMode(receiver, OUTPUT);
  digitalWrite(receiver, LOW); 

  pinMode(echo, INPUT);

  //                       (sets baud rate/communication speed)
}
// imx9341 = microphone
void loop() {
  // put your main code here, to run repeatedly:
  Detection();
}

float Detection()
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

  Serial.print(distInCm);
  Serial.print("cm, ");
  Serial.print(distInInches);
  Serial.print("inches");
  Serial.println();
  delay(1000);
}