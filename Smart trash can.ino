#include <ESP32Servo.h>
Servo myservo;
#include <TridentTD_LineNotify.h>
#include <WiFiManager.h>
#define SENSOR_M_PIN 19
#define SENSOR_P_PIN 18
#define pulPin 2   // ขาของ stepping motor
#define dirPin 21  // ขาของ stepping motor
#define enaPin 15  // ขาของ stepping motor
#define LINE_TOKEN "1clR6E6QL7NKDi59BaCzL8KRmMiWZlaPilbVQnDLdMN"

String text_l;
int coutm = 0;
int coutp = 0;

void setup() {
  Serial.begin(115200);

  myservo.attach(22);

  pinMode(pulPin, OUTPUT);  //ขาของ stepping motor
  pinMode(dirPin, OUTPUT);  //ขาของ stepping motor
  pinMode(enaPin, OUTPUT);  //ขาของ stepping motor
  digitalWrite(enaPin, LOW);

  LINE.setToken(LINE_TOKEN);

  WiFiManager wm;
  bool res;
  res = wm.autoConnect("AutoConnectAP");  // anonymous ap

  if (!res) {
    Serial.println("Failed to connect");
    ESP.restart();
  } else {
    //if you get here you have connected to the WiFi
    Serial.println("connected...yeey :) ");
  }
  LINE.notify("ตื่นแล้วจ้า");

  myservo.write(180);
}

void loop() {
  int cm = Ultrasonic(12, 14);
  // Serial.println(cm);
  // Serial.println(cm);
  if (cm < 1) {
    myservo_open();
    delay(1000);
    int SENSOR_M = digitalRead(SENSOR_M_PIN);
    int SENSOR_P = digitalRead(SENSOR_P_PIN);
    Serial.println(SENSOR_M);
    Serial.println(SENSOR_P);
    if (SENSOR_M == 0) {
      Metal();
      text_l = "โลหะ = ";
      coutm += 1;
      text_l = text_l + coutm;
      LINE.notify(text_l);
    } else if (SENSOR_P == 1) {
      nonMetal();
      text_l = "พลาสติก = ";
      coutp += 1;
      text_l = text_l + coutp;
      LINE.notify(text_l);
    } else {
      nonMetal();
      text_l = "พลาสติก = ";
      coutp += 1;
      text_l = text_l + coutp;
      LINE.notify(text_l);
    }
  }
}

void nonMetal()  // nonMetal
{
  Serial.println("nonMetal ON");
  digitalWrite(dirPin, HIGH);  // cw ClockWise
  for (int i = 0; i < 2000; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(500);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(500);
  }
  delay(1000);
  digitalWrite(dirPin, LOW);  // ccw CounterClockWise
  for (int i = 0; i < 2000; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(500);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(500);
  }
  Serial.println("nonMetal OFF");
}

void Metal()  // Metal
{
  Serial.println("Metal ON");
  digitalWrite(dirPin, LOW);  // cw ClockWise
  for (int i = 0; i < 2000; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(500);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(500);
  }
  delay(1000);
  digitalWrite(dirPin, HIGH);  // ccw CounterClockWise
  for (int i = 0; i < 2000; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(500);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(500);
  }
  Serial.println("Metal OFF");
}

void myservo_open() {
  Serial.println("myservo ON");
  Serial.println("myservo 0");
  myservo.write(0);  // สั่งให้ Servo หมุนไปองศาที่ 0
  delay(5000);
  Serial.println("myservo 180");
  myservo.write(180);  // สั่งให้ Servo หมุนไปองศาที่ 180
  Serial.println("myservo OFF");
}

int Ultrasonic(byte trigPin, byte echoPin) {  //ฟังก์ชั่นอ่านค่าระยะทาง
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration / 58.2;
  return distance;
}