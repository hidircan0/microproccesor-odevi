// P6 - Parking Barrier
// Pot A0, button D2, green D5, red D6, servo D9

#include <Servo.h>

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int potPin    = A0;
int buttonPin = 2;
int greenPin  = 5;
int redPin    = 6;
int servoPin  = 9;

int CLOSED = 0, OPEN = 90;
int OPEN_MIN = 2000, OPEN_MAX = 8000;

Servo barrier;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(greenPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  barrier.attach(servoPin);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P6 OPEN="); Serial.print(OPEN_MIN);
  Serial.print("-"); Serial.println(OPEN_MAX);

  barrier.write(CLOSED);
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, LOW);
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    long openTime = map(analogRead(potPin), 0, 1023, OPEN_MIN, OPEN_MAX);
    Serial.print("Open time: "); Serial.print(openTime); Serial.println(" ms");

    barrier.write(OPEN);
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    delay(openTime);

    barrier.write(CLOSED);
    digitalWrite(greenPin, LOW);
    digitalWrite(redPin, HIGH);

    while (digitalRead(buttonPin) == LOW) {}   // basili tutulursa tekrar acma
    delay(50);
  }
}
