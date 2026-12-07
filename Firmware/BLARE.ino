// BLARE firmware code
#include <Adafruit_GFX.h>    // graphics library
#include <Adafruit_ST7789.h> // driver for the ST7789 screen
#include <SPI.h>

#define LDR_PIN   D0   
#define SW1_PIN   D1   
#define SW3_PIN   D3
#define SW4_PIN   D4
#define TFT_CS    D5
#define TFT_BL    D6  
#define BUZZER_PIN D7
#define TFT_DC    D8
#define TFT_SCLK  D9 
#define TFT_MOSI  D10  
#define TFT_RST   -1   

const uint8_t SW_PINS[4] = {SW1_PIN, SW2_PIN, SW3_PIN, SW4_PIN};

// ---------- Backlight tuning ----------
const uint8_t MIN_BRIGHTNESS = 8;  
const uint8_t MAX_BRIGHTNESS = 255;
const float   LDR_SMOOTHING  = 0.1; 

class MyST7789 : public Adafruit_ST7789 {
public:
  MyST7789(int8_t cs, int8_t dc, int8_t rst) : Adafruit_ST7789(cs, dc, rst) {}
  void setOffsets(uint8_t col, uint8_t row) {
    _colstart = _colstart2 = col;
    _rowstart = _rowstart2 = row;
  }
};

MyST7789 tft(TFT_CS, TFT_DC, TFT_RST);

float ldrFiltered = 0;

void setBacklight(uint8_t level) {
  analogWrite(TFT_BL, 255 - level);
}

void updateBacklight() {
  int raw = analogRead(LDR_PIN); 
  ldrFiltered += LDR_SMOOTHING * (raw - ldrFiltered);
  uint8_t level = map((long)ldrFiltered, 0, 4095, MIN_BRIGHTNESS, MAX_BRIGHTNESS);
  setBacklight(level);
}

void beep(int freq, int ms) {
  tone(BUZZER_PIN, freq, ms);
}

void setup() {
  Serial.begin(115200);

  for (uint8_t i = 0; i < 4; i++) pinMode(SW_PINS[i], INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TFT_BL, OUTPUT);
  pinMode(LDR_PIN, INPUT);
  analogReadResolution(12);

  setBacklight(MAX_BRIGHTNESS);
  ldrFiltered = analogRead(LDR_PIN);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS); 
  tft.init(76, 284);        
  tft.setOffsets(82, 18);  
  tft.invertDisplay(false);
  tft.setRotation(1);     
  Serial.println("TFT Initialized!");

  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(6);
  tft.setCursor(0, 0);
  tft.print(42);

  beep(2000, 80); // startup chirp, confirms the buzzer works
}

void loop() {
  updateBacklight();

  // Simple hardware test: pressing a key shows its number and beeps
  static bool lastState[4] = {HIGH, HIGH, HIGH, HIGH};
  for (uint8_t i = 0; i < 4; i++) {
    bool state = digitalRead(SW_PINS[i]);
    if (state == LOW && lastState[i] == HIGH) {
      Serial.printf("SW%d pressed\n", i + 1);
      tft.fillScreen(ST77XX_BLACK);
      tft.setCursor(0, 0);
      tft.print("SW");
      tft.print(i + 1);
      beep(1000 + i * 400, 60);
    }
    lastState[i] = state;
  }

  delay(20); // also debounces the keys
}
