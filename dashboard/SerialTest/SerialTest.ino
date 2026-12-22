void setup() {
    Serial.begin(115200);
}

void loop() {
    Serial.println("LAYER=0");
    delay(2000);
    Serial.println("LAYER=2");
    delay(2000);
}
