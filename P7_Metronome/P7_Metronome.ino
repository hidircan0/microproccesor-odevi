// P7 - Metronome
// Pot A0, button D2, beat LED D5, accent LED D6, buzzer D8

const char* STUDENT_ID = "23091390000";   // <-- kendi numaran

int potPin    = A0;
int buttonPin = 2;
int beatPin   = 5;
int accentPin = 6;
int buzzerPin = 8;

int BPM_MIN = 60, BPM_MAX = 180;
int PULSE   = 50;   // her vurusta acik kalma suresi (ms)
int ACCENT  = 4;    // her 4. vurus

int running = 0;
int lastButton = HIGH;
int beatCount = 0;
unsigned long lastBeat = 0;
int pulseOn = 0;

void allOff() {
  digitalWrite(beatPin, LOW);
  digitalWrite(accentPin, LOW);
  digitalWrite(buzzerPin, LOW);
  pulseOn = 0;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(beatPin, OUTPUT);
  pinMode(accentPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.print("ID "); Serial.print(STUDENT_ID);
  Serial.print(" P7 BPM="); Serial.print(BPM_MIN);
  Serial.print("-"); Serial.print(BPM_MAX);
  Serial.print(" ACCENT="); Serial.println(ACCENT);
}

void loop() {
  int b = digitalRead(buttonPin);
  if (b == LOW && lastButton == HIGH) {
    running = !running;
    allOff();
    if (running) {
      beatCount = 0;
      lastBeat = millis() - 100000UL;   // ilk vurus hemen gelsin
    }
    delay(50);
  }
  lastButton = b;

  if (!running) return;

  int bpm = map(analogRead(potPin), 0, 1023, BPM_MIN, BPM_MAX);
  unsigned long interval = 60000UL / bpm;
  unsigned long now = millis();

  if (now - lastBeat >= interval) {          // yeni vurus
    lastBeat = now;
    beatCount++;
    digitalWrite(beatPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    if (beatCount % ACCENT == 0) digitalWrite(accentPin, HIGH);
    pulseOn = 1;
  }

  if (pulseOn && now - lastBeat >= (unsigned long)PULSE) {   // 50 ms sonra kapat
    allOff();
  }
}
