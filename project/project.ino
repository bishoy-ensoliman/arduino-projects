//#include <PS2Keyboard.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>



#define DEBUG true
     
SoftwareSerial esp8266(5,6); // make RX Arduino line is pin 2, make TX Arduino line is pin 3.
                             // This means that you need to connect the TX line from the esp to the Arduino's pin 2
                             // and the RX line from the esp to the Arduino's pin 3
//written hard coded
#define ESP_SSID "Nady El3aila Elmokadasa" // Your network name here
#define ESP_PASS "nady31592" // Your network password here

#define HOST     "www.adafruit.com"     // Host to contact 16
#define PAGE     "/testwifi/index.html" // Web page to request20
#define PORT     80                     // 80 = HTTP default port


const int DataPin = 3;
const int IRQpin =  2;

char history[25][17];
int currentString = 0;
int lastIndex = 0;
char inputbuffer[17];
char receivedbuffer[17];
int currentChar = 0;
int recbufindex = 0;
int timer = 0;
int connectionId = 0;
char buffer[50];

//PS2Keyboard keyboard;


// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(12, 11, 10, 9, 8, 7);

String sendData(String command, const int timeout, boolean debug)
    {
       
        String response = "";        
        esp8266.print(command); // send the read character to the esp8266
        long int time = millis();        
        while( (time+timeout) > millis())
        {
          while(esp8266.available())
          {            
            // The esp has data so display its output to the serial window 
            char c = esp8266.read(); // read the next character.
            response+=c;
          }  
        }        
        if(debug)
        {
          Serial.print(response);
        }        
        return response;

    }

void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(0,0);
  lcd.print("Initializing.....");
  delay(1000);
 // keyboard.begin(DataPin, IRQpin);
  Serial.begin(9600);
  esp8266.begin(115200); // esp's baud rate
  sendData("AT+RST\r\n",2000,DEBUG); // reset module
  //sendData("AT+CIOBAUD=9600\r\n",1000,DEBUG); // set baud rate
  //esp8266.begin(9600); //esp's baud rate
  sendData("AT+CWMODE=1\r\n",1000,DEBUG); // configure as access point
  
  sendData("AT+CIPMUX=0\r\n",1000,DEBUG); // configure for multiple connections
  //sendData("AT+CIPSERVER=1,80\r\n",1000,DEBUG); // turn on server on port 80
  
  
  sendData("AT+CWJAP=\"test\",\"0123456789*\"\r\n",10000,DEBUG); // enter the wifi
  sendData("AT+CIFSR\r\n",2000,DEBUG); // get ip address
 // Serial.print("Connecting to host...");
  sendData("AT+CIPSTART=\"TCP\",\"192.168.101.1\",3000\r\n",2000,DEBUG); // connect to tcp
 // Serial.print("Requesting page...");      
  //sendData("AT+CIPMODE=1\r\n",2000,DEBUG);
  //sendData("AT+CIPSEND\r\n",5000,DEBUG);      
       
  lcd.clear();
  lcd.setCursor(0,1);
}

void loop() {
  //sendData("AT+CIPSTART=\"TCP\",\"192.168.101.1\",8080\r\n",5000,DEBUG); // connect to tcp
  if(esp8266.available()){
    //wifi read;
    while(esp8266.available()){
      char c = esp8266.read(); // read the next character.
      receivedbuffer[recbufindex] = c;
      recbufindex++;
    }
    receivedbuffer[recbufindex] = 0;
    recbufindex = 0;
    if(esp8266.find("+IPD,")){
         delay(1000);
         connectionId = esp8266.read()-48; // subtract 48 because the read() function returns 
                                               // the ASCII decimal value and 0 (the first decimal number) starts at 48
    }
    else{   
      if(strcmp("ack",receivedbuffer)==0){//my msg was received 
          lcd.setCursor(0,1);       
          lcd.print("    msg sent    ");
      }else{
          //send "ack"
          wifiSend("ack");
          strcpy(history[lastIndex],receivedbuffer);
          currentString = lastIndex;
          lastIndex++;
          lcd.setCursor(0,0);
          lcd.print("                ");
          lcd.setCursor(0,0);
          //lcd.autoscroll();
          lcd.print(receivedbuffer);
      }
    }
  }
/*  if (keyboard.available()) {
    
    // read the next key
    char c = keyboard.read();
    
    // check for some of the special keys
    
    if (c == PS2_ENTER) {
      inputbuffer[currentChar] = 0;
      currentChar = 0;   
      lcd.setCursor(0,1);
      lcd.print("Sending.........");   
      //send string wifi 
      String ans = wifiSend(inputbuffer);
      if(ans.indexOf('O')==(ans.length()-4)){
            lcd.setCursor(0,1);       
            lcd.print("                ");
            lcd.setCursor(0,1);       
            lcd.print("MSG SENT");
      }
      else{
            lcd.setCursor(0,1);       
            lcd.print("                ");
            lcd.setCursor(0,1);       
            lcd.print("MSG FAILED");
      }
      while(1){
            if(esp8266.available()){
                //wifi read
                while(esp8266.available()){
                  char c = esp8266.read(); // read the next character.
                  receivedbuffer[recbufindex] = c;
                  recbufindex++;
                }
                receivedbuffer[recbufindex] = 0;
                recbufindex = 0;
                if(strcmp("ack",receivedbuffer)==0){//my msg was received 
                    lcd.setCursor(0,1);       
                    lcd.print("    msg sent    ");
                    break;
                }else{
                    strcpy(history[lastIndex],receivedbuffer);
                    currentString = lastIndex;
                    lastIndex++;
                    //send "ack"
                    wifiSend("ack"); 
                    lcd.setCursor(0,0);
                    lcd.print("                ");
                    lcd.setCursor(0,0);
                   // lcd.autoscroll();
                    lcd.print(receivedbuffer);
    
                }
            }
            delay(1);
            timer++;
            if(timer >=5000){//if sends in low speed then increase it
              break;
            }
      }
      //if(timer >=5000){
        //lcd.setCursor(0,1);       
  //      lcd.print("   msg failed   ");
    //    timer = 0;
      //}
     // else{
        strcpy(history[lastIndex],inputbuffer);
        currentString = lastIndex;
        lastIndex++;
        lcd.setCursor(0,0);
        lcd.print("                ");
        lcd.setCursor(0,0);
       // lcd.autoscroll();
        lcd.print(inputbuffer);
      //}
      //Serial.println();
    } else if (c == PS2_TAB) {
      //Serial.print("  ");
    }else if (c == PS2_BACKSPACE) {
      if(currentChar >= 0){
        lcd.setCursor(currentChar,1);
        lcd.print(" ");
        inputbuffer[currentChar] = 0;
        if(currentChar > 0)
          currentChar--;
      }
    } else if (c == PS2_ESC) {
      //Serial.print("[ESC]");
    } else if (c == PS2_PAGEDOWN) {
      //Serial.print("[PgDn]");
    } else if (c == PS2_PAGEUP) {
      //Serial.print("[PgUp]");
    } else if (c == PS2_LEFTARROW) {
      //Serial.print("[Left]");
    } else if (c == PS2_RIGHTARROW) {
      //Serial.print("[Right]");
    } else if (c == PS2_UPARROW) {
      currentString--;
      if(currentString < 0){
        currentString = 0;
      }
      flashLcd();
    } else if (c == PS2_DOWNARROW) {
      currentString++;
      if(currentString >= lastIndex){
        currentString = lastIndex-1;
      }
      flashLcd();
    } else if (c == PS2_DELETE) {
      //Serial.print("[Del]");
    } else {
      inputbuffer[currentChar] = c;
      if(currentChar == 0){
        lcd.setCursor(0,1);
        lcd.print("                ");
      }
      lcd.setCursor(currentChar,1);
      lcd.print(c);
      currentChar++;
      // otherwise, just print all normal characters
      //Serial.print(c);
    }
  }*/
 // sendData("AT+CIPCLOSE\r\n",5000,DEBUG); // connect to tcp
}

void flashLcd(){
    lcd.setCursor(0,0);
    lcd.print("                ");
    lcd.setCursor(0,0);
    //lcd.autoscroll();
    lcd.print(history[currentString]);
}




String wifiSend(char* string){
 // sendData("AT+CIPSTART=\"TCP\",\"192.168.101.1\",3000\r\n",2000,DEBUG); // connect to tcp
  String cipSend = "AT+CIPSEND=";
         cipSend +=strlen(string);
         cipSend +="\r\n";   
  sendData(cipSend,2000,DEBUG);
  cipSend = "AT+CIPSEND=\"";
  cipSend += string;
  cipSend += "\"\r\n";
  return sendData(cipSend,2000,DEBUG); 
}

