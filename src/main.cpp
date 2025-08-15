#include <Arduino.h>
#include <AccelStepper.h>
#include <button.h>

const uint8_t SPEED_INPUT = A2;
const uint8_t START_STOP = 2;
const uint8_t CHANGE_DIR = 9;
const uint8_t DIR = 5;
const uint8_t STEP = 6;
AccelStepper stepper = AccelStepper(1, STEP, DIR);
Button start_stop = Button(START_STOP);
Button change_dir = Button(CHANGE_DIR);

void setup() {
  pinMode(SPEED_INPUT, INPUT);
  stepper.setMaxSpeed(1000);
  start_stop.init(true);
  change_dir.init(true);
  Serial.begin(9600);
}

bool state = false;
int dir = 1;

void loop() {
  if(start_stop.CheckButtonPress()){
    state = !state;
    Serial.println(state);
  }
  if(change_dir.CheckButtonPress()){
    dir = -1*dir;
    Serial.println(dir);
  }
  if(state){
    stepper.setSpeed(analogRead(SPEED_INPUT)*dir);
    stepper.runSpeed();
  }
}