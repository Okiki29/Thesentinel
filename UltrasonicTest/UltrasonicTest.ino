const int TRIG_PIN = 16;
const int ECHO_PIN = 23;

long duration;
float cms, inches;



void setup() {

  //Serial Port begin
  Serial.begin(115200);

  //Define inputs and outputs
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, LOW);
  

  duration = pulseIn(ECHO_PIN, HIGH);

  cms = (duration/2) / 29.1;
  inches = (duration/2) / 74;

  Serial.print(inches);
  Serial.print("in, ");
  Serial.print(cms);
  Serial.print("cm");
  Serial.println();

  delay(250);

}
