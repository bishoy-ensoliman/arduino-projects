#include <SoftwareSerial.h>
     
    #define DEBUG true
     
    SoftwareSerial esp8266(6,7); // make RX Arduino line is pin 2, make TX Arduino line is pin 3.
                                 // This means that you need to connect the TX line from the esp to the Arduino's pin 2
                                 // and the RX line fr
void setup() {
  // put your setup code here, to run once:
      Serial.begin(115200);
      esp8266.begin(115200);
      delay(2000);
      esp8266.print("AT+RST\r\n");
      delay(2000);
      esp8266.print("AT+CWMODE=2\r\n");
      delay(2000);
      esp8266.print("AT+CIFSR\r\n");
      delay(2000);
      esp8266.print("AT+CIPMUX=1\r\n");
      delay(2000);
      esp8266.print("AT+CIPSERVER\r\n");
      delay(2000);
      
}

void loop() {
  // put your main code here, to run repeatedly:

}
