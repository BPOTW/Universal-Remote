#include <Arduino.h>
#include <WiFi.h>

#include <HTTPClient.h>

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

#include "RTClib.h"

RTC_DS1307 rtc;

#include "declairations.h"

double max_amp = 0;
double min_amp = 0;
int max_volt = 0;
int min_volt = 0;
int max_power = 0;
int min_power = 0;
static int unit = 0;
static  int tempI = 0;
static  int tempO = 0;
static  String wifi = "WIFI";
static  String sd = "Working";
int volt_up_limit = 0;
int volt_down_limit = 0;
static int amp_up_limit = 0;
static int amp_down_limit = 0;
static  double amp = 0;
static int volt = 0;
static double power = 0;
static double energy = 0;
static String tim = "";

const int relay = 17;
const int buzzer = 16;

unsigned long startTime = 0;

static String wifid[2] = {"test", "12341234"}; // store wifi ssid and pass for connection

bool unsend_data = false;

bool sending_data = false;

bool wifi_connected = false;

static int count = 0;


static SemaphoreHandle_t mutex;

void setup() {
  Serial.begin(115200);
  bl.begin(9600, SERIAL_8N1, 16, 17); // Start bluetooth

  tft.init();
  tft.fillScreen(background);
  tft.setRotation(1);
  analogReadResolution(12);

  emon1.current(25, 10);
  voltageSensor.setSensitivity(SENSITIVITY);
  //  Serial.print("1 ok");
  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1) delay(10);
  }
  //  Serial.print("2 ok");

//  if (!SD.begin(5)) {
//    Serial.println("Card Mount Failed");
//    return;
//  }
  //  Serial.print("3 ok");

  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {
    Serial.println("No SD card attached");
    return;
  }
  //  Serial.print("4 ok");

  //    Serial.print("8 ok");

  // January 21, 2014 at 3am you would call:
  // rtc.adjust(DateTime(2014, 1, 21, 3, 0, 0));
  startTime = rtc.now().unixtime();

  pinMode(relay, OUTPUT);
  pinMode(buzzer, OUTPUT);
  //    Serial.print("9 ok");

  mutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(
    connect_to_wifi,
    "conn_wifi",
    5000,
    NULL,
    10,
    NULL,
    0);
//    Serial.print("10 ok");

  
  xTaskCreatePinnedToCore(
    update_database_chart_value, // Function to run
    "myTask", // Task name
    10000, // Stack size
    NULL, // Parameters
    3, // Priority
    NULL, // Task handle
    0);
  //    Serial.print("11 ok");

  delay(500);
}

void loop() {
  double amp = calculateAmp();
  int volt = calculateVolt();
  double power = calculatePower(volt, amp);
  double energy = calculateEnergy(power, startCount() / 3600.0);
  int unit = calculateEnergy(power, startCount() / 3600.0);

  home_refresh(tft);
  home_page(tft, amp, min_amp, max_amp, volt, min_volt, max_volt, 0, min_power, max_power, unit, tempI, tempO, wifi, sd);
  //  save_values_to_sd(volt, amp, power, energy, unit);
//  home_page(tft, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "wifi", "true");

  String Date =  String(rtc.now().year()) + "/" + String(rtc.now().month()) + "/" + String(rtc.now().day());
//  Serial.println(count);
//  updateValues(volt, amp, power, energy, count, wifid[0], wifid[1], true, String(Date), 0.0, 0.0);
//  xSemaphoreTake(mutex, 0);
//  count++;
//  xSemaphoreGive(mutex);
  if (rtc.now().second() % 3 == 0) { // Check if 1 seconds have passed
//    if(xSemaphoreTake(mutex, 0) == pdTRUE){
      xTaskCreatePinnedToCore(
      update_database_live_value, // Function to run
      "myTask", // Task name
      10000, // Stack size
      NULL, // Parameters
      3, // Priority
      NULL, // Task handle
      0);
//      updateValues( volt, amp, power, energy, unit, "Area 51", "Andromeda@69", true, String(Date), 0.0, 0.0);
//      count++;
//      xSemaphoreGive(mutex);
    }
//   }
//   if(xSemaphoreTake(mutex, 0) == pdTRUE){
////      updateValues( volt, amp, power, energy, unit, "Area 51", "Andromeda@69", true, String(Date), 0.0, 0.0);
//      count++;
//      xSemaphoreGive(mutex);
//    }
  delay(900);
}

bool save_unsend_data(String dataString) {
  File file = SD.open("queue_data", FILE_WRITE);

  // Write the data to the file
  file.print(dataString);

  // Close the file
  file.close();
}

double calculateAmp() {
  int n = 50;
  double Irms = emon1.calcIrms(1480);
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += Irms;
    delay(1); // optional delay to allow for stable readings
  }
  return sum / n;
}

double startCount() {
  unsigned long currentTime = rtc.now().unixtime();
  unsigned long time_sec = currentTime - startTime;
  return time_sec;
}

int calculateVolt() {
  int voltage = voltageSensor.getRmsVoltage();
  return voltage;
}

double calculatePower(int volt, double amp) {
  double power = (amp * volt) / 1000; //power in kw
  return power;
}

double calculateEnergy(double power, int time_h) {
  double energy = power * time_h; // energy in kw/h
  return energy;
}

void checkVoltage(int volt) {
  if (volt >= volt_up_limit or volt <= volt_down_limit) {
    power_off();
  } else {
    power_on();
  }
}

void checkAmp(int amp) {
  if (amp >= amp_up_limit or amp <= amp_down_limit) {
    power_off();
  } else {
    power_on();
  }
}

void power_off() {
  digitalWrite(relay, LOW);
}

void power_on() {
  digitalWrite(relay, HIGH);
}

void save_values_to_sd(int volt, double amp, double power, double energy, int unit) {
  DateTime now = rtc.now();

  // Create a string with the timestamp and data readings
  String dataString = String(now.second()) + "," +
                      String(now.unixtime()) + "," +
                      String(volt) + "," +
                      String(amp) + "," +
                      String(power) + "," +
                      String(energy) + "," +
                      unit + "\n";

  // Open the file in append mode
  File file = SD.open(fileName, FILE_WRITE);

  // Write the data to the file
  file.print(dataString);

  // Close the file
  file.close();
}

//this function runs on core 2 and connect to wifi if not connected
void connect_to_wifi(void *pvParameters) {
  for (;;)
  {
    try
    {
      // WiFi check code
      if (WiFi.status() == WL_CONNECTED)
      {
        wifi_connected = true;
        vTaskDelay(1500 / portTICK_PERIOD_MS);
        continue;
      }
      else
      {
        wifi_connected = false;
        WiFi.begin(wifid[0].c_str(), wifid[1].c_str());
        // Serial.println(wifid[0].c_str());
        // Serial.println(wifid[1].c_str());

      }
    }
    catch (const std::exception &e)
    {
      // Log the error
      wifi_connected = false;
      Serial.printf("Error in conn_wifi: %s\n", e.what());
    }
    // Use vTaskDelay instead of yield
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}

// Define the function to run on the other core
void update_database_live_value(void *pvParameters) {
//   if (WiFi.status() == WL_CONNECTED and xSemaphoreTake(mutex, 0) == pdTRUE){
    Serial.println("Count is " + String(unit));
    HTTPClient http;
    http.begin("https://powermonitor-6c1ea-default-rtdb.firebaseio.com/power_meter_data/live_values.json");
    http.addHeader("Content-Type", "application/json");
    int temp_unit = unit;
    int temp_tempI = tempI;
    int temp_tempO = tempO;
    String temp_sd = sd;
    double temp_amp = amp;
    int temp_volt = volt;
    double temp_power = power;
    double temp_energy = energy;
    String temp_tim = tim;
    int temp_count = count;
    String jsonString = "{\"volt\":\"" + String(count) + "\",\"amp\":\"" + String(temp_amp) + "\",\"power\":\"" + String(temp_power) + "\",\"energy\":\"" + String(temp_energy) + "\",\"unit\":\"" + String(temp_count) + "\",\"ssid\":\"" + String(wifid[0]) + "\",\"pass\":\"" + String(wifid[1]) + "\",\"sd\":\"" + String(temp_sd) + "\",\"time\":\"" + String(temp_tim) + "\",\"tempI\":\"" + String(temp_tempI) + "\",\"tempO\":\"" + String(temp_tempO) + "\"}";
    //    String jsonString = "{\"volt\":\"" + temp_volt + "\",\"amp\":\"" + temp_amp + "\",\"power\":\"" + temp_power + "\",\"energy\":\"" + temp_energy + "\",\"unit\":\"" + temp_count + "\",\"ssid\":\"" + wifid[0] + "\",\"pass\":\"" + wifid[1] + "\",\"sd\":\"" + temp_sd + "\",\"time\":\"" + temp_tim + "\",\"tempI\":\"" + temp_tempI + "\",\"tempO\":\"" + temp_tempO + "\"}";

    int httpResponseCode = http.PATCH(jsonString);

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }

    http.end();
//    xSemaphoreGive(mutex);
//    vTaskDelay(2000 / portTICK_PERIOD_MS);
    vTaskDelete(NULL);
   
//  }
}

void update_database_chart_value(void *pvParameters) {
  for (;;) {
//    if (WiFi.status() == WL_CONNECTED and xSemaphoreTake(mutex, 0) == pdTRUE){
    HTTPClient http;
    http.begin("https://powermonitor-6c1ea-default-rtdb.firebaseio.com/power_meter_data/data/" + tim + ".json");
    http.addHeader("Content-Type", "application/json");

    String jsonString = "{\"volt\":\"" + String(volt) + "\",\"amp\":\"" + String(amp) + "\",\"power\":\"" + String(power) + "\",\"energy\":\"" + String(energy) + "\",\"unit\":\"" + String(unit) + "\"}";

    int httpResponseCode = http.PATCH(jsonString);

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code for chart: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error code for chart: ");
      Serial.println(httpResponseCode);
    }

    http.end();
//          xSemaphoreGive(mutex);

    vTaskDelay(5000 / portTICK_PERIOD_MS);
//    }
  }
}

void updateValues(int volt, double amp, double power, double energy, int unit, String ssid, String pass, bool sd, String tim, double tempI, double tempO) {
  // Update the values
  
  volt = volt;
  amp = amp;
  power = power;
  energy = energy;
  unit = unit;
  ssid = ssid;
  pass = pass;
  sd = sd;
  tim = tim;
  tempI = tempI;
  tempO = tempO;
  // Release the mutex
  
}
