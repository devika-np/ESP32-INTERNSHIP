
#include <DHT.h>
#include <math.h>

// -------------------- DHT22 Configuration --------------------
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// -------------------- SensorBundle --------------------
struct SensorBundle {
  float temperature_c;
  float humidity_pct;

  bool temperatureValid;
  bool humidityValid;
  bool ok;
};

// -------------------- Configuration --------------------
const int MEDIAN_SIZE = 3;
const int MAX_RETRIES = 3;

const unsigned long SAMPLE_INTERVAL = 2500;
const unsigned long RETRY_INTERVAL = 2100;

// Store last 3 GOOD readings
float temperatureSamples[MEDIAN_SIZE];
float humiditySamples[MEDIAN_SIZE];

int sampleCount = 0;
int sampleIndex = 0;

unsigned long lastSampleTime = 0;


// ============================================================
// Calculate median of 3 values
// ============================================================
float median3(float a, float b, float c) {

  if (a > b) {
    float temp = a;
    a = b;
    b = temp;
  }

  if (b > c) {
    float temp = b;
    b = c;
    c = temp;
  }

  if (a > b) {
    float temp = a;
    a = b;
    b = temp;
  }

  return b;
}


// ============================================================
// Read DHT22 with error handling and retries
// ============================================================
SensorBundle readSensor() {

  SensorBundle reading;

  reading.temperature_c = NAN;
  reading.humidity_pct = NAN;

  reading.temperatureValid = false;
  reading.humidityValid = false;
  reading.ok = false;

  for (int attempt = 1; attempt <= MAX_RETRIES; attempt++) {

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    // Check NaN and sensor operating ranges
    bool humidityValid =
      !isnan(humidity) && humidity >= 0 && humidity <= 100;

    bool temperatureValid =
      !isnan(temperature) &&
      temperature >= -40 && temperature <= 80;

    if (temperatureValid && humidityValid) {

      reading.temperature_c = temperature;
      reading.humidity_pct = humidity;

      reading.temperatureValid = true;
      reading.humidityValid = true;
      reading.ok = true;

      return reading;
    }

    Serial.print("DHT22 read failed - attempt ");
    Serial.print(attempt);
    Serial.println("/3");

    if (attempt < MAX_RETRIES) {
      delay(RETRY_INTERVAL);
    }
  }

  Serial.println("ERROR: DHT22 failed after 3 attempts.");

  return reading;
}


// ============================================================
// Store only valid readings
// ============================================================
void storeGoodSample(float temperature, float humidity) {

  temperatureSamples[sampleIndex] = temperature;
  humiditySamples[sampleIndex] = humidity;

  sampleIndex = (sampleIndex + 1) % MEDIAN_SIZE;

  if (sampleCount < MEDIAN_SIZE) {
    sampleCount++;
  }
}


// ============================================================
// Print structured JSON output
// ============================================================
void printJSON(float temperature, float humidity, bool ok) {

  Serial.print("{");

  Serial.print("\"temperature_c\":");

  if (ok) {
    Serial.print(temperature, 1);
  } else {
    Serial.print("null");
  }

  Serial.print(",");

  Serial.print("\"humidity_pct\":");

  if (ok) {
    Serial.print(humidity, 1);
  } else {
    Serial.print("null");
  }

  Serial.print(",");

  Serial.print("\"ok\":");

  Serial.print(ok ? "true" : "false");

  Serial.println("}");
}


// ============================================================
// SETUP
// ============================================================
void setup() {

  Serial.begin(115200);

  dht.begin();

  Serial.println();
  Serial.println("==================================");
  Serial.println("NEXFORZ DAY 5 - DHT22 SENSOR");
  Serial.println("==================================");

  Serial.println("GPIO: 4");
  Serial.println("Sensor: DHT22");
  Serial.println("Maximum retries: 3");
  Serial.println("Median filter: Last 3 good samples");

  Serial.println("Sensor warm-up...");
  delay(2000);

  Serial.println("Sensor ready!");
  Serial.println();
}


// ============================================================
// LOOP
// ============================================================
void loop() {

  unsigned long currentTime = millis();

  // Maintain minimum sampling interval
  if (currentTime - lastSampleTime < SAMPLE_INTERVAL) {
    return;
  }

  Serial.println("----------------------------------");
  Serial.println("Reading DHT22 sensor...");

  // Read sensor with retry handling
  SensorBundle reading = readSensor();

  if (reading.ok) {

    Serial.print("Temperature: ");
    Serial.print(reading.temperature_c, 1);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(reading.humidity_pct, 1);
    Serial.println(" %");

    // Store only successful readings
    storeGoodSample(
      reading.temperature_c,
      reading.humidity_pct
    );

    Serial.println("SensorBundle: VALID");

    // Apply median filter after 3 good samples
    if (sampleCount == MEDIAN_SIZE) {

      float filteredTemperature = median3(
        temperatureSamples[0],
        temperatureSamples[1],
        temperatureSamples[2]
      );

      float filteredHumidity = median3(
        humiditySamples[0],
        humiditySamples[1],
        humiditySamples[2]
      );

      Serial.println("----- MEDIAN FILTER -----");

      Serial.print("Filtered temperature_c: ");
      Serial.println(filteredTemperature, 1);

      Serial.print("Filtered humidity_pct: ");
      Serial.println(filteredHumidity, 1);

      Serial.println("----- JSON OUTPUT -----");

      printJSON(
        filteredTemperature,
        filteredHumidity,
        true
      );

    } else {

      Serial.print("Waiting for ");
      Serial.print(MEDIAN_SIZE - sampleCount);
      Serial.println(" more good sample(s) for median filter.");

      printJSON(
        reading.temperature_c,
        reading.humidity_pct,
        true
      );
    }

  } else {

    Serial.println("SensorBundle: INVALID");

    // Previous good readings are retained
    Serial.println("Previous valid samples retained.");

    printJSON(NAN, NAN, false);
  }

  // Update time after completing the reading cycle
  lastSampleTime = millis();

  Serial.println("----------------------------------");
}
