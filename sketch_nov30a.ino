#define TRIGPIN  5
#define ECHOPIN  18

float readDistanceCm() {
  // Send 10 µs trigger pulse
  digitalWrite(TRIGPIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGPIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGPIN, LOW);

  // Wait for echo (timeout 30 ms ≈ 5 m max)
  unsigned long duration = pulseIn(ECHOPIN, HIGH, 30000);
  if (duration == 0) return -1;   // no echo / out of range

  // Speed of sound ≈ 0.0343 cm/µs, divided by 2 for round trip
  return duration * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIGPIN, OUTPUT);
  pinMode(ECHOPIN, INPUT);
}

void loop() {
  float distance = readDistanceCm();

  Serial.print("Distance: ");
  if (distance < 0) {
    Serial.println("Out of range");
  } else {
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(500);
}