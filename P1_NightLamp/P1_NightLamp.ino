// P1 - Night Lamp
// LDR on A0 (more light = higher reading), button D2, lamp LED D5, status LED D6, buzzer D8

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int ldrPin    = A0;
int buttonPin = 2;
int lampPin   = 5;
int statusPin = 6;
int buzzerPin = 8;

int T    = 400;   // karanlik esigi
int BEEP = 100;   // bip suresi (ms)

int state = 0;         // 0 = sistem kapali, 1 = acik
int lampOn = 0;        // lambanin onceki durumu (bip icin)
int lastButton = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(lampPin, OUTPUT);
  pinMode(statusPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P1 T="); Serial.print(T);
  Serial.print(" BEEP="); Serial.println(BEEP);
}

void loop() {
  // buton: basildigi anda (HIGH -> LOW) bir kez toggle
  int b = digitalRead(buttonPin);
  if (b == LOW && lastButton == HIGH) {
    state = !state;
    delay(50);  // debounce
  }
  lastButton = b;

  digitalWrite(statusPin, state);

  int ldr = analogRead(ldrPin);
  int shouldBeOn = (state == 1 && ldr < T);

  if (shouldBeOn && !lampOn) {          // lamba yeni yandi -> tek bip
    digitalWrite(lampPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    delay(BEEP);
    digitalWrite(buzzerPin, LOW);
  }
  if (!shouldBeOn) {
    digitalWrite(lampPin, LOW);
  }
  lampOn = shouldBeOn;
}
