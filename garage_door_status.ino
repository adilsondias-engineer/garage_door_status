
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Arduino_JSON.h>
// Replace these with your WiFi network settings
const char* ssid = "<YOUR_WIFI>";                     //replace this with your WiFi network name
const char* password = "<YOUR_WIFI_PASSWORD";  //replace this with your WiFi network password

#define BUTTON_OPEN_CLOSE 14
#define LED_OPEN_STATUS 13
#define LED_CLOSED_STATUS 15

//Your Domain name with URL path or IP address with path
String serverName = "http://garagedooropener/status";

unsigned long lastTime = 0;
// Timer set to 10 minutes (600000)
//unsigned long timerDelay = 600000;
// Set timer to 5 seconds (5000)
unsigned long timerDelay = 60000;
// variables will change:
int buttonState = 0;  // variable for reading the pushbutton status
int lastButtonState = LOW;

unsigned long lastDebounceTime = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 50;    // the debounce time; increase if the output flickers

String doorStatus = "";

void openCloseDoor() {
  //Check WiFi connection status
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String closePath = "http://garagedooropener/closeDoor";
    String openPath = "http://garagedooropener/openDoor";

    String path = "";
    if (doorStatus != "") {
      if (doorStatus == "OPEN") {
        path = closePath;
      } else if (doorStatus == "CLOSED") {
        path = openPath;
      }
      // Your Domain name with URL path or IP address with path
      http.begin(client, path);

      // If you need Node-RED/server authentication, insert user and password below
      //http.setAuthorization("REPLACE_WITH_SERVER_USERNAME", "REPLACE_WITH_SERVER_PASSWORD");

      // Send HTTP GET request
      int httpResponseCode = http.GET();

      if (httpResponseCode == 200) {
        Serial.print("HTTP Response code: ");
        Serial.println(httpResponseCode);
        String payload = http.getString();
       // JSONVar myObject = JSON.parse(payload);
        Serial.println(payload);
        // JSON.typeof(jsonVar) can be used to get the type of the variable

      } else {
        Serial.print("Error code: ");
        Serial.println(httpResponseCode);
      }
      // Free resources
      http.end();
    } else {
      Serial.println("WiFi Disconnected");
    }
  }
}

void setup() {
   WiFi.mode(WIFI_STA);
   wifi_fpm_set_sleep_type(LIGHT_SLEEP_T); // set sleep type, the above    posters wifi_set_sleep_type() didnt seem to work for me although it did let me compile and upload with no errors 

   start();
}

void start() {
  // initialize digital pin LED_BUILTIN as an output.
  delay(1000);
  
  Serial.println("Started/Woke up!");
    
  pinMode(LED_OPEN_STATUS, OUTPUT);
  pinMode(LED_CLOSED_STATUS, OUTPUT);
  pinMode(BUTTON_OPEN_CLOSE, INPUT);

  Serial.begin(115200);


  WiFi.begin(ssid, password);

  Serial.println();
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("success!");
  Serial.print("IP Address is: ");
  Serial.println(WiFi.localIP());
}

void light_sleep(){
   wifi_station_disconnect();
   wifi_set_opmode_current(NULL_MODE);
   wifi_fpm_open(); // Enables force sleep
   //gpio_pin_wakeup_enable(GPIO_ID_PIN(2), GPIO_PIN_INTR_LOLEVEL); // GPIO_ID_PIN(2) corresponds to GPIO2 on ESP8266-01 , GPIO_PIN_INTR_LOLEVEL for a logic low, can also do other interrupts, see gpio.h above
  // sleep for 120 seconds
  long sleepTimeMilliSeconds = 120e3;
  // light sleep function requires microseconds  
  wifi_fpm_do_sleep(sleepTimeMilliSeconds * 1000);
  delay(sleepTimeMilliSeconds + 1);
}

// the loop function runs over and over again forever
void loop() {

  // read the state of the pushbutton value:
  int reading = digitalRead(BUTTON_OPEN_CLOSE);

  if (reading != lastButtonState) {
    // reset the debouncing timer
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state:

    // if the button state has changed:
    if (reading != buttonState) {
      buttonState = reading;

      // only toggle the LED if the new button state is HIGH
      if (buttonState == HIGH) {
        Serial.println("BUTTON HIGH");
        openCloseDoor();
      }
    }
  }  //turn LED off:
     // Serial.println("BUTTON OFF");
  //}

  //Send an HTTP POST request every few seconds
 // if ((millis() - lastTime) > timerDelay) {
    //Check WiFi connection status
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClient client;
      HTTPClient http;

      String serverPath = serverName;

      // Your Domain name with URL path or IP address with path
      http.begin(client, serverPath);

      // If you need Node-RED/server authentication, insert user and password below
      //http.setAuthorization("REPLACE_WITH_SERVER_USERNAME", "REPLACE_WITH_SERVER_PASSWORD");

      // Send HTTP GET request
      int httpResponseCode = http.GET();

      if (httpResponseCode > 0) {
        Serial.print("HTTP Response code: ");
        Serial.println(httpResponseCode);
        String payload = http.getString();
        JSONVar myObject = JSON.parse(payload);
        Serial.println(payload);
        // JSON.typeof(jsonVar) can be used to get the type of the variable
        if (JSON.typeof(myObject) == "undefined") {
          Serial.println("Parsing input failed!");
          return;
        }

        doorStatus = (String)myObject["DoorStatus"];
        Serial.println(doorStatus);
        if (doorStatus == "OPEN" || doorStatus == "OPENING") {
          digitalWrite(LED_OPEN_STATUS, HIGH);  // turn the LED on (HIGH is the voltage level)
          digitalWrite(LED_CLOSED_STATUS, LOW);
        } else {
          digitalWrite(LED_CLOSED_STATUS, HIGH);  // turn the LED off by making the voltage LOW
          digitalWrite(LED_OPEN_STATUS, LOW);
        }

      } else {
        Serial.print("Error code: ");
        Serial.println(httpResponseCode);
      }
      // Free resources
      http.end();
    } else {
      Serial.println("WiFi Disconnected");
    }
  //  lastTime = millis();
    lastButtonState = reading;
    Serial.println("Going to Sleep!");
    //goes to sleep
    //system_deep_sleep_set_option(RF_DEFAULT);
    //ESP.deepSleep(300e6); 
    light_sleep();
    Serial.println("Waking up!");
    start();
  //}
  // save the reading. Next time through the loop, it'll be the lastButtonState:
 
}
