#if __has_include("secrets.h")
#include "secrets.h"
#else
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define USER_EMAIL "YOUR_FIREBASE_EMAIL"
#define USER_PASSWORD "YOUR_FIREBASE_PASSWORD"
#define API_KEY "YOUR_FIREBASE_API_KEY"
#define DATABASE_URL "YOUR_FIREBASE_DATABASE_URL"
#endif

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "FirebaseESP32.h"

#define PIR_PIN 12
#define LED_PIN 15

const unsigned long HOLD_MS = 5000; // lampu tetap nyala 5 detik setelah gerakan terakhir

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;
BlynkTimer timer;

unsigned long lastMotion = 0;
bool lampu = false;
bool perluKirim = true;

void sendData()
{
  if (!perluKirim || !Firebase.ready())
    return;

  String status;
  if (lampu)
    status = "Lampu ON";
  else
    status = "Lampu OFF";

  FirebaseJson data;
  data.add("lampu", lampu ? 1 : 0);
  data.add("status", status);
  data.set("timestamp/.sv", "timestamp");

  if (Firebase.pushJSON(fbdo, "/lampu_otomatis", data))
  {
    perluKirim = false;
    Serial.printf("Firebase OK: %s\n", status.c_str());
  }
  else
    Serial.printf("Firebase gagal: %s\n", fbdo.errorReason().c_str());

  if (lampu)
    Blynk.virtualWrite(V0, 1);
  else
    Blynk.virtualWrite(V0, 0);
  Blynk.virtualWrite(V1, status);
}

void bacaPir()
{
  if (digitalRead(PIR_PIN) == HIGH)
    lastMotion = millis();

  bool nyala = lastMotion > 0 && millis() - lastMotion < HOLD_MS;
  if (nyala != lampu)
  {
    lampu = nyala;
    perluKirim = true;
    digitalWrite(LED_PIN, lampu);
    if (lampu)
      Serial.println("Ada gerakan Lampu ON");
    else
      Serial.println("Sepi Lampu OFF");
  }
}

// Lampu jalan di task sendiri, jadi tetap responsif walau WiFi/Firebase/Blynk lambat
void taskLampu(void *)
{
  for (;;)
  {
    bacaPir();
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  xTaskCreate(taskLampu, "lampu", 4096, NULL, 2, NULL);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
    delay(500);
  Serial.println("WiFi nyambung");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();

  timer.setInterval(500L, sendData);
}

void loop()
{
  Blynk.run();
  timer.run();
}
