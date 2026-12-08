// P8 - Light Meter Needle
// LDR A0, button D2, hold LED D5, warning LED D6, servo D9

#include <Servo.h>

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int ldrPin    = A0;
int buttonPin = 2;
int holdPin   = 5;
int warnPin   = 6;
int servoPin  = 9;

int T = 700;   // uyari esigi

Servo needle;
int hold = 0;
int lastButton = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(holdPin, OUTPUT);
  pinMode(warnPin, OUTPUT);
  needle.attach(servoPin);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P8 T="); Serial.println(T);
}

void loop() {
  int b = digitalRead(buttonPin);
  if (b == LOW && lastButton == HIGH) {
    hold = !hold;
    delay(50);
  }
  lastButton = b;

  int ldr = analogRead(ldrPin);

  digitalWrite(holdPin, hold);
  digitalWrite(warnPin, ldr > T);          // hold'da da calisir

  if (!hold) {
    int angle = map(ldr, 0, 1023, 0, 180);
    needle.write(angle);
  }
  delay(15);   // servoya zaman tanir
}
