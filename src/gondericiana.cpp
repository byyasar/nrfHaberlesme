/*ANCHOR - YAŞAR BAYKUŞ*/
/*NOTE - GÖNDERİCİ KUMANDA KODLARI 2025*/
// https://github.com/nRF24/RF24 1.4.8 Versiyon

#include <Arduino.h>
#include <RF24.h>
#include <SPI.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <nRF24L01.h>
#include <printf.h>

int myDelay = 50;

#define SOLY A0
#define SOLX A1
#define SAGX A2
#define SAGY A3
#define POT2 A6
#define POT1 A7
#define SW1 2
#define SW2 3
#define SOLSW 10
#define SAGSW 9

// SPI PIN D11-MOSI D12-MISO D13-SCK
#define CE_PIN 7
#define CSN_PIN 8

// Define a font variable
const uint8_t *myFont = u8g2_font_6x13B_tr; // You can set this to any font

struct Data_Package {
  byte solX;
  byte solY;
  byte sagX;
  byte sagY;
  byte pot1;
  byte pot2;

};

Data_Package data;
const uint64_t pipe = 0xE8E8F0F080LL; // skcmtal
uint8_t buttons[] = {SW1, SW2, SOLSW, SAGSW};

RF24 radio(CE_PIN, CSN_PIN);

void ResetData() {
  data.solX = 127;
  data.solY = 127;
  data.sagX = 127;
  data.sagY = 127;
  data.pot1 = 0;
  data.pot2 = 0;
 /* data.solsw = false;
  data.sagsw = false;
  data.sw1 = false;
  data.sw2 = false;*/
}

U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C u8g2(U8G2_R0);

void setup() {
  for (uint8_t i = 0; i < sizeof(buttons); i++) {
    pinMode(buttons[i], INPUT_PULLUP);
    digitalWrite(buttons[i], HIGH);
  }
  Serial.begin(9600);
  u8g2.begin();
  radio.begin();
  radio.openWritingPipe(pipe);
  radio.setDataRate(RF24_2MBPS);
  radio.setPALevel(RF24_PA_MAX);
 
  printf_begin();
  radio.printDetails();
  ResetData();
  delay(1000);
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_t0_14_tr);
  u8g2.drawStr(30, 30, "SISTEM -> OK");
  u8g2.sendBuffer();
  delay(100);
}

void loop(void) {

  data.solX = map(analogRead(SOLX), 0, 1023, 0, 255);
  data.solY = map(analogRead(SOLY), 0, 1023, 0, 255);
  data.sagX = map(analogRead(SAGX), 0, 1023, 0, 255);
  data.sagY = map(analogRead(SAGY), 0, 1023, 0, 255);
  data.pot1 = map(analogRead(POT1), 0, 1023, 0, 255);
  data.pot2 = map(analogRead(POT2), 0, 1023, 0, 255);
 // data.solsw = !digitalRead(SOLSW);
  //data.sagsw = !digitalRead(SAGSW);
 // data.sw1 = !digitalRead(SW1);
 // data.sw2 = !digitalRead(SW2);
  radio.write(&data, sizeof(Data_Package));

  Serial.print("solX-"); Serial.print(data.solX);
  Serial.print(" solY-"); Serial.print(data.solY);
  Serial.print(" sagX-"); Serial.print(data.sagX);
  Serial.print(" sagY-"); Serial.print(data.sagY);
  Serial.print(" pot1-"); Serial.print(data.pot1);
  Serial.print(" pot2-"); Serial.println(data.pot2);

  static unsigned long lastUpdate = 0;
  // Ekranı her döngüde değil, saniyede sadece 5-6 kez güncelle, 
  // devrenin radyo verisini yavaşlatmasını 100% önler
  if(millis() - lastUpdate > 150) {
    lastUpdate = millis();
    u8g2.clearBuffer();
    u8g2.setFont(myFont);
  char mesajSol[20];
  sprintf(mesajSol, "L-%d", data.solY);
  u8g2.drawStr(2, 13, mesajSol);
  char mesajSag[20];
  sprintf(mesajSag, "R-%d", data.sagY);
  u8g2.drawStr(94, 13, mesajSag);

  char mesaj2Sol11[10];
  sprintf(mesaj2Sol11, "%d", data.solX);
  char mesaj2Sol22[10];
  sprintf(mesaj2Sol22, "%d", data.sagX);
  u8g2.drawStr(40, 13, mesaj2Sol11);
  u8g2.drawStr(60, 13, "X");
  u8g2.drawStr(70, 13, mesaj2Sol22);

  char mesaj2Sol1[10];
  char mesaj2Sol2[10];
  char mesaj2Sol3[10];
  char mesaj2Sol4[10];

   // data.solsw = !digitalRead(SOLSW);
  //data.sagsw = !digitalRead(SAGSW);
 // data.sw1 = !digitalRead(SW1);
 // data.sw2 = !digitalRead(SW2);

  sprintf(mesaj2Sol1, "%d", !digitalRead(SOLSW));
  sprintf(mesaj2Sol2, "%d", !digitalRead(SW1));
  sprintf(mesaj2Sol3, "%d", !digitalRead(SW2));
  sprintf(mesaj2Sol4, "%d", !digitalRead(SAGSW));
  u8g2.drawStr(2, 30, mesaj2Sol1);
  u8g2.drawStr(13, 30, "-");
  u8g2.drawStr(24, 30, mesaj2Sol2);
  u8g2.drawStr(96, 30, mesaj2Sol3);
  u8g2.drawStr(107, 30, "-");
  u8g2.drawStr(118, 30, mesaj2Sol4);

  char mesajPot1[10];
  char mesajPot2[10];
  sprintf(mesajPot1, "%d", data.pot1);
  sprintf(mesajPot2, "%d", data.pot2);
  u8g2.drawStr(40, 30, mesajPot1);
  u8g2.drawStr(60, 30, "-");
  u8g2.drawStr(70, 30, mesajPot2);

  u8g2.drawRFrame(0, 0, 128, 32, 1);

  u8g2.drawHLine(0, 16, 128);

  u8g2.drawVLine(36, 0, 32);
  u8g2.drawVLine(92, 0, 32);

    u8g2.sendBuffer(); // transfer internal memory to the display
  }
  delay(5); // Devre stabilitesi için NRF ve MCU'yu dinlendirmeye yönelik 5 milisaniyelik yeterli bekleme.
}
