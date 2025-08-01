#include <Servo.h>
#include <LED.h>
#include <IBusBM.h>


#define CHAN_OFF_THRESHOLD 1300
#define CHAN_ON_THRESHOLD  1700

#define REVERSE_THRESHOLD  1450
#define DEADZONE           15

IBusBM IBus; // IBus object
LED frontLedLeft(2);
LED frontLedRight(3);

LED tailLed(4);
LED reverseLed(5);

LED beaconLed(9);


Servo esc1;
Servo esc2;

void setup() {

  IBus.begin(Serial);    // iBUS connected to Serial0 - change to Serial1 or Serial2 port when required

  esc1.attach(10);
  esc2.attach(11);

  Serial.println("Start IBus2PWM");
}


void loop() {
  int ledActiveChan;
  int beaconActiveChan;
  int track1Chan = 1500;
  int track2Chan = 1500;
  
  ledActiveChan = IBus.readChannel(6); // get latest value for servo channel 7
  beaconActiveChan = IBus.readChannel(7); // get latest value for servo channel 8

  //read both track chan value, if both a reverse, then light up reverse light
  track1Chan = IBus.readChannel(2);
  track2Chan = IBus.readChannel(3);

  //Serial.println(ledActiveChan); // display new value in microseconds on PC

  if (abs(track1Chan - 1500) < DEADZONE) {
    track1Chan = 1500; 
  }

  if (abs(track2Chan - 1500) < DEADZONE) {
    track2Chan = 1500; 
  }

  esc1.writeMicroseconds(track1Chan);
  esc2.writeMicroseconds(track2Chan);

  if (track1Chan < REVERSE_THRESHOLD && track2Chan < REVERSE_THRESHOLD) {
    reverseLed.on();
  }
  else {
    reverseLed.off();
  }

  if (beaconActiveChan < CHAN_OFF_THRESHOLD) {
    beaconLed.off();    
    Serial.println("beaconLed Off");
  }
  else if (beaconActiveChan > CHAN_ON_THRESHOLD) {
    beaconLed.on();   
    Serial.println("beaconLed On"); 
  }

  if (ledActiveChan < CHAN_OFF_THRESHOLD) {
    frontLedLeft.off();    
    frontLedRight.off(); 
    tailLed.off();
    Serial.println("all led Off");
  }
  else if (ledActiveChan > CHAN_ON_THRESHOLD) {
    frontLedLeft.on();   
    frontLedRight.on(); 
    tailLed.on();
    Serial.println("all led On"); 
  }
  else {
    frontLedLeft.off();    
    frontLedRight.off(); 
    tailLed.on();
    Serial.println("tail led On"); 
  }
  
  delay(10);
}
