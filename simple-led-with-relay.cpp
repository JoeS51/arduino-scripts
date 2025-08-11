int relayPin = 7;

void setup() {
	pinMode(relayPin, OUTPUT);
	pinMode(8, OUTPUT);
  
	digitalWrite(7, HIGH);
	digitalWrite(8, HIGH);
}

void loop() {
	digitalWrite(relayPin, LOW);
	delay(1000);
	digitalWrite(relayPin, HIGH);
	delay(1000);
}
