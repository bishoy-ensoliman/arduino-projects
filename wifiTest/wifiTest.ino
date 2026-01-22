   #include <LiquidCrystal.h>
    #include <SoftwareSerial.h>
    LiquidCrystal lcd(12, 11, 10, 9, 8, 7);
     #define DEBUG true
     char arr[1000];
     int index=0;
    SoftwareSerial esp8266(5,6); // make RX Arduino line is pin 2, make TX Arduino line is pin 3.
                                 // This means that you need to connect the TX line from the esp to the Arduino's pin 2
                                 // and the RX line from the esp to the Arduino's pin 3
    void setup()
    {
      Serial.begin(9600);
      lcd.begin(16, 2);
      lcd.print("hello, world!");
      //esp8266.begin(115200); // your esp's baud rate might be different
      //sendData("AT+RST\r\n",2000,DEBUG); // reset module
      //sendData("AT+CIOBAUD=9600\r\n",1000,DEBUG); // set baud rate
      esp8266.begin(9600); //esp's baud rate

      sendData("AT+CWMODE=1\r\n",1000,DEBUG); // configure as access point
  
      sendData("AT+CIPMUX=0\r\n",1000,DEBUG); // configure for multiple connections
  
  
  
  sendData("AT+CWJAP=\"test\",\"0123456789*\"\r\n",10000,DEBUG); // enter the wifi
  sendData("AT+CIFSR\r\n",2000,DEBUG); // get ip address
      
      /*
      sendData("AT+CWMODE=2\r\n",1000,DEBUG); // configure as access point
      sendData("AT+CIFSR\r\n",1000,DEBUG); // get ip address
      sendData("AT+CIPMUX=1\r\n",1000,DEBUG); // configure for multiple connections
      sendData("AT+CIPSERVER=1,80\r\n",1000,DEBUG); // turn on server on port 80
   
    */}

    void loop()
    {
      if(esp8266.available()) // check if the esp is sending a message 
      {
        while(esp8266.available())
        {
          // The esp has data so display its output to the serial window 
          arr[index++] = esp8266.read(); // read the next character.
          
        }  
         arr[index]=0;
        Serial.write(arr);
        index = 0;
      }
      
     
      
      if(Serial.available())
      {
        // the following delay is required because otherwise the arduino will read the first letter of the command but not the rest
        // In other words without the delay if you use AT+RST, for example, the Arduino will read the letter A send it, then read the rest and send it
        // but we want to send everything at the same time.
        delay(1000); 
        
        String command="";
        
        while(Serial.available()) // read the command character by character
        {
            // read one character
          command+=(char)Serial.read();
        }
        esp8266.println(command); // send the read character to the esp8266
      }
    }
     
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
