#include <Arduino.h>
#include "esp32-hal-gpio.h"
#include "notify.h"

void init_pins(){
  pinMode(ERROR, OUTPUT);
  pinMode(SUCCESS, OUTPUT);
  pinMode(INFO, OUTPUT);
  pinMode(CONN_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void notify(int pin){
  digitalWrite(pin, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(250);
  digitalWrite(pin, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  delay(100);
}