
bool lastRead = LOW;
bool currRead = LOW;
int debounceTime = 10;
int greenLed = 7;
int blueLed = 8;
int input = 4;
int count = 0;
bool cur = LOW;
bool last = LOW;

void setup() {
  // put your setup code here, to run once:
  pinMode(input,INPUT);
  pinMode(blueLed,OUTPUT);
  pinMode(greenLed,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(count < 2000){
    digitalWrite(greenLed,LOW);
    digitalWrite(blueLed,HIGH);
  }else if(count < 4000){
    digitalWrite(greenLed,HIGH);
    digitalWrite(blueLed,LOW);
  }
  count += debounceTime;
  count %= 4000;
  cur = debounce(input);
  if(cur == HIGH && last == LOW){
    if(count < 2000)
      count = 2000;
     else if(count < 4000){
      count = 0;
     }
  }
  last = cur;
}

bool debounce(int input){
  int i;
  for(i = 0;i<debounceTime;i++){
    currRead = digitalRead(input);
    delay(1);
    lastRead = currRead;
    currRead = digitalRead(input);
    if(currRead != lastRead)
      i = 0;
  }
  return currRead;
  
  
}

