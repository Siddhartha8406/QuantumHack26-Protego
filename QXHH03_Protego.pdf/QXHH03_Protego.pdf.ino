int IR[6] = {6,7,8,9,10,11};

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 6; i++) {
    pinMode(IR[i], INPUT);
  }
}

void loop() {
  int sensor[6];

  for (int i = 0; i < 6; i++) {
    sensor[i] = digitalRead(IR[i]);
  }

  for (int i = 0; i < 6; i++) {
    Serial.print(sensor[i]);
    Serial.print(" ");
  }
  Serial.println();

  delay(100);
}