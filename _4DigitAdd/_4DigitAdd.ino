int sum = 0;
const int MAXINDEX = 5;
char numStr[MAXINDEX+1];
int num;
int index = 0;
bool scndNum = 0;
bool invalidNumber = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(Serial.available()){
    char ch = Serial.read();
    if(index <= MAXINDEX && ((ch == '-' && index == 0 ) || ( ch >= '0' && ch <= '9'))){
      numStr[index++] = ch;
    }
    else if(ch == '\n' && index != 0 && (index != 1 || numStr[0] != '-')){
      numStr[index] = 0;
      index = 0;
      num = atoi(numStr);
      if(num > 9999 || num < -9999){
        Serial.println("Number must be 4 digits maximum");
      }
      else{
        Serial.println(num);
        sum += num;
        if(scndNum){
          Serial.println(sum);
          scndNum = 0;
          sum = 0;
        }
        else
          scndNum = 1;        
      }
    }
    else{
      index = 0;
      invalidNumber = 1;
    }
    if( ch=='\n' && invalidNumber){
      Serial.println("Invalid Number");
      invalidNumber = 0;
    }
  }
}
