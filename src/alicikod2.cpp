

#include <Arduino.h>
#include <nRF24L01.h>
#include <RF24.h> //https://github.com/nRF24/RF24
#include <RF24_config.h>
#include <SPI.h>
#include <printf.h>
#include <Servo.h>


//Servo ESC; // create servo object to control the ESC
Servo servoPan;
Servo servoTilt;


#define CE_PIN 9
#define CSN_PIN 10


const int Enable_A = 6;
const int Enable_B = 3;
const int RightMotorF = 4; // in1 4
const int RightMotorB = 2; // in2 2
const int LeftMotorF = 7;  // in3 7
const int LeftMotorB = 8;  // in4 8
const int kameraPan = 5;  // pan
const int kameraTilt = 9;  // tilt


RF24 radio(CE_PIN, CSN_PIN);
const uint64_t pipe = 0xE8E8F0F080LL; // skcmtal


struct Data_Package
{
  byte solX;
  byte solY;
  byte sagX;
  byte sagY;
  byte pot1;
  byte pot2;
};


Data_Package data; // Create a variable with the above structure


void HiziAyarla(byte pwmHizSol, byte pwmHizSag)
{
  analogWrite(Enable_A, map(pwmHizSag, 0, 255, 0, 255));
  analogWrite(Enable_B, map(pwmHizSol, 0, 255, 0, 255));
}


void Duraklat()
{
  HiziAyarla(0, 0);
  Serial.println("Duraklatıldı");
  delay(50);
  digitalWrite(RightMotorB, LOW);
  digitalWrite(LeftMotorB, LOW);
  digitalWrite(RightMotorF, LOW);
  digitalWrite(LeftMotorF, LOW);
}


void IleriGit()
{
  digitalWrite(RightMotorB, LOW);
  digitalWrite(LeftMotorB, LOW);
  digitalWrite(RightMotorF, HIGH);
  digitalWrite(LeftMotorF, HIGH);
  Serial.println("Ileri");
}
void GeriGit()
{
  digitalWrite(RightMotorB, HIGH);
  digitalWrite(LeftMotorB, HIGH);
  digitalWrite(RightMotorF, LOW);
  digitalWrite(LeftMotorF, LOW);
  Serial.println("Geri");
}


void SagaHizliDon()
{
  digitalWrite(RightMotorB, HIGH);
  digitalWrite(LeftMotorB, LOW);
  digitalWrite(RightMotorF, LOW);
  digitalWrite(LeftMotorF, HIGH);
  Serial.println("hizli saga don");
}
void SolaHizliDon()
{
  digitalWrite(RightMotorB, LOW);
  digitalWrite(LeftMotorB, HIGH);
  digitalWrite(RightMotorF, HIGH);
  digitalWrite(LeftMotorF, LOW);
  Serial.println("hizli sola don");
}


void setup()
{

     Serial.begin(115200);
  //ESC.attach(3, 1000, 2000);
  pinMode(RightMotorF, OUTPUT);
  pinMode(RightMotorB, OUTPUT);
  pinMode(LeftMotorF, OUTPUT);
  pinMode(LeftMotorB, OUTPUT);
  pinMode(Enable_A, OUTPUT);
  pinMode(Enable_B, OUTPUT);
 
  servoPan.attach(kameraPan);
  servoTilt.attach(kameraTilt);


  Duraklat();
 
  while (!radio.begin())
  {
    Serial.println("nrf başlamadı, 1 saniye sonra tekrar denenecek...");
    delay(1000);
  }
  Serial.println("nrf başlatıldı!");
   radio.setDataRate(RF24_2MBPS);
  radio.setPALevel(RF24_PA_MAX);

  radio.openReadingPipe(1, pipe);
  radio.startListening();
  printf_begin();
  radio.printDetails();
}


void loop()
{


  if (radio.available())
  {
    radio.read(&data, sizeof(Data_Package));
    Serial.print("solX-");
    Serial.print(data.solX);
    Serial.print(" solY-");
    Serial.print(data.solY);
    Serial.print(" sagX-");
    Serial.print(data.sagX);
    Serial.print(" sagY-");
    Serial.print(data.sagY);
    Serial.print(" pot1-");
    Serial.print(data.pot1);
    Serial.print(" pot2-");
    Serial.println(data.pot2);
 

  }
  delay(10);
}
