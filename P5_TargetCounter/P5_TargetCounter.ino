// P5 - Target Counter
// Pot A0, button D2, bit0 D5, bit1 D6, bit2 D7

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int potPin    = A0;
int buttonPin = 2;
int bit0 = 5, bit1 = 6, bit2 = 7;

int TMIN = 1, TMAX = 7;
int BLINKS = 3;

int count = 0;
int lastButton = HIGH;

void showCount(int n) {
  digitalWrite(bit0, (n >> 0) & 1);
  digitalWrite(bit1, (n >> 1) & 1);
  digitalWrite(bit2, (n >> 2) & 1);
}

int readTarget() {
  // 0-1023 araligini 7 esit parcaya boler (map(...,1,7) 7'ye sadece 1023'te ulasir)
  return map(analogRead(potPin), 0, 1024, TMIN, TMAX + 1);
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(bit0, OUTPUT);
  pinMode(bit1, OUTPUT);
  pinMode(bit2, OUTPUT);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P5 TARGET="); Serial.print(TMIN);
  Serial.print("-"); Serial.print(TMAX);
  Serial.print(" BLINKS="); Serial.println(BLINKS);
  showCount(0);
}

void loop() {
  int b = digitalRead(buttonPin);
  if (b == LOW && lastButton == HIGH) {
    count++;
    int target = readTarget();
    Serial.print("Count: "); Serial.print(count);
    Serial.print("  Target: "); Serial.println(target);
    showCount(count);

    // >= : hedef sayacin altina dusurulurse de sifirlanir
    if (count >= target) {
      delay(300);
      for (int i = 0; i < BLINKS; i++) {
        showCount(7);  delay(250);
        showCount(0);  delay(250);
      }
      count = 0;
      showCount(0);
    }
    delay(50);
  }
  lastButton = b;
}
