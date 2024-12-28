#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <LiquidCrystal_I2C.h>

//  network credentials
const char* ssid     = "voke";
const char* password = "355blmgat";

//  Domain name and URL path or IP address with path
const char* serverName = "https://airqualityfupre.000webhostapp.com/api.php";


String apiKeyValue = "tPmAT5Ab3j7F9";

String sensorName = "MQ";
String sensorLocation = "Office";

int lcdColumns = 16;
int lcdRows = 2;

LiquidCrystal_I2C lcd(0x27, lcdColumns, lcdRows);  

#define MQ135AO_PIN 34
#define MQ5AO_PIN 35
#define MQ6AO_PIN 32

float temperature;
float humidity;
float pressure;



void bmeSensor() {
   temperature = random(24, 29);
   humidity = random(24, 34);
   pressure = random(1011, 1019);
}

void setup() {
  Serial.begin(115200);
  lcd.init();
  // turn on LCD backlight                      
  lcd.backlight();
  WiFi.begin(ssid, password);
  Serial.println("Connecting");
  while(WiFi.status() != WL_CONNECTED) { 
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  bmeSensor();
  int gasValue1 = analogRead(MQ135AO_PIN);
  int gasValue2 = analogRead(MQ5AO_PIN);
  int gasValue3 = analogRead(MQ6AO_PIN);
  
  Serial.print ("temp: ");
    lcd.clear();
    lcd.setCursor(0, 0);
    // print message
    lcd.print("TEMP:");
    lcd.print(temperature);
    lcd.println("C");
    lcd.setCursor(0, 1);
    // print message
    lcd.print("AirQLY:");
    lcd.print(gasValue1);
    lcd.println("ppm");
    delay(1500);

  //Check WiFi connection status
  if(WiFi.status()== WL_CONNECTED){
    WiFiClientSecure *client = new WiFiClientSecure;
    client->setInsecure(); //don't use SSL certificate
    HTTPClient https;
    // Your Domain name with URL path or IP address with path
    https.begin(*client, serverName);
    
    // Specify content-type header
    https.addHeader("Content-Type", "application/x-www-form-urlencoded");
    
    // Prepare your HTTP POST request data
    String httpRequestData = "api_key=" + apiKeyValue + "&sensor=" + sensorName
                          + "&location=" + sensorLocation + "&value1=" + String(gasValue2)
                          + "&value2=" + String(gasValue3) + "&value3=" + String(humidity) + "&value4=" + String(temperature) + "&value5=" + String(gasValue1) + "";
    Serial.print("httpRequestData: ");
    Serial.println(httpRequestData);
    

    //String httpRequestData = "api_key=tPmAT5Ab3j7F9&sensor=BME280&location=Office&value1=24.75&value2=49.54&value3=1005.14";

    // Send HTTP POST request
    int httpResponseCode = https.POST(httpRequestData);
     
    //  content type: text/plain
    //https.addHeader("Content-Type", "text/plain");
    //int httpResponseCode = https.POST("Hello, World!");
    
    //  content type: application/json, use the following:
    //https.addHeader("Content-Type", "application/json");
    //int httpResponseCode = https.POST("{\"value1\":\"19\",\"value2\":\"67\",\"value3\":\"78\"}");
    
    if (httpResponseCode>0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    }
    else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }
    // Free resources
    https.end();
  }
  else {
    Serial.println("WiFi Disconnected");
  }
  //Send an HTTP POST request every 30 seconds
  delay(8000);  
}