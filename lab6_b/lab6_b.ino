#include <IR.h>
#include <Servo.h>
int RECV_PIN=2;
int result;
Servo myservo;
int potpin=0;
int val=0;
int tempVal=0;
bool entered = LOW;

IRrecv irrecv(RECV_PIN);
decode_results results;
void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn();
  pinMode(13,OUTPUT);
  myservo.attach(9);
  myservo.write(0);
  Serial.print("Input: ");
}

void loop() {
//  digitalWrite(13,state);
//  delay(1000);
  if (irrecv.decode(&results)){
    result=results.value;
   Serial.println(results.value);
    switch(result){
      case 559223 :
      tempVal=0;
      break;
      case 532703 :
      tempVal=1;
      break;
      case 565343 :
      tempVal=2;
      break;
      case 549023 :
      tempVal=3;
      break;
      case 528623 :
      tempVal=4;
      break;
      case 561263 :
      tempVal=5;
      break;
      case 544943 :
      tempVal=6;
      break;
      case 536783 :
      tempVal=7;
      break;
      case 569423 :
      tempVal=8;
      break;
      case 553103 :
      tempVal=9;
      break;
      case 571463 :
      tempVal=-1;
      break;
      case 563303 :
      val+=10;
      tempVal=-1;
      Serial.print("up by 10");
      break;
      case 557693 :
      val-=10;
      tempVal=-1;
      Serial.print("down by 10");
      break;
      default:
      tempVal=-2;
      
    }

    irrecv.resume();
    if(tempVal==-1){
      entered = HIGH;
       Serial.println();
     if(val>180){
       val=180;
       Serial.println("Can't up");
     }
      else if (val<0){
        val=0;
        Serial.println("Can't down");
      }
      myservo.write(val);
      Serial.print("Servo angle: ");
      Serial.println(val);
      Serial.print("Input: ");
    
  }
  else if(tempVal!=-2){
    if(entered)
      val=0;
    val=val*10+tempVal;
    entered = LOW;
    Serial.print(tempVal);
  }
  
  }

  
}
