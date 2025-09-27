#ifndef READER
#define READER

// (c) Michael Schoeffler 2018, http://www.mschoeffler.de
#include <Arduino.h>

// Struct to contain the message
typedef struct rfid_message {
  
  char msg_head;
  char msg_data_version[2];
  char msg_data_tag[8];
  char checksum[2];
  char msg_tail;
  long tag_value;
  bool valid_read;

} rfid_message;

// Function signatures
long hexstr_to_value(char *str, unsigned int length);
void read_msg(HardwareSerial *rfid_serial, rfid_message *msg);
unsigned extract_tag(rfid_message *msg);
void print_rfid_msg(rfid_message *msg);

const int BUFFER_SIZE = 14; // RFID DATA FRAME FORMAT: 1byte head (value: 2), 10byte data (2byte version + 8byte tag), 2byte checksum, 1byte tail (value: 3)
const int DATA_SIZE = 10; // 10byte data (2byte version + 8byte tag)
const int DATA_VERSION_SIZE = 2; // 2byte version (actual meaning of these two bytes may vary)
const int DATA_TAG_SIZE = 8; // 8byte tag
const int CHECKSUM_SIZE = 2; // 2byte checksum

#endif