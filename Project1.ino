#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//USER SETTINGS
const char* ssid = "Chloe";
const char* password = "chloebeirne";

#define DHTPIN 4          // Grove Temp & Humidity sensor signal pin
#define DHTTYPE DHT11     // Tells the compiler to replace the occurence of DHTTYPE
#define TRIGPIN 5         //Every time you see TRIGPIN, replace with 5
#define ECHOPIN 18        //Every time you see EXHOPIN, replace with 18
#define LEDPIN 2          // Onboard LED (GPIO 2)

//OBJECTS
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C LCD 16 x 2
WebServer server(80);     //setup wed server

//Variables
float temperature = 0;
float humidity = 0;
float distance = 0;
float cms, inches;
long duration;

//HTML webpage
String htmlPage(){
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  String html = "<!DOCTYPE html><html>";
  html += "<head><meta http-equiv='refresh' content='5'/>";
  html += "<title>Smart Environment Monitor</title></head>";
  html += "<body><h1>Environment Monitor</h1>";
  html += "<p>Temperature: " + String(temperature) + " &#8451;</p>";
  html += "<p>Humidity: " + String(humidity) + " %</p>";
  html += "</body></html>";
  return html;
}

void setup(){
  Serial.begin(115200);

  //Setup LCD
  lcd.init();
  lcd.Backlight();
  lcd.setCursor(0,0);
  lcd.prirnt("ESP set up");

  //Sensors
  dht.begin();        //Sets the sensor up and gets it ready for reading
  pinMode(TRIGPIN, OUTPUT);
  pinMode(ECHOPIN, INPUT);
  pinMode(LEDPIN, OUTPUT);

  //WiFi
  WiFi.begin(Chloe, chloebeirne);
  Serial.println("Finding WiFi\n");
  while (WiFi.status() != WL_CONNECTED){    //Checks current status of wifi connection, true so long as device is not connected
    delay(1000);
    Serial.println("!");
  }

  Serial.println("WiFi Connected\n");
  Serial.println("IP Address: %d\n");
  Serial.println(WiFi.localIP());     //Returns the IP AAddress

  lcd.clear();      //Clear LECD screen
  lcd.setCursor(0,0);
  lcd.println("WiFi set up\n");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());      //Will display IP Address on lcd

  //Server
  server.on("/", handleRoot);     //Defines a route for HTTP requests
  server.begin();
}

void loop() {
  readSensors();
  updateLCD();
  checkAlerts();
  server.handleClient();      //Processes incoming client requests
  delay(1000);      //Update every second
}

void readSensors(){
  //Humidity and Trmp Readings
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();

  //Ultrasonic Readings
  digitalWrite(TRIGPIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIGPIN, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIGPIN, LOW);

  duration = pulseIN(ECHOPIN, HIGH);    //Measures the duration of a pulse on a pin
  distance = duration * 0.0343 / 2;     //cm

  Serial.println("Temp: %.1f C  Humidity: %.1f %%  Distance: %.1f cm\n", temperature, humidity, distance);
}

void updateLCD(){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.println("T: \n");
  lcd.print(temperature);
  lcd.println("H: \n");
  lcd.print(humidity);
  lcd.println("%\n");

  lcd.setCursor(0, 1);
  lcd.println("D: \n");
  lcd.print(distance);
  lcd.println("  cm\n");
}

void checkAlerts(){
  if (temperature > 30 || distance < 20) {
    digitalWrite(LEDPIN, HIGH);
  } else {
    digitalWrite(LEDPIN, LOW);
  }
}
