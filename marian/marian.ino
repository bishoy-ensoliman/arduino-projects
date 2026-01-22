
const int batteryPin=0;
const int ledPin =13;

void setup() {
  
pinMode(ledPin,OUTPUT);
Serial.begin(9600);
}

void loop() {
 int val=analogRead(batteryPin);
 if (val>613.8){
  digitalWrite(ledPin,HIGH);
 }
 if (val<511.5){
  digitalWrite(ledPin,LOW);
 }
 float volts=(val/1023.0)*5;
 Serial.println(volts);
}
