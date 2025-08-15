#define TRIG_PIN D1       // Trigger pin of HC-SR04
#define ECHO_PIN D2       // Echo pin of HC-SR04

#define MOTOR_IN1 D5      // L298N IN1
#define MOTOR_IN2 D6      // L298N IN2

long duration;
int distance;

void setup() {
  Serial.begin(115200);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  // Initially turn OFF the pump
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
}

void loop() {
  // Trigger ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time and convert to distance
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Logic: if distance > 15 cm, tank is empty → turn ON pump
  if (distance > 15) {
    digitalWrite(MOTOR_IN1, HIGH);
    pumpStatus = true;
  } else {
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);  // Motor OFF
    Serial.println("Tank full → Pump OFF");
  }

  delay(2000);  // Wait before next check
}
