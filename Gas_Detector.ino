// Multi-level Gas Detection System using MQ-5 + Arduino

const int mqPin = A0;
const int buttonPin = 2;
const int ledSafe = 5;
const int ledWarn = 4;
const int ledDanger = 3;
const int buzzerPin = 6;

const unsigned long sampleInterval = 200; // ms
const int filterWindow = 10;              // moving average window

int samples[filterWindow];
int indexSample = 0;
long sumSamples = 0;

int thresholdSafe = 200;   // auto-calibrated baseline
int thresholdWarn = 400;   // warning threshold
int thresholdDanger = 600; // danger threshold

unsigned long lastSampleTime = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledSafe, OUTPUT);
  pinMode(ledWarn, OUTPUT);
  pinMode(ledDanger, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Initialize filter buffer
  for (int i = 0; i < filterWindow; i++) {
    samples[i] = analogRead(mqPin);
    sumSamples += samples[i];
  }
}

void loop() {
  unsigned long currentMillis = millis();

  // --- Sampling with non-blocking timing ---
  if (currentMillis - lastSampleTime >= sampleInterval) {
    lastSampleTime = currentMillis;

    int raw = analogRead(mqPin);

    // Moving average filter
    sumSamples -= samples[indexSample];
    samples[indexSample] = raw;
    sumSamples += raw;
    indexSample = (indexSample + 1) % filterWindow;

    int filtered = sumSamples / filterWindow;

    // --- Classification ---
    if (filtered < thresholdWarn) {
      setState("SAFE");
    } else if (filtered < thresholdDanger) {
      setState("WARN");
    } else {
      setState("DANGER");
    }
  }

  // --- Auto calibration on button press ---
  if (digitalRead(buttonPin) == LOW) {
    int baseline = sumSamples / filterWindow;
    thresholdSafe = baseline;
    thresholdWarn = baseline + 200;
    thresholdDanger = baseline + 400;
  }
}

// --- Actuator control ---

  if (state == "SAFE") {
    digitalWrite(ledSafe, HIGH);
    digitalWrite(ledWarn, LOW);
    digitalWrite(ledDanger, LOW);
    digitalWrite(buzzerPin, LOW);
  } else if (state == "WARN") {
    digitalWrite(ledSafe, LOW);
    digitalWrite(ledWarn, HIGH);
    digitalWrite(ledDanger, LOW);
    digitalWrite(buzzerPin, LOW);
  } else if (state == "DANGER") {
    digitalWrite(ledSafe, LOW);
    digitalWrite(ledWarn, LOW);
    digitalWrite(ledDanger, HIGH);
    digitalWrite(buzzerPin, HIGH);
  }
}