int data;

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {
  if(Serial.available()!=0){
    python=Serial.readString();
    if(python=='a'){
      digitalWrite(LED_BUILTIN,HIGH);
    }
    else if(python=='b'){
      digitalWrite(LED_BUILTIN,LOW);
    }

  }

}
