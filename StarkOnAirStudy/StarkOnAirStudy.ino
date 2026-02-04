// Stark's TinyPico OnAir Light Study V0.3 
// goal is to turn on and off the light reliably from a webhook (and maybe from stream deck)

#include <WiFi.h>
#include <TinyPICO.h>

// Init the Wifi and web server
const char* WIFI_NAME= "starkhome";  
const char* WIFI_PASSWORD = "REDACTED";  
WiFiServer server(80);
String header;

// Initialise the TinyPICO library
TinyPICO tp = TinyPICO();

// Tinypico Dotstor APA102 Onboard LED
#define DOTSTAR_PWR 13
#define DOTSTAR_DATA 2
#define DOTSTAR_CLK 12
String LED_STATE = "Off";

// Tinypico Battery -- not used yet but for future ref
#define BAT_CHARGE 34
#define BAT_VOLTAGE 35

void setup() {
  tp.DotStar_Clear();
  Serial.begin(115200);
  Serial.print("Connecting to ");
  Serial.println(WIFI_NAME);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print("Trying to connect to Wifi Network");
  }
  Serial.println("");
  Serial.println("Successfully connected to WiFi network");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop(){

  WiFiClient client = server.available();   
  if (client) {
    String current_data_line = "";               
    while (client.connected()) {
      if (client.available()) {   
        char new_byte = client.read();             
        Serial.write(new_byte);                    
        header += new_byte;
        if (new_byte == '\n') {       
          if (current_data_line.length() == 0) 
            {
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            Serial.println("New Connection");

            if (header.indexOf("LED=ON") != -1) {
              Serial.println("Call for LED ON");
              LED_STATE = "on";              
              tp.DotStar_SetPixelColor(128, 128, 0 );
              Serial.println("dotstar 128 128 0");
            }
            
            if (header.indexOf("LED=OFF") != -1) {
              Serial.println("Call for LED OFF");
              LED_STATE = "off";
              tp.DotStar_Clear();
              Serial.println("dotstar cleared");
            }

// Setup HTML Page
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: #4CAF50; border: 2px solid #4CAF50;; color: white; padding: 15px 32px; text-align: center; text-decoration: none; display: inline-block; font-size: 16px; margin: 4px 2px; cursor: pointer; }");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");            
            // Web Page Heading
            client.println("</style></head>");
            client.println("<body><center><h1>Stark LED Hack</h1></center>");
            client.println("<center><h2>Let's see what happens here</h2></center>" );
            client.println("<center><h2>Press on button to turn on led and off button to turn off LED</h3></center>");
            client.println("<form><center>");
            client.println("<p> LED is " + LED_STATE + "</p>");
            client.println("<center> <button class=\"button\" name=\"LED\" value=\"ON\" type=\"submit\">LED ON</button>");
            client.println("<button class=\"button\" name=\"LED\" value=\"OFF\" type=\"submit\">LED OFF</button><br><br>");
            client.println("</center></form></body></html>");
            client.println();
            Serial.println("Base Page Delivered");    
            break;
          } 
          else 
          { 
            current_data_line = "";
          }
        } 
        else if (new_byte != '\r') 
        {  
          current_data_line += new_byte;     
        }
      }
    }
    // Clear the header variable
    header = "";
    // Close the connection
    client.stop();
    Serial.println("Client disconnected.");
    Serial.println("");
  }

    // DotStar Commands
    // Cycle the DotStar LED colour every 25 milliseconds
    // tp.DotStar_CycleColor(25);

    // You can set the DotStar LED colour directly using r,g,b values
    // tp.DotStar_SetPixelColor( 255, 128, 0 );

    // You can set the DotStar LED colour directly using a uint32_t value
    // tp.DotStar_SetPixelColor( 0xFFC900 );

    // You can clear the DotStar LED too
    // tp.DotStar_Clear();

    // To power down the DotStar LED for deep sleep you call this
    // tp.DotStar_SetPower( false );

}
