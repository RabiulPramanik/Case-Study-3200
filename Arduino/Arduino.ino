#include <SoftwareSerial.h>
#include <Servo.h>
// ESP32 এর সাথে কথা বলার জন্য (Pin 2 = RX, Pin 3 = TX)
SoftwareSerial mySerial(2, 3); 

// 2. L298N মোটর ড্রাইভার পিন
const int IN1 = 6;
const int IN2 = 7;
const int IN3 = 8;
const int IN4 = 9;
const int ENA = 5;  // স্পিড কন্ট্রোল (PWM)
const int ENB = 10; // স্পিড কন্ট্রোল (PWM)

// 3. সার্ভো মোটর পিন
Servo baseServo;     
Servo shoulderServo; 
Servo elbowServo;    
Servo gripServo;

// 4. ভেরিয়েবল
int carSpeed = 150; // গাড়ির স্পিড (0-255)
int posBase = 90; //End = 0 and 180
int posShoulder = 150; // End = 115
int posElbow = 0; // End = 90
int posGrip = 25; //End = 80 

void setup() {
  // 1. পিসির সাথে সিরিয়াল মনিটর (রেজাল্ট দেখার জন্য)
  Serial.begin(9600);
  
  // 2. ESP32 এর সাথে কমিউনিকেশন (অবশ্যই 9600 হতে হবে)
  mySerial.begin(9600); 

  // মোটর পিন সেটআপ
  pinMode(IN1, OUTPUT); 
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); 
  pinMode(ENB, OUTPUT);

  // সার্ভো পিন সেটআপ
  baseServo.attach(11); // 4
  shoulderServo.attach(12); // 3
  elbowServo.attach(13); // 2
  gripServo.attach(4); // 1

  // শুরুতে সব থামিয়ে রাখা
  stopCar();
  baseServo.write(posBase);
  shoulderServo.write(posShoulder);
  elbowServo.write(posElbow);
  gripServo.write(posGrip);

  Serial.println("Robot Ready!");
}

void loop() {
  // যদি ESP32 থেকে কোনো ডাটা আসে
  if (mySerial.available() > 0) {
    String command = mySerial.readStringUntil('\n'); // ডাটা পড়া
    command.trim(); // স্পেস বা লাইন ব্রেক মুছে ফেলা
    Serial.println(command);
    processCommand(command);
  }
}
void processCommand(String c) {
  // --- গাড়ির কন্ট্রোল ---
  if (c == "FWD") { 
    drive(HIGH, LOW, HIGH, LOW);
    Serial.print("Car Derection: ");
    Serial.println(c);
   }
  else if (c == "BACK") { 
    drive(LOW, HIGH, LOW, HIGH);
    Serial.print("Car Derection: ");
    Serial.println(c);
   }
  else if (c == "LEFT") { 
    drive(LOW, HIGH, HIGH, LOW);
    Serial.print("Car Derection: ");
    Serial.println(c);
   }
  else if (c == "RIGHT") { 
    drive(HIGH, LOW, LOW, HIGH);
    Serial.print("Car Derection: ");
    Serial.println(c);
   }
  else if (c == "STOP") { 
    stopCar();
    Serial.print("Car Derection: ");
    Serial.println(c);
   }
  else if (c == "SPD_UP"){ 
    if (carSpeed < 255){
      carSpeed = carSpeed + 5;
      Serial.print("Car Speed: ");
      Serial.println(carSpeed);
    }
    else{
      carSpeed = 255;
      Serial.print("Car Speed: ");
      Serial.println(carSpeed);
    }
  }
  else if (c == "SPD_DN") {
     if (carSpeed > 100){
      carSpeed = carSpeed - 5;
      Serial.print("Car Speed: ");
      Serial.println(carSpeed);
     }
     else{
      carSpeed = 100;
      Serial.print("Car Speed: ");
      Serial.println(carSpeed);
    }
    }

  // --- সার্ভো কন্ট্রোল ---
  // A_STOP আসলে আমরা কিছু করছি না, কারণ সার্ভো পজিশন ধরে রাখে
  
  // For Base
  else if (c == "B_L"){
    if (posBase >2){
      posBase = posBase - 2;
      baseServo.write(posBase);
      Serial.print("Base Position: ");
      Serial.println(posBase);
    }
    else{
      posBase = 0;
      baseServo.write(posBase);
      Serial.print("Base Position: ");
      Serial.println(posBase);
    }
  }
  else if (c == "B_R"){
    if (posBase <178){
      posBase = posBase + 2;
      baseServo.write(posBase);
      Serial.print("Base Position: ");
      Serial.println(posBase);
    }
    else{
      posBase = 180;
      baseServo.write(posBase);
      Serial.print("Base Position: ");
      Serial.println(posBase);
    }
  }
  
  // For Shoulder
  else if (c == "S_U"){
    if (posShoulder >115){
      posShoulder = posShoulder - 2;
      shoulderServo.write(posShoulder);
      Serial.print("Shoulder Position: ");
      Serial.println(posShoulder);
    }
    else{
      posShoulder = 115;
      shoulderServo.write(posShoulder);
      Serial.print("Shoulder Position: ");
      Serial.println(posShoulder);
    }
  }
  else if (c == "S_D"){
    if (posShoulder < 150){
      posShoulder = posShoulder + 2;
      shoulderServo.write(posShoulder);
      Serial.print("Shoulder Position: ");
      Serial.println(posShoulder);
    }
    else{
      posShoulder = 150;
      shoulderServo.write(posShoulder);
      Serial.print("Shoulder Position: ");
      Serial.println(posShoulder);
    }
  }
  
  // For Elbow
  else if (c == "E_U"){
    if (posElbow > 2){
      posElbow = posElbow - 2;
      elbowServo.write(posElbow);
      Serial.print("Elbow Position: ");
      Serial.println(posElbow);
    }
    else{
      posElbow = 0;
      elbowServo.write(posElbow);
      Serial.print("Elbow Position: ");
      Serial.println(posElbow);
    }
  }
  else if (c == "E_D"){
    if (posElbow < 90){
      posElbow = posElbow + 2;
      elbowServo.write(posElbow);
      Serial.print("Elbow Position: ");
      Serial.println(posElbow);
    }
    else{
      posElbow = 90;
      elbowServo.write(posElbow);
      Serial.print("Elbow Position: ");
      Serial.println(posElbow);
    }
  }
  
  // For Grip
  else if (c == "G_OP"){
    if (posGrip < 80){
      posGrip = posGrip + 2;
      gripServo.write(posGrip);
      Serial.print("Grip Position: ");
      Serial.println(posGrip);
    }
    else{
      posGrip = 80;
      gripServo.write(posGrip);
      Serial.print("Grip Position: ");
      Serial.println(posGrip);
    }
  }
  else if (c == "G_CL"){
    if (posGrip > 25){
      posGrip = posGrip - 2;
      gripServo.write(posGrip);
      Serial.print("Grip Position: ");
      Serial.println(posGrip);
    }
    else{
      posGrip = 25;
      gripServo.write(posGrip);
      Serial.print("Grip Position: ");
      Serial.println(posGrip);
    }
  }
}

void drive(int a, int b, int c, int d) {
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  digitalWrite(IN1, a); 
  digitalWrite(IN2, b);
  digitalWrite(IN3, c); 
  digitalWrite(IN4, d);
}

void stopCar() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0); 
  analogWrite(ENB, 0);
}