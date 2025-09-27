#include <HardwareSerial.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "reader_module.h"
#include "notify.h"

HardwareSerial RFIDreader(2);

long prev_card_num = 0;
long timer = 0;

const char* ssid = "iQOOZ5";
const char* password = "12340987";
const char* server = "http://10.53.16.123:8080";  // Replace with your PC IP

void setup() {
  Serial.begin(115200);
  RFIDreader.begin(9600, SERIAL_8N1, 16, 17);

  init_pins();
  digitalWrite(CONN_LED, LOW);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  digitalWrite(CONN_LED, HIGH);
}

void loop() {
  rfid_message msg;
  read_msg(&RFIDreader, &msg);

  if (!msg.valid_read) {
    if (prev_card_num) {
      timer++;
      if (timer > 750) {
        prev_card_num = 0;
        timer = 0;
      }
    }
    return;
  }

  if (prev_card_num == msg.tag_value) {
    return; // same card, skip
  }

  prev_card_num = msg.tag_value;
  timer = 0;

  Serial.println("Card detected!");
  print_rfid_msg(&msg);

  // Send to server
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(server) + "/?card=" + String(msg.tag_value);
    Serial.print("Requesting URL: ");
    Serial.println(url);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString();
      Serial.print("Server response: ");
      Serial.println(payload);
      notify(SUCCESS);
    } else {
      Serial.print("Error: ");
      Serial.println(http.errorToString(httpCode).c_str());
      notify(ERROR);
    }
    http.end();
  } else {
    Serial.println("WiFi disconnected");
    notify(ERROR);
  }
}
