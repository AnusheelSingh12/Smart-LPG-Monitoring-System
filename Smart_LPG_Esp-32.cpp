#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <HX711.h>
#include <time.h>

// ===================== CONFIG =====================

const char* ssid     = "anusheel";
const char* password = "anusheel123";

const char* firebaseUrl = "https://smart-lpg-b31f7-default-rtdb.asia-southeast1.firebasedatabase.app/sensor_data.json";

// NTP
const char* ntpServer      = "pool.ntp.org";
const long  gmtOffset      = 19800; // IST = UTC+5:30
const int   daylightOffset = 0;

#define TEMP_THRESHOLD    45.0
#define GAS_THRESHOLD     3000
#define EMPTY_WEIGHT      15.0
#define FULL_GAS_WEIGHT   14.0
#define SEND_INTERVAL     10000

// ===================== PINS =====================

#define DHTPIN        4
#define DHTTYPE       DHT11
#define MQ2_PIN       34
#define HX711_DT      18
#define HX711_SCK     19
#define BUZZER_PIN    26
#define LED_POWER     25
#define LED_ALERT     27

// ===================== OBJECTS =====================

DHT dht(DHTPIN, DHTTYPE);
HX711 scale;

// ===================== SETUP =====================

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_POWER,  OUTPUT);
  pinMode(LED_ALERT,  OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_ALERT,  LOW);
  digitalWrite(LED_POWER,  HIGH);

  dht.begin();

  scale.begin(HX711_DT, HX711_SCK);
  Serial.println("Calibrating scale...");
  delay(2000);
  scale.set_scale(1000.0);
  scale.tare();

  connectWiFi();

  // Sync time via NTP
  configTime(gmtOffset, daylightOffset, ntpServer);
  Serial.print("Syncing time");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Time synced!");
}

// ===================== WIFI =====================

void connectWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 30) {
    delay(500);
    Serial.print(".");
    retries++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi Connected!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n⚠ WiFi connection failed.");
  }
}

// ===================== GET TIMESTAMP =====================

String getTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("⚠ Failed to get time.");
    return "1970-01-01 00:00:00";
  }
  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buffer);
}

// ===================== FIREBASE =====================

void sendToFirebase(float temperature, float humidity, int gasLevel, bool gasLeak, float weightPercent) {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
    if (WiFi.status() != WL_CONNECTED) return;
  }

  String timestamp = getTimestamp();

  HTTPClient http;
  http.begin(firebaseUrl);
  http.addHeader("Content-Type", "application/json");

  String payload = "{";
  payload += "\"temperature\":"      + String(temperature, 2)       + ",";
  payload += "\"humidity\":"         + String(humidity, 2)          + ",";
  payload += "\"gas_level\":"        + String(gasLevel)             + ",";
  payload += String("\"gas_leak\":") + (gasLeak ? "true" : "false") + ",";
  payload += "\"weight_percent\":"   + String(weightPercent, 2)     + ",";
  payload += "\"timestamp\":\""      + timestamp                    + "\"";
  payload += "}";

  Serial.println("Sending payload:");
  Serial.println(payload);

  // POST creates a new unique entry every time — nothing gets overwritten
  int responseCode = http.POST(payload);
  Serial.print("Response Code: ");
  Serial.println(responseCode);

  if (responseCode == 200 || responseCode == 201) {
    Serial.println("✅ Data sent to Firebase!");
  } else {
    Serial.print("❌ Error: ");
    Serial.println(http.getString());
  }

  http.end();
}

// ===================== LOOP =====================

unsigned long lastSendTime = 0;

void loop() {

  // ---- Read DHT ----
  float temperature = dht.readTemperature();
  float humidity    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT read failed. Skipping.");
    delay(2000);
    return;
  }

  // ---- Read MQ2 ----
  int gasLevel = analogRead(MQ2_PIN);
  bool gasLeak = (gasLevel > GAS_THRESHOLD);

  // ---- Read Weight ----
  float currentWeight = scale.get_units(10);
  if (currentWeight < 0) currentWeight = 0;

  float gasWeight = currentWeight - EMPTY_WEIGHT;
  if (gasWeight < 0) gasWeight = 0;

  float weightPercent = (gasWeight / FULL_GAS_WEIGHT) * 100.0;
  if (weightPercent > 100.0) weightPercent = 100.0;
  if (weightPercent < 0.0)   weightPercent = 0.0;

  // ---- Alert Logic ----
  bool alertActive = (gasLeak || temperature > TEMP_THRESHOLD);

  if (alertActive) {
    digitalWrite(LED_ALERT, HIGH);
    for (int i = 0; i < 3; i++) {
      tone(BUZZER_PIN, 1000);
      delay(300);
      noTone(BUZZER_PIN);
      delay(200);
    }
  } else {
    digitalWrite(LED_ALERT, LOW);
    noTone(BUZZER_PIN);
  }

  // ---- Serial Output ----
  Serial.println("------ Sensor Readings ------");
  Serial.print("Temperature : "); Serial.print(temperature); Serial.println(" °C");
  Serial.print("Humidity    : "); Serial.print(humidity);    Serial.println(" %");
  Serial.print("Gas Level   : "); Serial.println(gasLevel);
  Serial.print("Gas Leak    : "); Serial.println(gasLeak ? "YES ⚠" : "No");
  Serial.print("Weight      : "); Serial.print(currentWeight); Serial.println(" kg");
  Serial.print("Gas Level % : "); Serial.print(weightPercent); Serial.println(" %");
  Serial.print("Timestamp   : "); Serial.println(getTimestamp());
  Serial.print("Free Heap   : "); Serial.println(ESP.getFreeHeap());
  Serial.println("-----------------------------");

  // ---- Send every SEND_INTERVAL ----
  unsigned long now = millis();
  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;
    sendToFirebase(temperature, humidity, gasLevel, gasLeak, weightPercent);
  }

  delay(1000);
}