#define PIEZO_PIN A0
#define VIB_DIGITAL_PIN 2
#define PIEZO_THRESHOLD 30   // Adjust based on noise
#define SAMPLE_WINDOW 500    // 500ms window (updates 2 times per second)

volatile unsigned long digitalPulseCount = 0;

// Interrupt for the Digital Vibration Sensor
void countDigitalPulse() {
  digitalPulseCount++;
}

void setup() {
  Serial.begin(9600);
  pinMode(PIEZO_PIN, INPUT);
  pinMode(VIB_DIGITAL_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(VIB_DIGITAL_PIN), countDigitalPulse, FALLING);
}

void loop() {
  unsigned long startMillis = millis();
  int piezoPulseCount = 0;
  bool piezoAbove = false;
  int peakValue = 0;

  // Measurement Window
  while (millis() - startMillis < SAMPLE_WINDOW) {
    // Read Analog Piezo
    int sample = analogRead(PIEZO_PIN);
    
    // Track Peak for Pressure Reference
    if (sample > peakValue) peakValue = sample;

    // Detect Piezo Hz (Logic: Count crossings)
    if (sample > PIEZO_THRESHOLD && !piezoAbove) {
      piezoPulseCount++;
      piezoAbove = true;
    } else if (sample < PIEZO_THRESHOLD && piezoAbove) {
      piezoAbove = false;
    }
  

  // Frequency Logic: (Pulses * 1000ms) / windowTime
  float piezoHz = (piezoPulseCount * 100.0) / SAMPLE_WINDOW;
  float digitalHz = (digitalPulseCount * 1000.0) / SAMPLE_WINDOW;
  float pressureV = peakValue * (5.0 / 1023.0);

  // Output
  Serial.print("Piezo: ");
  Serial.print(piezoHz);
  Serial.print("Hz (");
  Serial.print(pressureV);
  Serial.print("V) | Digital Sensor: ");
  Serial.print(digitalHz);
  Serial.println("Hz");
  Serial.println(analogRead(A0));
  // Reset counters for next window
  digitalPulseCount = 0;
}
}