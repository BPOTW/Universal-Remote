
const char* ssid = "Area 51";
const char* password = "Andromeda@69";

const char* host = "cloud.appwrite.io";
const int httpsPort = 443;
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* rootCACertificate = \
"-----BEGIN CERTIFICATE-----\n" \
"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\n" \
"-----END CERTIFICATE-----\n";

void appwriteLiveTask(void * parameter) {
//  for(;;) {
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClientSecure *client = new WiFiClientSecure;
      if(client) {
        client->setCACert(rootCACertificate);
        HTTPClient https;
        if (https.begin(*client, "https://cloud.appwrite.io/v1/databases/smart_power_meter/collections/66e469960010b49e206f/documents/66e46dbc00224fddfdfc")) {
          https.addHeader("X-Appwrite-Project", "66e3176a003543f0bce4");
          https.addHeader("Content-Type", "application/json");
          https.addHeader("X-Appwrite-Key", "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232");
          https.addHeader("X-Appwrite-Response-Format", "1.6.0");

          DynamicJsonDocument doc(1024);
          JsonObject data = doc["data"].to<JsonObject>();
          
          data["int"] = String(random(1, 1000));
          data["flo"] = String(random(1.00, 1000.00));
          
          String requestBody;
          serializeJson(doc, requestBody);

          int httpCode = https.PATCH(requestBody);
          if (httpCode > 0) {
            if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) {
              String payload = https.getString();
              // Process the payload if needed
            }
          }
          https.end();
        }
        delete client;
      }
    }
    vTaskDelete(NULL);
//    vTaskDelay(2000 / portTICK_PERIOD_MS);  // 10 seconds delay
//  }
}

void appwriteDataTask(void * parameter) {
//  for(;;) {
    if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure *client = new WiFiClientSecure;
    if(client) {
      client->setCACert(rootCACertificate);
      HTTPClient https;
      
      if (https.begin(*client, "https://cloud.appwrite.io/v1/databases/smart_power_meter/collections/66e317bf002d58b180ff/documents")) {
        https.addHeader("X-Appwrite-Project", "66e3176a003543f0bce4");
        https.addHeader("Content-Type", "application/json");
        https.addHeader("X-Appwrite-Key", "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232");
        https.addHeader("X-Appwrite-Response-Format", "1.6.0");

        DynamicJsonDocument doc(1024);
        doc["documentId"] = "ID.unique()";  // Appwrite will generate a unique ID
        JsonObject data = doc["data"].to<JsonObject>();
        data["test1"] = String(random(1, 1000));
        data["test2"] = String(random(1, 1000));
        data["test3"] = String(random(1, 1000));

        String requestBody;
        serializeJson(doc, requestBody);

        int httpResponseCode = https.POST(requestBody);

        if (httpResponseCode > 0) {
          String response = https.getString();
          Serial.println(httpResponseCode);
          Serial.println(response);
        } else {
          Serial.print("Error on sending POST: ");
          Serial.println(httpResponseCode);
        }

        https.end();
      } else {
        Serial.println("Unable to connect");
      }
      
      delete client;
    } else {
      Serial.println("Unable to create client");
    }
  }
  vTaskDelete(NULL);
//    vTaskDelay(10000 / portTICK_PERIOD_MS);  // 10 seconds delay
//  }
}

unsigned long start_1 = 0;
unsigned long start_2 = 0;

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

//  xTaskCreatePinnedToCore(
//   appwriteLiveTask,    // Function to implement the task
//   "live_value_function",  // Name of the task
//   10000,                // Stack size in words
//   NULL,                 // Task input parameter
//   1,                    // Priority of the task
//   NULL,                 // Task handle
//   1);
//
//  xTaskCreatePinnedToCore(
//   appwriteDataTask,    // Function to implement the task
//   "data_function",  // Name of the task
//   10000,                // Stack size in words
//   NULL,                 // Task input parameter
//   1,                    // Priority of the task
//   NULL,                 // Task handle
//   1);
  start_1 = millis();
  start_2 = millis();
}

int count = 0;


void loop() {
  
  Serial.println("Counting " + count);
  count++;
//  if((start_1 - millis()) >= 2){
//    start_1 = millis();
//    xTaskCreatePinnedToCore(
//     appwriteLiveTask,    // Function to implement the task
//     "live_value_function",  // Name of the task
//     10000,                // Stack size in words
//     NULL,                 // Task input parameter
//     1,                    // Priority of the task
//     NULL,                 // Task handle
//     1);
//  }
//  
//  if((start_2 - millis()) >= 10){
//    start_2 = millis();
//    xTaskCreatePinnedToCore(
//     appwriteDataTask,    // Function to implement the task
//     "data_function",  // Name of the task
//     10000,                // Stack size in words
//     NULL,                 // Task input parameter
//     1,                    // Priority of the task
//     NULL,                 // Task handle
//     1);
//  }
  delay(1000);
}

//if (WiFi.status() == WL_CONNECTED) {
//    WiFiClientSecure *client = new WiFiClientSecure;
//    if(client) {
//      client->setCACert(rootCACertificate);
//
//      {
//        HTTPClient https;
//
//        Serial.print("[HTTPS] begin...\n");
//        if (https.begin(*client, "https://cloud.appwrite.io/v1/databases/smart_power_meter/collections/66e317e10021fd1e7a2c/documents/66e31da30027ccd25e26")) {
//          https.addHeader("X-Appwrite-Project", "66e3176a003543f0bce4");
//          https.addHeader("Content-Type", "application/json");
//          https.addHeader("X-Appwrite-Key", "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232");
//          https.addHeader("X-Appwrite-Response-Format", "1.6.0");
//
//          StaticJsonDocument<200> doc;
//          doc["data"]["test"] = "84cfg5";
//          String requestBody;
//          serializeJson(doc, requestBody);
//
//          Serial.print("[HTTPS] PATCH...\n");
//          int httpCode = https.PATCH(requestBody);
//
//          if (httpCode > 0) {
//            Serial.printf("[HTTPS] PATCH... code: %d\n", httpCode);
//
//            if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) {
//              String payload = https.getString();
//              Serial.println(payload);
//            }
//          } else {
//            Serial.printf("[HTTPS] PATCH... failed, error: %s\n", https.errorToString(httpCode).c_str());
//          }
//
//          https.end();
//        } else {
//          Serial.printf("[HTTPS] Unable to connect\n");
//        }
//      }
//
//      delete client;
//    } else {
//      Serial.println("Unable to create client");
//    }
//  }


//#include <HTTPClient.h>
//#include <WiFi.h>
//
//const char* host = "cloud.appwrite.io";
//const char* databaseId = "smart_power_meter";
//const char* collectionId = "66e317e10021fd1e7a2c";
//const char* documentId = "66e31da30027ccd25e26";
//const char* apiKey = "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232";
//const char* projectName = "66e3176a003543f0bce4";
//
//HTTPClient http;
//
//void setup() {
//  Serial.begin(115200);
//  WiFi.begin("Area 51", "Andromeda@69");
//  while (WiFi.status() != WL_CONNECTED) {
//    delay(1000);
//    Serial.println("Connecting to WiFi...");
//  }
//  Serial.println("Connected to WiFi");
//}
//
//void loop() {
//  if (WiFi.status() == WL_CONNECTED) {
//    http.begin("https://cloud.appwrite.io/v1/databases/" + String(databaseId) + "/collections/" + String(collectionId) + "/documents/" + String(documentId));
//    String jsonData = "{\"data\":{\"test\":\"84cfg5\"}}";
//    http.addHeader("Content-Type", "application/json");
//    http.addHeader("X-Appwrite-Project", projectName);
//    http.addHeader("X-Appwrite-Key", apiKey);
//    http.addHeader("X-Appwrite-Response-Format", "1.6.0");
//    http.addHeader("Content-Length:",String(jsonData.length()));
//
//    
//    int httpCode = http.PATCH(jsonData);
//
//    if (httpCode > 0) {
//      Serial.println("Response Code: " + String(httpCode));
//      String response = http.getString();
//      Serial.println(response);
//    } else {
//      Serial.println("Error in HTTP request");
//    }
//    http.end();
//  }
//  delay(3000);
//}

//
//#include <WiFi.h>
//#include <WiFiClient.h>
//
//const char* ssid = "Area 51";
//const char* password = "Andromeda@69";
//const char* host = "cloud.appwrite.io";
//const char* databaseId = "66e3176a003543f0bce4";
//const char* collectionId = "66e317e10021fd1e7a2c";
//const char* documentId = "66e31da30027ccd25e26";
//const char* apiKey = "standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232";
//
//WiFiClient client;
//
//void setup() {
//  Serial.begin(115200);
//  WiFi.begin(ssid, password);
//  while (WiFi.status() != WL_CONNECTED) {
//    delay(1000);
//    Serial.println("Connecting to WiFi...");
//  }
//  Serial.println("Connected to WiFi");
//}
//
//void loop() {
//  if (client.connect(host)) {
//    String updateUrl = "/v1/database/smart_power_meter/collections/" + String(collectionId) + "/documents/" + String(documentId);
//    String jsonData = "{\"data\":{\"test\":\"asdfg\"}}";
//    client.println("PATCH " + updateUrl + " HTTP/1.1");
//    client.println("Host: " + String(host));
//    client.println("Content-Type: application/json");
//    client.println("X-Appwrite-Project:" + String(databaseId));
//    client.println("X-Appwrite-Key:" + String(apiKey));
//    client.println("X-Appwrite-Session:");
//    client.println("Content-Length:" + String(jsonData.length()));
//    client.println();
//    client.println(jsonData);
//    while (client.available()) {
//      String line = client.readStringUntil('\n');
//      Serial.println(line);
//    }
//    client.stop();
//  } else {
//    Serial.println("Connection failed");
//  }
//  delay(2000);
//}





//#include <HTTPClient.h>
//
//const char* ssid = "Area 51";
//const char* password = "Andromeda@69";
//const char* host = "cloud.appwrite.io";
//const char* databaseId = "66e3176a003543f0bce4";
//const char* collectionId = "66e317e10021fd1e7a2c";
//const char* documentId = "66e31da30027ccd25e26";
//
//
//HTTPClient http;
//
//void setup() {
//  Serial.begin(115200);
//  WiFi.begin(ssid, password);
//  while (WiFi.status() != WL_CONNECTED) {
//    delay(1000);
//    Serial.println("Connecting to WiFi...");
//  }
//  Serial.println("Connected to WiFi");
//}
//
//void loop() {
//  if (WiFi.status() == WL_CONNECTED) {
//    http.begin("https://cloud.appwrite.io/v1/database/smart_power_meter/collections/" + String(collectionId) + "/documents/" + String(documentId));
//    String jsonData = "{'data':{'test':102}}";
//    http.addHeader("Content-Type", "application/json");
//    http.addHeader("X-Appwrite-Project", "66e3176a003543f0bce4");
//    http.addHeader("X-Appwrite-Response-Format", "1.6.0");
////    http.addHeader("X-Appwrite-Session:","");
//    http.addHeader("X-Appwrite-Key:","standard_65635086ee45b099f3a8b160c56fcdc79ec204be779fe2c1485f19fd69c884db222f0d332abb75771ac772758f102f0ce54d04dab277a234b50a4a90fe84072e12efb1b693826b08de4f57b0bb1345c70cb253df5cde6c3af80656dcb9c2717ad06ceeab85762fc361952d7557a8ebd07850985de61376a3a9863049af28d232");
//    http.addHeader("Content-Length:" , String(jsonData.length()));
//
//    int httpCode = http.PATCH(jsonData);
//
//    if (httpCode > 0) {
//      Serial.println("Response Code: " + String(httpCode));
//      String response = http.getString();
//      Serial.println(response);
//    } else {
//      Serial.println("Error in HTTP request");
//    }
//    http.end();
//  }
//  delay(2000);
//}
