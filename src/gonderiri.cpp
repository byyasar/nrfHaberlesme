// Gönderici Kumanda -15.3.2026
//  https://github.com/nRF24/RF24 1.4.8 Versiyon

#include <RF24.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <printf.h>
int myDelay = 20;

#define SOLY A1
#define SOLX A0
#define SAGX A2      // Shield üzerinde yok, sabit kalabilir
#define SAGY A3      // Shield üzerinde yok, sabit kalabilir
#define POT2 A6      // Shield üzerinde yok, sabit kalabilir
#define POT1 A7      // Shield üzerinde yok, sabit kalabilir
#define SW1 2        // Shield Buton A
#define SW2 3        // Shield Buton B
#define SOLSW 4      // Shield Buton C
#define SAGSW 5      // Shield Buton D
#define JOY_BUTTON 8 // Shield Joystick Butonu

// SPI PIN D11-MOSI D12-MISO D13-SCK
#define CE_PIN 9
#define CSN_PIN 10

struct Data_Package {
  byte solX;
  byte solY;
  byte sagX;
  byte sagY;
  byte pot1;
  byte pot2;
  bool solsw;
  bool sagsw;
  bool sw1;
  bool sw2;
};

Data_Package data;
const uint64_t pipe = 0xE8E8F0F080LL; // skcmtal
uint8_t buttons[] = {SW1, SW2, SOLSW, SAGSW, JOY_BUTTON};

RF24 radio(CE_PIN, CSN_PIN);

void ResetData() {
  data.solX = 127;
  data.solY = 127;
  data.sagX = 127;
  data.sagY = 127;
  data.pot1 = 0;
  data.pot2 = 0;
  data.solsw = false;
  data.sagsw = false;
  data.sw1 = false;
  data.sw2 = false;
}

void setup() {
  for (uint8_t i = 0; i < sizeof(buttons); i++) {
    pinMode(buttons[i], INPUT_PULLUP);
    digitalWrite(buttons[i], HIGH);
  }
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(pipe);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  printf_begin();
  radio.printDetails();
  ResetData();
  delay(1000);
}

void loop(void) {

  // Joystick Shield Ekseni: A0 (X), A1 (Y)
  data.solX = map(analogRead(SOLX), 0, 1023, 0, 255);
  data.solY = 255 - map(analogRead(SOLY), 0, 1023, 0, 255); // Genelde ters olur

  // Joystick Shield'da 2. joystick yok, varsayılan orta değerleri gönder
  data.sagX = 127;
  data.sagY = 127;
  data.pot1 = 0;
  data.pot2 = 0;

  // Buton okumaları (PULLUP olduğu için tersini alıyoruz)
  data.sw1 = !digitalRead(SW1);
  data.sw2 = !digitalRead(SW2);
  data.solsw = !digitalRead(SOLSW);
  data.sagsw = !digitalRead(SAGSW);

  Serial.print("X: ");
  Serial.print(data.solX);
  Serial.print(" | Y: ");
  Serial.print(data.solY);
  Serial.print(" | A: ");
  Serial.print(data.sw1);
  Serial.print(" | B: ");
  Serial.print(data.sw2);
  Serial.print(" | C: ");
  Serial.print(data.solsw);
  Serial.print(" | D: ");
  Serial.print(data.sagsw);
  Serial.print(" | JOY: ");
  Serial.println(!digitalRead(JOY_BUTTON));

  delay(myDelay);
  radio.write(&data, sizeof(Data_Package));
}
