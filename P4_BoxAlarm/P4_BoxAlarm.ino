// P4 - Box Alarm
// LDR A0, button D2, armed LED D5, alarm LED D6, buzzer D8

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int ldrPin    = A0;
int buttonPin = 2;
int armedPin  = 5;
int alarmPin  = 6;
int buzzerPin = 8;

int T = 600;          // isik esigi
int BLINK = 200;      // yanip sonme yarim periyodu (ms)

int armed = 0;
int lastButton = HIGH;
int blinkState = LOW;
unsigned long lastBlink = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(armedPin, OUTPUT);
  pinMode(alarmPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P4 T="); Serial.print(T);
  Serial.print(" BLINK="); Serial.println(BLINK);
}

void loop() {
  int b = digitalRead(buttonPin);
  if (b == LOW && lastButton == HIGH) {
    armed = !armed;
    delay(50);
  }
  lastButton = b;

  digitalWrite(armedPin, armed);

  int ldr = analogRead(ldrPin);

  if (armed && ldr > T) {
    // millis ile yanip sonme: delay yok, buton her an okunur
    if (millis() - lastBlink >= (unsigned long)BLINK) {
      lastBlink = millis();
      blinkState = !blinkState;
      digitalWrite(alarmPin, blinkState);
    }
    digitalWrite(buzzerPin, HIGH);
  } else {
    blinkState = LOW;
    digitalWrite(alarmPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }
}
