/*ANCHOR - YAŞAR BAYKUŞ*/
/*NOTE - ALICI ROBOT KODLARI 2025*/
// https://github.com/nRF24/RF24 1.4.8 Versiyon
#include <Arduino.h>
#include <RF24.h> //https://github.com/nRF24/RF24
#include <RF24_config.h>
#include <SPI.h>
#include <Servo.h>
#include <nRF24L01.h>
#include <printf.h>

#define CE_PIN 9
#define CSN_PIN 10
#define SERVO_SOL_PIN 3
#define SERVO_SAG_PIN 6

Servo servoSol;
Servo servoSag;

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
// uint8_t buttons[] = { SW1, SW2, SOLSW, SAGSW, JOY_BUTTON };

RF24 radio(CE_PIN, CSN_PIN);

void setup() {

  Serial.begin(115200);
  servoSol.attach(SERVO_SOL_PIN);
  servoSag.attach(SERVO_SAG_PIN);
  delay(1000); // Modülün elektriksel olarak oturması için bekleme

  Serial.println("NRF24 Baslatiliyor...");

  if (!radio.begin()) {
    Serial.println("HATA: NRF24 modulu donanimsal olarak yanit vermiyor!");
    Serial.println("Lütfen MISO/MOSI/SCK pinlerini ve gucu kontrol edin.");
    while (1) {
      delay(1000);
      Serial.println("Yeniden deneniyor...");
      if (radio.begin())
        break;
    }
  }

  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.openReadingPipe(1, pipe);
  radio.startListening();
  printf_begin();
  radio.printDetails();
}

void loop() {
  if (radio.available()) {
    radio.read(&data, sizeof(Data_Package));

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
    Serial.println(data.sagsw);

    // Servolara ölü alan (deadzone) ekleme
    int filtrelenmisSolX = data.solX;
    int filtrelenmisSolY = data.solY;

    // 127 orta değer, ±15 ölü alan (112 - 142 arası orta kabul edilir)
    if (abs(data.solX - 127) < 15) filtrelenmisSolX = 127;
    if (abs(data.solY - 127) < 15) filtrelenmisSolY = 127;

    int solAci = map(filtrelenmisSolX, 0, 255, 0, 180);
    int sagAci = map(filtrelenmisSolY, 0, 255, 0, 180);

    servoSol.write(solAci);
    servoSag.write(sagAci);

    // Seri monitörde açıları ve filtrelenmiş değerleri göster
    Serial.print(" | Sol Servo: ");
    Serial.print(solAci);
    Serial.print(" | Sag Servo: ");
    Serial.println(sagAci);
  }
  delay(10); // Daha akıcı hareket için delay miktarını azalttım
}
