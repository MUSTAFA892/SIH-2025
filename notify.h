#ifndef NOTIFY
#define NOTIFY

#define ERROR 18 
#define INFO 19
#define SUCCESS 21
#define CONN_LED 22

#define BUZZER_PIN 33

void init_pins();
void notify(int pin);

#endif