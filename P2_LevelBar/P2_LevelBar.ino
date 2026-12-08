// P2 - Level Bar
// Pot A0, button D2, LEDs D5 / D6 / D7

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int potPin    = A0;
int buttonPin = 2;
int led1 = 5, led2 = 6, led3 = 7;

int L1 = 250, L2 = 500, L3 = 750;   // esikler

int hold = 0;          // 0 = pot'u takip et, 1 = dondur
int level = 0;         // yanan LED sayisi (0-3)
int lastButton = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P2 L1="); Serial.print(L1);
  Serial.print(" L2="); Serial.print(L2);
  Serial.print(" L3="); Serial.println(L3);
}

void loop() {
  int b = digitalRead(buttonPin);
  if (b == LOW && lastButton == HIGH) {
    hold = !hold;
    delay(50);
  }
  lastButton = b;

  if (!hold) {
    int pot = analogRead(potPin);
    level = 0;
    if (pot > L1) level = 1;
    if (pot > L2) level = 2;
    if (pot > L3) level = 3;
  }

  digitalWrite(led1, level >= 1);
  digitalWrite(led2, level >= 2);
  digitalWrite(led3, level >= 3);
}
