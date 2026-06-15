#include <WiFi.h>             //Improt wifi library to connect the ESP32 to network
#include <HTTPClient.h>       // Enables making HTTP requests to web server
#include <WiFiClientSecure.h> // Provides the secure connection required for Telegram 

//1.Telegram bot and wifi setting
const char* wifiname=" ";     
const char* wifipassword=" "; 
String botToken=" "; 
String chatId=" ";              
//2.ESP32 pins setting
const int SENSOR_PIN=34; // Breadboard input pin for the moisture sensor
const int RED_LED=12;    // Red pin (indicates dry soil)
const int GREEN_LED=14;  // Green pin (indicates adequate moisture)
const int BUZZER=27;     // Buzzer pin for audio alert
const int DRY_THRESHOLD = 1800; // Threshold moist value to trigger dry alert
//3.Message timer
unsigned long lastmessage=0;
const unsigned long MESSAGE_INTERVAL=360000; // 1 hour Interval between Telegram messages  [in milliseconds] 
void setup() {
// Initialize communication for debugging
  Serial.begin(115200);
  
 // sets the hardware pins as outputs
  pinMode(RED_LED,OUTPUT);
  pinMode(GREEN_LED,OUTPUT);
  pinMode(BUZZER,OUTPUT);

// Connect to the local wifi
  WiFi.begin(wifiname,wifipassword);
  while (WiFi.status()!=WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to wifi");
}

void loop() {
  // Read moisture level from the sensor
  int moistureValue=analogRead(SENSOR_PIN);
  Serial.print("The moisture level is: ");
  Serial.println(moistureValue);
// Checking if moisture level is below the threshold
  if (moistureValue>DRY_THRESHOLD) {
// Dry State-Turn on Red LED,turn off Green LED,activate buzzer
    digitalWrite(RED_PIN,HIGH);
    digitalWrite(GREEN_PIN,LOW);
    tone(BUZZER,1000,200); 
    //Check if the 1 hour has passed since the last message
    if (millis()-lastmessage>MESSAGE_INTERVAL||lastmessage== 0) {
      sendTelegramMessage("Soil moisture is too low! your plant need water");
      lastMessageTime = millis(); // Reset timer
    }
  } 
  else {
   // Wet State-Turn on Green LED,turn off Red LED,mute buzzer
    digitalWrite(RED_PIN,LOW);
    digitalWrite(GREEN_PIN,HIGH);
    noTone(BUZZER);
  }
  delay(2000); // Wait 2 seconds before the next reading
}
//Function to send secure HTTP requests to the Telegram API 
void sendTelegramMessage(String message) {
  if (WiFi.status()==WL_CONNECTED) {
    WiFiClientSecure client; // Create a secure wifi client
    client.setInsecure();    // Bypass strict SSL certificate validation for simplicity
    HTTPClient http;
    // Construct the API URL with the bot token,chat ID,and message text
    String url = "https://api.telegram.org/bot" + botToken + "/sendMessage?chat_id=" + chatId + "&text=" + message;
    url.replace(" ", "%20"); 
    http.begin(client, url); // Establish secure connection with the target URL
    int httpResponseCode = http.GET(); 
    Serial.print("Telegram HTTP Response: ");
    Serial.println(httpResponseCode);
    if (httpResponseCode==200) {
      Serial.println("Notification sent to Telegram");
    } else {
      Serial.println("Error sending message to Telegram.");
    }
    http.end(); 
  }
}