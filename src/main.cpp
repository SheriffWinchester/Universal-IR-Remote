#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRsend.h>
#include <IRutils.h>
#include "Context.h"
#include "ReceiveSignalState.h"
#include "OtherState.h"

//#include <LiquidCrystal.h>

//#if defined(ESP32)
const int RECV_PIN = 18;  // IR receiver pin
const int SEND_PIN = 19;  // IR LED pin
// #elif defined(ARDUINO_AVR_UNO)
// const int RECV_PIN = 2;   // IR receiver pin for Arduino Uno
// const int SEND_PIN = 3;   // IR LED pin for Arduino Uno
// #else
// #error "Board not supported. Please define RECV_PIN and SEND_PIN for your board."
// #endif

IRrecv irrecv(RECV_PIN);
IRsend irsend(SEND_PIN);

decode_results results;

decode_results rcvSignal;

uint16_t rawData[67] = { 9000, 4500, 650, 550, 650, 1650, 600, 550, 650, 550,
                         600, 1650, 650, 550, 600, 1650, 650, 1650, 650, 1650,
                         600, 550, 650, 1650, 650, 1650, 650, 550, 600, 1650,
                         650, 1650, 650, 550, 650, 550, 650, 1650, 650, 550,
                         650, 550, 650, 550, 600, 550, 650, 550, 650, 550,
                         650, 1650, 600, 550, 650, 1650, 650, 1650, 650, 1650,
                         650, 1650, 650, 1650, 650, 1650, 600 };
// Example Samsung A/C state captured from IRrecvDumpV2.ino
uint8_t samsungState[kSamsungAcStateLength] = {
  0x02, 0x92, 0x0F, 0x00, 0x00, 0x00, 0xF0,
  0x01, 0xE2, 0xFE, 0x71, 0x40, 0x11, 0xF0
};

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
//LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void sendIRSignal(int i) {
  switch (i) {
    case 0:
      Serial.println("Nothing is sending");
      break;
    case 1:
      Serial.println("NEC");
      irsend.sendNEC(0x00FFE01FUL);
      break;
    case 2:
      Serial.println("Sony");
      irsend.sendSony(0xa90, 12, 2);  // 12 bits & 2 repeats
      break;
    case 3:
      Serial.println("a rawData capture from IRrecvDumpV2");
      irsend.sendRaw(rawData, 67, 38);  // Send at 38kHz
      break;
    case 4:
      Serial.println("a Samsung A/C state from IRrecvDumpV2");
      irsend.sendSamsungAC(samsungState);
      break;
    default:
      Serial.println("Invalid signal index");
      return;
  }
}

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();  // Start the receiver
  irsend.begin();
  while (!Serial)  // Wait for the serial connection to be establised.
    delay(50);
  // set up the LCD's number of columns and rows:
  //lcd.begin(16, 2);
  // Print a message to the LCD.
  //lcd.print("hello, world!");
}
void loop() {
  while (Serial.available() == 0) {
    int i = Serial.parseInt();  // Read the input from Serial
    //sendIRSignal(i); 
    rcvSignal = results;  // Copy the results to rcvSignal
    if (rcvSignal.decode_type == NEC) {
      Serial.print("NEC: ");
      irsend.sendNEC(rcvSignal.value, 32);
    } else if (rcvSignal.decode_type == SONY) {
      Serial.print("Sony: ");
      irsend.sendSony(rcvSignal.value, HEX);
    } else if (rcvSignal.decode_type == SAMSUNG) {
      Serial.print("Samsung A/C: ");
      //irsend.sendSamsungAC(rcvSignal.value);
    } else {
      Serial.print("Unknown protocol: ");
      Serial.println(results.decode_type);
    }
    if (irrecv.decode(&results)) { 
      rcvSignal = results;
      // print() & println() can't handle printing long longs. (uint64_t) 
      serialPrintUint64(results.value, HEX); 
      Serial.println(""); 
      for (int i = 0; i < results.rawlen; i++) {
        Serial.print(results.rawbuf[i], DEC);
        Serial.print(" ");
      }
      Serial.println(""); 
      Serial.println(results.decode_type); 
      irrecv.resume(); // Receive the next value } 
      delay(100); 
    }
  }
  // set the cursor to column 0, line 1
  // (note: line 1 is the second row, since counting begins with 0):
  //lcd.setCursor(0, 1);
  // print the number of seconds since reset:
  //lcd.print(millis() / 1000);
    // Use state pattern
  static Context* contextPtr = nullptr;
  if (!contextPtr) {
    static Context context(new ReceiveSignalState());
    contextPtr = &context;
}