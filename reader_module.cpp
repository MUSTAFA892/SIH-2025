#include "reader_module.h"

char buffer[BUFFER_SIZE]; // used to store an incoming data frame 
int buffer_index = 0;
bool successful_read;

void read_msg(HardwareSerial *rfid_serial, rfid_message *msg){

  msg->valid_read = 0;
  if (rfid_serial->available() > 0){
    bool call_extract_tag = false;
    
    int ssvalue = rfid_serial->read(); // read 
    if (ssvalue == -1) { // no data was read
      return;
    }

    if (ssvalue == 2) { // RDM630/RDM6300 found a tag => tag incoming 
      buffer_index = 0;
    } else if (ssvalue == 3) { // tag has been fully transmitted       
      call_extract_tag = true; // extract tag at the end of the function call
    }

    if (buffer_index >= BUFFER_SIZE) { // checking for a buffer overflow (It's very unlikely that an buffer overflow comes up!)
      Serial.println("Error: Buffer overflow detected!");
      return;
    }
    
    buffer[buffer_index++] = ssvalue; // everything is alright => copy current value to buffer

    if (call_extract_tag == true) {
      if (buffer_index == BUFFER_SIZE) {
        unsigned tag = extract_tag(msg);
        msg->valid_read = 1;
        return;
      } 
      else { // something is wrong... start again looking for preamble (value: 2)
        buffer_index = 0;
        return;
      }
    }    
  }

  return;
}

unsigned extract_tag(rfid_message *msg) {

  msg->msg_head = buffer[0];
  msg->msg_tail = buffer[13];

  char *msg_data = buffer + 1; // 10 byte => data contains 2byte version + 8byte tag
  char *msg_data_version = msg_data;
  char *msg_data_tag = msg_data + 2;
  char *msg_checksum = buffer + 11; // 2 byte

  for (int i = 0; i < DATA_VERSION_SIZE; ++i) {
    msg->msg_data_version[i] = msg_data_version[i];
  }

  for (int i = 0; i < DATA_TAG_SIZE; ++i) {
    msg->msg_data_tag[i] = msg_data_tag[i];
  }
  for (int i = 0; i < CHECKSUM_SIZE; ++i) {
    msg->checksum[i] = msg_checksum[i];
  }

  msg->tag_value = hexstr_to_value(msg_data_tag, DATA_TAG_SIZE);

  // verifying the checksum
  long checksum = 0;

  for (int i = 0; i < DATA_SIZE; i+= CHECKSUM_SIZE) {
    long val = hexstr_to_value(msg_data + i, CHECKSUM_SIZE);
    checksum ^= val;
  }
  msg->valid_read = checksum == hexstr_to_value(msg->checksum, CHECKSUM_SIZE);
  
  return msg->tag_value;
}

void print_rfid_msg(rfid_message *msg){

  // print message that was sent from RDM630/RDM6300
  Serial.println("--------");
  Serial.print("Message-Head: ");
  Serial.println(int(msg->msg_head));
  Serial.println("Message-Data (HEX): ");
  
  for (int i = 0; i < DATA_VERSION_SIZE; ++i) {
    Serial.print(msg->msg_data_version[i]);
  }

  Serial.println(" (version)");
  for (int i = 0; i < DATA_TAG_SIZE; ++i) {
    Serial.print(msg->msg_data_tag[i]);
  }
  
  Serial.println("(tag)");
  Serial.print("Message-Checksum (HEX): ");
  for (int i = 0; i < CHECKSUM_SIZE; ++i) {
    Serial.print(msg->checksum[i]);
  }
  
  Serial.println();
  Serial.print("tag number: ");
  Serial.println(msg->tag_value);

  Serial.print("Extracted Checksum (HEX): ");
  for (int i = 0; i < CHECKSUM_SIZE; ++i) {
    Serial.print(msg->checksum[i], HEX);
  }

  if (msg->valid_read) { // compare calculated checksum to retrieved checksum
    Serial.print(" (OK)"); // calculated checksum corresponds to transmitted checksum!
  } else {
    Serial.print(" (NOT OK)"); // checksums do not match
  }

  Serial.println("");
  Serial.println("--------");
}

long hexstr_to_value(char *str, unsigned int length) { // converts a hexadecimal value (encoded as ASCII string) to a numeric value
  char* copy = (char*) malloc((sizeof(char) * length) + 1); 
  memcpy(copy, str, sizeof(char) * length);
  copy[length] = '\0'; 
  // the variable "copy" is a copy of the parameter "str". "copy" has an additional '\0' element to make sure that "str" is null-terminated.
  long value = strtol(copy, NULL, 16);  // strtol converts a null-terminated string to a long value
  free(copy); // clean up 
  return value;
}
