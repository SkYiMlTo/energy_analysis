int sensorPin = A0;
float voltage = 0;
float current = 0;

const unsigned long MEASURE_TIME = 600000;

void setup() {
  Serial.begin(9600);
  Serial.println("time_s,current_A");
  delay(5000);
}

void loop() {
  unsigned long t = millis();

  if (t <= MEASURE_TIME) {
    int value = analogRead(sensorPin);
    voltage = (value * 5.0) / 1023.0;
    current = (voltage - 2.5) / 0.1;

    Serial.print(t / 1000.0);
    Serial.print(",");
    Serial.println(current);

    delay(100);  // tempo
  }
  // Stop logging after 10 mins
}
