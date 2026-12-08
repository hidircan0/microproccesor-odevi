// P3 - Pedestrian Crossing
// Pot A0, button D2, red D5, yellow D6, green D7

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int potPin    = A0;
int buttonPin = 2;
int redPin = 5, yellowPin = 6, greenPin = 7;

int YELLOW_MS = 2000;
int RED_MIN   = 2000;
int RED_MAX   = 6000;

void setLights(int r, int y, int g) {
  digitalWrite(redPin, r);
  digitalWrite(yellowPin, y);
  digitalWrite(greenPin, g);
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P3 YELLOW="); Serial.print(YELLOW_MS);
  Serial.print(" RED="); Serial.print(RED_MIN);
  Serial.print("-"); Serial.println(RED_MAX);

  setLights(LOW, LOW, HIGH);   // dinlenme: yesil
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    long redTime = map(analogRead(potPin), 0, 1023, RED_MIN, RED_MAX);
    Serial.print("Red time: "); Serial.print(redTime); Serial.println(" ms");

    setLights(LOW, HIGH, LOW);   // sari
    delay(YELLOW_MS);
    setLights(HIGH, LOW, LOW);   // kirmizi
    delay(redTime);
    setLights(LOW, LOW, HIGH);   // tekrar yesil

    // buton hala basiliysa ikinci bir dongu baslamasin
    while (digitalRead(buttonPin) == LOW) {}
    delay(50);
  }
}
