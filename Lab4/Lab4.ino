const int ledAndBuzz = 13;
const int rheostat = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(ledAndBuzz,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  float read = analogRead(rheostat)/1023.0*5.0;
  
  if(read >= 3.0){
    digitalWrite(ledAndBuzz,HIGH);
  }
  else if(read < 2.5){
    digitalWrite(ledAndBuzz,LOW);
  }

  Serial.println(read);
}
