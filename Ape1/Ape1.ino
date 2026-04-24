  
  int led = 13;
void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);

}

void loop() {
  for  (int i=0;i<=10;i++){
    digitalWrite(led, HIGH);
    delay(1000);
  	Serial.println("Prendido");

    digitalWrite(led, LOW);
	Serial.println("Apaga");
      delay(1000);
  }
  
}
