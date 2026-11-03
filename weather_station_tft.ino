
#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>
#include <TouchScreen.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_BMP085.h>

// ---------------- DISPLAY ----------------
MCUFRIEND_kbv tft;

#define BLACK   0x0000
#define WHITE   0xFFFF
#define BLUE    0x001F
#define CYAN    0x07FF
#define GREEN   0x07E0
#define RED     0xF800
#define YELLOW  0xFFE0
#define NAVY    0x000F
#define GREY    0x8410

// ---------------- TOUCHSCREEN ----------------
// Standard MCUFRIEND resistive touchscreen pins
#define YP A3
#define XM A2
#define YM 9
#define XP 8

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

// These are STARTING calibration values.
// Calibrate using the TouchScreen_Calibr_native example
// if touch positions are inaccurate.
#define TS_LEFT  907
#define TS_RT    136
#define TS_TOP   942
#define TS_BOT   139

// ---------------- SENSORS ----------------
#define DHTPIN 22
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
Adafruit_BMP085 bmp;

// ---------------- VARIABLES ----------------
float temperature = 0;
float humidity = 0;
float pressure = 0;
float altitude = 0;

bool bmpAvailable = false;

unsigned long lastUpdate = 0;
const unsigned long updateInterval = 2000;

int screenWidth;
int screenHeight;

// ---------------- DRAW DASHBOARD ----------------
void drawDashboard() {
  tft.fillScreen(BLACK);

  // Header
  tft.fillRect(0, 0, screenWidth, 48, NAVY);
  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(12, 12);
  tft.print("WEATHER STATION");

  // Temperature card
  tft.fillRoundRect(10, 65, screenWidth / 2 - 15, 95, 10, BLUE);
  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.setCursor(22, 78);
  tft.print("TEMPERATURE");

  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(22, 112);
  tft.print("--.- C");

  // Humidity card
  tft.fillRoundRect(screenWidth / 2 + 5, 65,
                    screenWidth / 2 - 15, 95, 10, NAVY);
  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.setCursor(screenWidth / 2 + 17, 78);
  tft.print("HUMIDITY");

  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(screenWidth / 2 + 17, 112);
  tft.print("-- %");

  // Pressure card
  tft.fillRoundRect(10, 175, screenWidth / 2 - 15, 95, 10, NAVY);
  tft.setTextColor(YELLOW);
  tft.setTextSize(2);
  tft.setCursor(22, 188);
  tft.print("PRESSURE");

  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(22, 222);
  tft.print("---- hPa");

  // Altitude card
  tft.fillRoundRect(screenWidth / 2 + 5, 175,
                    screenWidth / 2 - 15, 95, 10, BLUE);
  tft.setTextColor(YELLOW);
  tft.setTextSize(2);
  tft.setCursor(screenWidth / 2 + 17, 188);
  tft.print("ALTITUDE");

  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(screenWidth / 2 + 17, 222);
  tft.print("---- m");

  // Refresh button
  tft.fillRoundRect(screenWidth / 2 - 75, 285,
                    150, 35, 8, GREEN);
  tft.setTextColor(BLACK);
  tft.setTextSize(2);
  tft.setCursor(screenWidth / 2 - 52, 295);
  tft.print("REFRESH");
}

// ---------------- UPDATE VALUES ----------------
void updateReadings() {
  float newTemperature = dht.readTemperature();
  float newHumidity = dht.readHumidity();

  if (!isnan(newTemperature)) {
    temperature = newTemperature;
  }

  if (!isnan(newHumidity)) {
    humidity = newHumidity;
  }

  if (bmpAvailable) {
    pressure = bmp.readPressure() / 100.0;
    altitude = bmp.readAltitude(101325.0);
  }

  // Temperature
  tft.fillRect(18, 110, screenWidth / 2 - 30, 42, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(22, 112);

  if (isnan(newTemperature)) {
    tft.print("ERR");
  } else {
    tft.print(temperature, 1);
    tft.print(" C");
  }

  // Humidity
  tft.fillRect(screenWidth / 2 + 13, 110,
               screenWidth / 2 - 30, 42, NAVY);
  tft.setCursor(screenWidth / 2 + 17, 112);

  if (isnan(newHumidity)) {
    tft.print("ERR");
  } else {
    tft.print(humidity, 0);
    tft.print(" %");
  }

  // Pressure
  tft.fillRect(18, 220, screenWidth / 2 - 30, 42, NAVY);
  tft.setCursor(22, 222);

  if (bmpAvailable) {
    tft.print(pressure, 1);
    tft.print(" hPa");
  } else {
    tft.print("NO BMP");
  }

  // Altitude
  tft.fillRect(screenWidth / 2 + 13, 220,
               screenWidth / 2 - 30, 42, BLUE);
  tft.setCursor(screenWidth / 2 + 17, 222);

  if (bmpAvailable) {
    tft.print(altitude, 0);
    tft.print(" m");
  } else {
    tft.print("NO BMP");
  }

  Serial.println("------ WEATHER DATA ------");
  Serial.print("Temperature: ");
  Serial.println(temperature);
  Serial.print("Humidity: ");
  Serial.println(humidity);
  Serial.print("Pressure: ");
  Serial.println(pressure);
  Serial.print("Altitude: ");
  Serial.println(altitude);
}

// ---------------- TOUCH CHECK ----------------
void checkTouch() {
  TSPoint p = ts.getPoint();

  // Restore TFT pin modes after reading touch
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  if (p.z > 100 && p.z < 1000) {
    int x = map(p.y, TS_TOP, TS_BOT, 0, screenWidth);
    int y = map(p.x, TS_RT, TS_LEFT, 0, screenHeight);

    if (x >= 0 && x <= screenWidth &&
        y >= 280 && y <= 325) {
      updateReadings();
      lastUpdate = millis();
      delay(250);
    }
  }
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);
  Wire.begin();

  dht.begin();

  bmpAvailable = bmp.begin();

  uint16_t ID = tft.readID();

  Serial.print("TFT Display ID: 0x");
  Serial.println(ID, HEX);

  // Common fallback for some MCUFRIEND shields
  if (ID == 0xD3D3 || ID == 0x0000 || ID == 0xFFFF) {
    Serial.println("Unknown TFT ID. Check shield compatibility.");
    ID = 0x9486;
  }

  tft.begin(ID);
  tft.setRotation(1);

  screenWidth = tft.width();
  screenHeight = tft.height();

  Serial.print("BMP180: ");
  Serial.println(bmpAvailable ? "Detected" : "Not detected");

  drawDashboard();
  updateReadings();

  lastUpdate = millis();
}

// ---------------- MAIN LOOP ----------------
void loop() {
  checkTouch();

  if (millis() - lastUpdate >= updateInterval) {
    updateReadings();
    lastUpdate = millis();
  }
}
