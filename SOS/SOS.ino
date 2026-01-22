int interval = 250;

void setup() {
  // put your setup code here, to run once:
  pinMode(11,OUTPUT);
  pinMode(13,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  beep(interval);
  delay(interval);
  beep(interval);
  delay(interval);
  beep(interval);
  delay(3*interval);
  beep(3*interval);
  delay(interval);
  beep(3*interval);
  delay(interval);
  beep(3*interval);
  delay(3*interval);
  beep(interval);
  delay(interval);
  beep(interval);
  delay(interval);
  beep(interval);
  delay(7*interval);
}

void beep(int interval){
  digitalWrite(13,HIGH);
  analogWrite(11,200);
  delay(interval);
  digitalWrite(13,LOW);
  analogWrite(11,0);
}


