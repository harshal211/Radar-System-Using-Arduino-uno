#include <Servo.h>
Servo radarServo;
const int trigPin=10, echoPin=11, servoPin=9;
long duration; int distance;

int readDistance(){
  digitalWrite(trigPin,LOW); delayMicroseconds(2);
  digitalWrite(trigPin,HIGH); delayMicroseconds(10);
  digitalWrite(trigPin,LOW);
  duration=pulseIn(echoPin,HIGH,30000);
  if(duration==0) return 400;
  int d=duration*0.0343/2;
  return d>400?400:d;
}

void setup(){
  Serial.begin(9600);
  radarServo.attach(servoPin);
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);
  radarServo.write(90);
  delay(1000);
}

void loop(){
  for(int a=15;a<=165;a++){
    radarServo.write(a); delay(20);
    Serial.print(a); Serial.print(","); Serial.println(readDistance());
  }
  for(int a=165;a>=15;a--){
    radarServo.write(a); delay(20);
    Serial.print(a); Serial.print(","); Serial.println(readDistance());
  }
}

