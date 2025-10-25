#include <Arduino.h>
#include <Servo.h>

Servo myservo;
unsigned int minimum = 4000;
unsigned int maximum = 0;
const int ledPin = 14;

void calibrate() {
  for (int i = 0; i < 20; ++i) {
    unsigned int num = analogRead(13);
    digitalWrite(ledPin, HIGH);
    Serial.print(num);
    Serial.print("\n");
    if (num > maximum) {
        maximum = num;
    }
    else if (num < minimum) {
      minimum = num;
    }
    delay(250);
    digitalWrite(ledPin, LOW);
    delay(250);
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  myservo.attach(33);
  pinMode(ledPin, OUTPUT);
  calibrate();
  Serial.print("Done calibrating!\n");
}

void loop() {
// put your main code here, to run repeatedly
  unsigned int num = analogRead(13);
  if (num > maximum) {
    num = maximum;
  }
  else if (num < minimum) {
    num = minimum;
  }
  double percent = (double)(num - minimum) / (maximum - minimum);
  int temp = 179 * percent;
  myservo.write(temp);
}











