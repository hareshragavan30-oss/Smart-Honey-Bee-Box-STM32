#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Change these assignments if your wiring is different.
const uint32_t DHT_INSIDE_PIN  = PA2;
const uint32_t DHT_OUTSIDE_PIN = PA3;
const uint32_t MIC_PIN         = PA0;

const uint32_t GREEN_LED_PIN  = PB12;
const uint32_t YELLOW_LED_PIN = PB13;
const uint32_t RED_LED_PIN    = PB14;

const uint32_t ACTIVE_BUZZER_PIN  = PB10;
const uint32_t PASSIVE_BUZZER_PIN = PB1;

// Starting values for bench testing. Tune after measuring your setup.
// Microphone thresholds are peak-to-peak ADC counts on a 12-bit scale.
const uint16_t MIC_WARNING = 650;
const uint16_t MIC_HIGH    = 1200;

const float TEMP_WARNING = 36.0;
const float TEMP_HIGH    = 39.0;

const uint32_t DHT_INTERVAL_MS  = 2500;
const uint32_t MIC_WINDOW_MS    = 50;
const uint32_t DISPLAY_PAGE_MS  = 3000;
const uint32_t DISPLAY_UPDATE_MS = 250;

DHT dhtInside(DHT_INSIDE_PIN, DHT22);
DHT dhtOutside(DHT_OUTSIDE_PIN, DHT22);
LiquidCrystal_I2C lcd(0x27, 16, 2);

struct ClimateReading {
  float temperature;
  float humidity;

  bool valid() const {
    return !isnan(temperature) && !isnan(humidity);
  }
};

ClimateReading inside = {NAN, NAN};
ClimateReading outside = {NAN, NAN};

enum AlertState { NORMAL, WARNING, HIGH_ALERT, SENSOR_ERROR };

AlertState alertState = SENSOR_ERROR;
bool climateReady = false;
bool passiveBuzzing = false;

uint16_t micMin = 4095;
uint16_t micMax = 0;
uint16_t micPeakToPeak = 0;
uint8_t warningWindows = 0;
uint8_t highWindows = 0;

uint32_t lastDht = 0;
uint32_t micWindowStart = 0;
uint32_t lastDisplayUpdate = 0;

void printLine(uint8_t row, const char *text) {
  lcd.setCursor(0, row);

  uint8_t column = 0;
  while (column < 16 && text[column] != '\0') {
    lcd.print(text[column]);
    column++;
  }
  while (column < 16) {
    lcd.print(' ');
    column++;
  }
}

ClimateReading readClimate(DHT &sensor) {
  ClimateReading reading;
  reading.temperature = sensor.readTemperature();
  reading.humidity = sensor.readHumidity();
  return reading;
}

void updateMicrophone(uint32_t now) {
  uint16_t sample = analogRead(MIC_PIN);
  if (sample < micMin) micMin = sample;
  if (sample > micMax) micMax = sample;

  if (now - micWindowStart < MIC_WINDOW_MS) return;

  micPeakToPeak = micMax - micMin;
  micMin = 4095;
  micMax = 0;
  micWindowStart = now;

  // Require three consecutive windows to reject brief sound spikes.
  warningWindows = micPeakToPeak >= MIC_WARNING
                     ? min(warningWindows + 1, 3) : 0;
  highWindows = micPeakToPeak >= MIC_HIGH
                  ? min(highWindows + 1, 3) : 0;
}

AlertState getAlertState() {
  if ((inside.valid() && inside.temperature >= TEMP_HIGH) ||
      highWindows >= 3) {
    return HIGH_ALERT;
  }

  if (climateReady && (!inside.valid() || !outside.valid())) {
    return SENSOR_ERROR;
  }

  if ((inside.valid() && inside.temperature >= TEMP_WARNING) ||
      warningWindows >= 3) {
    return WARNING;
  }

  return climateReady ? NORMAL : SENSOR_ERROR;
}

const char *statusText() {
  switch (alertState) {
    case NORMAL:       return "NORMAL";
    case WARNING:      return "WARNING";
    case HIGH_ALERT:   return "HIGH ACTIVITY";
    case SENSOR_ERROR: return climateReady ? "DHT22 ERROR" : "STARTING";
  }
  return "";
}

void updateOutputs(uint32_t now) {
  digitalWrite(GREEN_LED_PIN, alertState == NORMAL);
  digitalWrite(YELLOW_LED_PIN,
               alertState == WARNING || alertState == SENSOR_ERROR);
  digitalWrite(RED_LED_PIN, alertState == HIGH_ALERT);

  // High alert gives two short active-buzzer beeps every 2 seconds.
  uint32_t phase = now % 2000;
  bool activeOn = alertState == HIGH_ALERT &&
                  (phase < 150 || (phase >= 300 && phase < 450));
  digitalWrite(ACTIVE_BUZZER_PIN, activeOn ? HIGH : LOW);

  // Warning gives one short passive-buzzer beep per second.
  bool passiveOn = alertState == WARNING && now % 1000 < 150;
  if (passiveOn != passiveBuzzing) {
    passiveBuzzing = passiveOn;
    if (passiveOn) {
      tone(PASSIVE_BUZZER_PIN, 2000);
    } else {
      noTone(PASSIVE_BUZZER_PIN);
    }
  }
}

void showClimate(const char *label, const ClimateReading &reading) {
  printLine(0, label);

  if (!reading.valid()) {
    printLine(1, "DHT22 ERROR");
    return;
  }

  // Whole-number display keeps both readings on one LCD row.
  char line[17];
  snprintf(line, sizeof(line), "T:%dC  H:%d%%",
           (int)roundf(reading.temperature),
           (int)roundf(reading.humidity));
  printLine(1, line);
}

void updateDisplay(uint32_t now) {
  if (!climateReady) {
    printLine(0, "SMART BEEHIVE");
    printLine(1, "Sensor warm-up");
    return;
  }

  uint8_t page = (now / DISPLAY_PAGE_MS) % 3;

  if (page == 0) {
    showClimate("INSIDE HIVE", inside);
  } else if (page == 1) {
    showClimate("OUTSIDE HIVE", outside);
  } else {
    char line[17];
    snprintf(line, sizeof(line), "Mic p-p: %u",
             (unsigned int)micPeakToPeak);
    printLine(0, line);
    printLine(1, statusText());
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(ACTIVE_BUZZER_PIN, OUTPUT);
  pinMode(PASSIVE_BUZZER_PIN, OUTPUT);
  digitalWrite(ACTIVE_BUZZER_PIN, LOW);
  digitalWrite(PASSIVE_BUZZER_PIN, LOW);

  dhtInside.begin();
  dhtOutside.begin();

  Wire.setSDA(PB7);
  Wire.setSCL(PB6);
  Wire.begin();

  lcd.init();
  lcd.backlight();

  lastDht = millis();
  micWindowStart = lastDht;
  updateDisplay(lastDht);
}

void loop() {
  uint32_t now = millis();
  updateMicrophone(now);

  bool newClimateReading = now - lastDht >= DHT_INTERVAL_MS;
  if (newClimateReading) {
    lastDht = now;
    inside = readClimate(dhtInside);
    outside = readClimate(dhtOutside);
    climateReady = true;
  }

  alertState = getAlertState();
  updateOutputs(now);

  if (now - lastDisplayUpdate >= DISPLAY_UPDATE_MS) {
    lastDisplayUpdate = now;
    updateDisplay(now);
  }

  if (newClimateReading) {
    Serial.print("Inside T/H: ");
    Serial.print(inside.temperature, 1);
    Serial.print(" C / ");
    Serial.print(inside.humidity, 1);
    Serial.print("% | Outside T/H: ");
    Serial.print(outside.temperature, 1);
    Serial.print(" C / ");
    Serial.print(outside.humidity, 1);
    Serial.print("% | Mic p-p: ");
    Serial.print(micPeakToPeak);
    Serial.print(" | ");
    Serial.println(statusText());
  }
}
