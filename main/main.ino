
#include <WiFi.h>
#include <HTTPClient.h>

#include "RTClib.h"
RTC_DS1307 rtc;

#include <HardwareSerial.h>
HardwareSerial bl(1);

#include "colors.h"
#include "SPI.h"

#include "EmonLib.h"                   // Include Emon Library
EnergyMonitor emon1;                   // Create an instance

#include <ZMPT101B.h>
#define SENSITIVITY 668.3f
ZMPT101B voltageSensor(26, 50.0);

#include <SD.h>
const char* fileName = "/energy_data.csv";

#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();

#include "declairations.h"

static SemaphoreHandle_t mutex;

static String wifid[2] = {"Area 51", "Andromeda@69"}; // store wifi ssid and pass for connection
static int count = 0;

double max_amp = 0;
double min_amp = 0;
int max_volt = 0;
int min_volt = 0;
int max_power = 0;
int min_power = 0;
int volt_up_limit = 0;
int volt_down_limit = 0;
int amp_up_limit = 0;
int amp_down_limit = 0;
unsigned long startTime = 0;


static  double amp = 0;
static int volt = 0;
static double power = 0;
static double energy = 0;
static String tim = "";
static int unit = 0;
static int tempI = 0;
static int tempO = 0;
static String wifi = "WIFI";
static String sd = "Working";
static String ssid = "";
static String pass = "";


void setup() {
  Serial.begin(115200);

  tft.init();
  tft.fillScreen(background);
  tft.setRotation(1);

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1) delay(10);
  }
  ssid = wifid[0];
  pass = wifid[1];
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  mutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(
    connect_to_wifi,
    "conn_wifi",
    5000,
    NULL,
    4,
    NULL,
    0);

//  xTaskCreatePinnedToCore(
//      update_database_values, // Function to run
//      "myTask", // Task name
//      10000, // Stack size
//      NULL, // Parameters
//      3, // Priority
//      NULL, // Task handle
//      0);

  delay(500);
}

void loop() {

HTTPClient http;

    http.begin("https://cloud.appwrite.io/v1/databases/smart_power_meter/collections/66e317e10021fd1e7a2c/documents/66e31da30027ccd25e26");
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Appwrite-Key", "66e3176a003543f0bce4");
    http.addHeader("X-Appwrite-Project", "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232");
    
//    String jsonStringLive = "{\"live_values\":{\"volt\":\"" + String(count) + "\",\"amp\":\"" + String(amp) + "\",\"power\":\"" + String(power) + "\",\"energy\":\"" + String(energy) + "\",\"unit\":\"" + String(unit) + "\",\"ssid\":\"" + String(wifid[0]) + "\",\"pass\":\"" + String(wifid[1]) + "\",\"sd\":\"" + String(sd) + "\",\"time\":\"" + String(tim) + "\",\"tempI\":\"" + String(tempI) + "\",\"tempO\":\"" + String(tempO) + "\"}}";
        String jsonStringLive = "{'data':{'count':" + String(random(1, 100)) + "}}";

    int httpResponseCodeLive = http.PATCH(jsonStringLive);
    
    if (httpResponseCodeLive > 0) {
      Serial.print("HTTP PATCH Response code: ");
      Serial.println(httpResponseCodeLive);
      String payload = http.getString();
          Serial.println(payload);
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCodeLive);
    }
    
    http.end();

  
//  double T_amp = calculateAmp();
//  int T_volt = calculateVolt();
//  double T_power = calculatePower(T_volt, T_amp);
//  double T_energy = calculateEnergy(T_power, startCount() / 3600.0);
//  int T_unit = calculateEnergy(T_power, startCount() / 3600.0);
//  String T_time = String(rtc.now().year()) + "/" + String(rtc.now().month()) + "/" + String(rtc.now().day());
//  
////if(xSemaphoreTake(mutex, 0) == pdTRUE){
//  home_refresh(tft);
//  home_page(tft, amp, min_amp, max_amp, volt, min_volt, max_volt, 0, min_power, max_power, unit, tempI, tempO, wifi, sd);
////  xSemaphoreGive(mutex);
////}
//  
//  if(xSemaphoreTake(mutex, 0) == pdTRUE){
//    count++;
//    updateValues(T_volt, T_amp, T_power, T_energy, T_unit, ssid, pass, sd, T_time, tempI, tempO);
//    xSemaphoreGive(mutex);
//  }
  delay(900);
}

void connect_to_wifi(void *pvParameters) {
  const int maxAttempts = 5;
  int attempts = 0;

  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("WiFi is connected");
      vTaskDelay(1500 / portTICK_PERIOD_MS);
      continue;
    }

    if (attempts < maxAttempts) {
      Serial.println("WiFi is connecting");
      WiFi.begin(ssid, pass);
      vTaskDelay(1000 / portTICK_PERIOD_MS);
      attempts++;
    } else {
      attempts = 0;
      vTaskDelay(2000 / portTICK_PERIOD_MS); // Wait 5 seconds before retrying
    }
  }
}

//void update_database_values(void *pvParameters) {
//  for(;;){
//   if (WiFi.status() == WL_CONNECTED and xSemaphoreTake(mutex, 0) == pdTRUE){
//    Serial.println("Count is " + String(count));
//    HTTPClient http;
//
//    http.begin("https://cloud.appwrite.io/v1/databases/smart_power_meter/collections/66e317e10021fd1e7a2c/documents/66e31da30027ccd25e26");
//    http.addHeader("Content-Type", "application/json");
//    http.addHeader("X-Appwrite-Key", "66e3176a003543f0bce4");
//    http.addHeader("X-Appwrite-Project", "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232");
//    
////    String jsonStringLive = "{\"live_values\":{\"volt\":\"" + String(count) + "\",\"amp\":\"" + String(amp) + "\",\"power\":\"" + String(power) + "\",\"energy\":\"" + String(energy) + "\",\"unit\":\"" + String(unit) + "\",\"ssid\":\"" + String(wifid[0]) + "\",\"pass\":\"" + String(wifid[1]) + "\",\"sd\":\"" + String(sd) + "\",\"time\":\"" + String(tim) + "\",\"tempI\":\"" + String(tempI) + "\",\"tempO\":\"" + String(tempO) + "\"}}";
//        String jsonStringLive = "{'data':{'count':812344240.5}}";
//
//    int httpResponseCodeLive = http.PATCH(jsonStringLive);
//    
//    if (httpResponseCodeLive > 0) {
//      Serial.print("HTTP PATCH Response code: ");
//      Serial.println(httpResponseCodeLive);
//      for (int i = 0; i < http.headerCount(); i++) {
//      String headerName = http.headerName(i);
//      String headerValue = http.header(i);
//      Serial.print(headerName);
//      Serial.print(": ");
//      Serial.println(headerValue);
//    }
//    } else {
//      Serial.print("Error code: ");
//      Serial.println(httpResponseCodeLive);
//    }
//    
//    http.end();
//    // 2. Add new "data" entry with POST (to add a new field with timestamp)
////    http.begin("https://powermonitor-6c1ea-default-rtdb.firebaseio.com/power_meter_data/data/"+String(rtc.now().unixtime())+".json");  // Note the "data" child in the URL
////    http.addHeader("Content-Type", "application/json");
////    
////    String jsonStringData = "{\"volt\":\"" + String(volt) + "\",\"amp\":\"" + String(amp) + "\",\"power\":\"" + String(power) + "\",\"energy\":\"" + String(energy) + "\",\"unit\":\"" + String(unit) + "\",\"timestamp\":\"" + String(rtc.now().unixtime()) + "\"}";
////    
////    // POST request to add a new entry in the "data" section
////    int httpResponseCodeData = http.PATCH(jsonStringData);
////    
////    if (httpResponseCodeData > 0) {
////      Serial.print("HTTP POST Response code: ");
////      Serial.println(httpResponseCodeData);
////    } else {
////      Serial.print("Error code: ");
////      Serial.println(httpResponseCodeData);
////    }
////    
////    http.end();
//    
//    xSemaphoreGive(mutex);
//    vTaskDelay(1000 / portTICK_PERIOD_MS);
//   
//    }
//  }
//}
//
//void updateValues(int T_volt, double T_amp, double T_power, double T_energy, int T_unit, String T_ssid, String T_pass, bool T_sd, String T_tim, double T_tempI, double T_tempO) {
//  volt = T_volt;
//  amp = T_amp;
//  power = T_power;
//  energy = T_energy;
//  unit = T_unit;
//  ssid = T_ssid;
//  pass = T_pass;
//  sd = T_sd;
//  tim = T_tim;
//  tempI = T_tempI;
//  tempO = T_tempO;
//}
//
//double calculateAmp() {
//  int n = 50;
//  double Irms = emon1.calcIrms(1480);
//  double sum = 0;
//  for (int i = 0; i < n; i++) {
//    sum += Irms;
//    delay(1); // optional delay to allow for stable readings
//  }
//  return sum / n;
////  return random(1, 10);
//}
//
//double startCount() {
//  unsigned long currentTime = rtc.now().unixtime();
//  unsigned long time_sec = currentTime - startTime;
//  return time_sec;
//}
//
//int calculateVolt() {
//  int voltage = voltageSensor.getRmsVoltage();
////  int voltage = random(215, 225);
//  return voltage;
//}
//
//double calculatePower(int volt, double amp) {
//  double power = (amp * volt) / 1000; //power in kw
//  return power;
//}
//
//double calculateEnergy(double power, int time_h) {
//  double energy = power * time_h; // energy in kw/h
//  return energy;
//}
//

//
