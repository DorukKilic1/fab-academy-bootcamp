// Snake Cube
// Board:   Seeed Studio XIAO ESP32S3   (Arduino IDE: Tools > Board > esp32 > XIAO_ESP32S3)
// Display: 0.96" 128x64 I2C OLED, SSD1306, address 0x3C
// Input:   4 capacitive touch electrodes, one behind each side plate of the cube
//
// Libraries (Arduino IDE > Library Manager):
//   - Adafruit SSD1306
//   - Adafruit GFX Library
//
// Wiring (matches the PCB):
//   J2 touch header   D0 = UP, D1 = RIGHT, D2 = DOWN, D3 = LEFT   (GPIO1..GPIO4)
//   J1 OLED header    3V3, GND, SCL = D10 (GPIO9), SDA = D9 (GPIO8)
//
// Do not touch the cube until the loading bar is full: that moment is used to
// measure the "not touched" value of every side.

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include "driver/touch_sens.h"

// ---------------------------------------------------------------- settings
// If a side moves the snake the wrong way, swap the numbers here.
//                              UP RIGHT DOWN LEFT
const uint8_t TOUCH_PIN[4] = {  1,   2,   3,   4 };   // GPIO numbers (D0..D3)

const uint8_t PIN_SDA = 8;      // D9
const uint8_t PIN_SCL = 9;      // D10
const uint8_t OLED_ADDR = 0x3C; // some modules use 0x3D
const uint8_t SCREEN_ROTATION = 0;   // 0 or 2 (2 = upside down)

// Touch sensitivity. A side counts as touched when its reading rises this
// much above its resting value. Lower = more sensitive.
// Open the Serial Monitor (115200) and set PRINT_TOUCH to true to tune it.
const float    TOUCH_RATIO = 0.025;  // 2.5 % above resting value
const float    TOUCH_MIN_DELTA = 500;
const bool     PRINT_TOUCH = false;

// Test mode: the snake never dies, comes out on the opposite side when it
// leaves the field, and keeps the same speed. Set to false for the real game.
const bool     TEST_MODE = true;
const uint16_t TEST_MAX_LENGTH = 20;

// How long the start screen (logo and loading bar) is shown, in milliseconds
const uint16_t LOADING_TIME = 2300;

// Game speed in milliseconds per step
const uint16_t START_DELAY = 220;
const uint16_t MIN_DELAY = 80;
const uint16_t SPEEDUP_PER_FOOD = 5;

// ---------------------------------------------------------------- display
Adafruit_SSD1306 display(128, 64, &Wire, -1);
Preferences prefs;

// Play field: top 8 px are the score bar, the rest is a framed grid of 4 px cells
const uint8_t CELL = 4;
const uint8_t COLS = 31;
const uint8_t ROWS = 13;
const uint8_t FIELD_X = 2;    // pixel position of cell (0,0)
const uint8_t FIELD_Y = 10;

enum Dir : uint8_t { DIR_UP = 0, DIR_RIGHT = 1, DIR_DOWN = 2, DIR_LEFT = 3, DIR_NONE = 255 };
const int8_t DX[4] = { 0, 1, 0, -1 };
const int8_t DY[4] = { -1, 0, 1, 0 };

// ---------------------------------------------------------------- touch
// touchRead() is broken for the ESP32-S3 in version 4.0.0 of the esp32 boards
// package (it always returns 0), so the touch hardware is used directly.
// On the ESP32-S3, GPIO1..GPIO14 are touch channels 1..14.
touch_sensor_handle_t touchSensor = NULL;
touch_channel_handle_t touchChannel[4];

float baseline[4];           // resting value of every side
bool touchState[4];

bool startTouch() {
  touch_sensor_sample_config_t sample =
      TOUCH_SENSOR_V2_DEFAULT_SAMPLE_CONFIG(500, TOUCH_VOLT_LIM_L_0V5, TOUCH_VOLT_LIM_H_2V2);
  touch_sensor_config_t config = {};
  config.power_on_wait_us = 256;
  config.meas_interval_us = 32.0f;
  config.max_meas_time_us = 0;
  config.sample_cfg_num = 1;
  config.sample_cfg = &sample;
  if (touch_sensor_new_controller(&config, &touchSensor) != ESP_OK) return false;

  for (uint8_t i = 0; i < 4; i++) {
    touch_channel_config_t channel = {};
    channel.active_thresh[0] = 2000;
    channel.charge_speed = TOUCH_CHARGE_SPEED_7;
    channel.init_charge_volt = TOUCH_INIT_CHARGE_VOLT_DEFAULT;
    if (touch_sensor_new_channel(touchSensor, TOUCH_PIN[i], &channel, &touchChannel[i]) != ESP_OK) return false;
  }

  touch_sensor_filter_config_t filter = TOUCH_SENSOR_DEFAULT_FILTER_CONFIG();
  if (touch_sensor_config_filter(touchSensor, &filter) != ESP_OK) return false;
  if (touch_sensor_enable(touchSensor) != ESP_OK) return false;
  if (touch_sensor_start_continuous_scanning(touchSensor) != ESP_OK) return false;
  delay(100);   // let the first measurements settle
  return true;
}

uint32_t readSide(uint8_t i) {
  uint32_t value = 0;
  touch_channel_read_data(touchChannel[i], TOUCH_CHAN_DATA_TYPE_SMOOTH, &value);
  return value;
}

void calibrateTouch() {
  for (uint8_t i = 0; i < 4; i++) {
    uint64_t sum = 0;
    for (uint8_t n = 0; n < 32; n++) {
      sum += readSide(i);
      delay(5);
    }
    baseline[i] = sum / 32.0f;
    touchState[i] = false;
  }
}

// Returns the side that was just pressed, or NONE.
// Only one side can be touched at a time: a finger also raises the sides next
// to it a little, so the side with the strongest signal wins.
Dir readTouch() {
  static uint8_t active = 255, candidate = 255, seen = 0;
  static uint32_t touchedSince = 0;
  uint32_t raw[4];
  float need[4], strength[4];   // strength 1.0 = just enough to be a touch
  uint8_t top = 0;

  for (uint8_t i = 0; i < 4; i++) {
    raw[i] = readSide(i);
    need[i] = max(baseline[i] * TOUCH_RATIO, TOUCH_MIN_DELTA);
    strength[i] = (raw[i] - baseline[i]) / need[i];
    if (strength[i] > strength[top]) top = i;
  }

  if (active != 255 && strength[active] < 0.5) active = 255;   // finger lifted

  // A new touch must be seen twice in a row. While one side is touched, another
  // side only takes over if it is clearly stronger.
  Dir pressed = DIR_NONE;
  bool wins = strength[top] > 1.0 && top != active &&
              (active == 255 || strength[top] > 1.3 * strength[active]);
  if (wins && top == candidate) seen++;
  else seen = wins ? 1 : 0;
  candidate = wins ? top : 255;
  if (seen >= 2) {
    active = top;
    pressed = (Dir)top;
    touchedSince = millis();
    seen = 0;
  }

  // Touched for 10 s without a break: something changed (a plate was put on, a
  // wire was moved), so measure the resting values again.
  if (active != 255 && millis() - touchedSince > 10000) {
    for (uint8_t i = 0; i < 4; i++) baseline[i] = raw[i];
    active = 255;
  }

  for (uint8_t i = 0; i < 4; i++) {
    touchState[i] = (i == active);
    // Follow slow drift (temperature, humidity) while nothing is touched.
    // Upwards very slowly, so a weak press is not learned as "not touched".
    if (active == 255) baseline[i] += (raw[i] - baseline[i]) * (raw[i] < baseline[i] ? 0.02f : 0.001f);
    if (PRINT_TOUCH) {
      Serial.printf("%s%lu/%lu ", touchState[i] ? "*" : " ", (unsigned long)raw[i], (unsigned long)(baseline[i] + need[i]));
    }
  }
  if (PRINT_TOUCH) Serial.println();
  return pressed;
}

// ---------------------------------------------------------------- game state
const uint16_t MAX_LEN = COLS * ROWS;
uint8_t sx[MAX_LEN], sy[MAX_LEN];   // ring buffer of body cells, head at index `head`
uint16_t head, length;
uint8_t foodX, foodY;
Dir dir, nextDir, queuedDir;
uint16_t score, best;
uint16_t stepDelay;
uint32_t lastStep, stateSince;

enum State { TITLE, PLAYING, GAME_OVER } state = TITLE;

bool onSnake(uint8_t x, uint8_t y, bool skipTail) {
  uint16_t n = skipTail ? length - 1 : length;
  for (uint16_t i = 0; i < n; i++) {
    uint16_t k = (head + MAX_LEN - i) % MAX_LEN;
    if (sx[k] == x && sy[k] == y) return true;
  }
  return false;
}

void placeFood() {
  do {
    foodX = random(COLS);
    foodY = random(ROWS);
  } while (onSnake(foodX, foodY, false));
}

void newGame() {
  length = 3;
  head = 2;
  for (uint8_t i = 0; i < 3; i++) {
    sx[i] = COLS / 2 - 2 + i;
    sy[i] = ROWS / 2;
  }
  dir = nextDir = DIR_RIGHT;
  queuedDir = DIR_NONE;
  score = 0;
  stepDelay = START_DELAY;
  placeFood();
  lastStep = millis();
  state = PLAYING;
}

// Accept a turn unless it would reverse the snake into itself.
// One extra turn is queued so quick double taps (e.g. UP then LEFT) are kept.
void handleTurn(Dir d) {
  if (d == DIR_NONE) return;
  Dir ref = (nextDir != dir) ? nextDir : dir;
  if (nextDir == dir) {
    if (d != ref && (d + 2) % 4 != ref) nextDir = d;
  } else if (queuedDir == DIR_NONE) {
    if (d != ref && (d + 2) % 4 != ref) queuedDir = d;
  }
}

void step() {
  dir = nextDir;
  if (queuedDir != DIR_NONE) { nextDir = queuedDir; queuedDir = DIR_NONE; }

  int16_t nx = sx[head] + DX[dir];
  int16_t ny = sy[head] + DY[dir];
  if (TEST_MODE) {
    nx = (nx + COLS) % COLS;
    ny = (ny + ROWS) % ROWS;
  }
  bool eating = (nx == foodX && ny == foodY);

  bool hitWall = nx < 0 || ny < 0 || nx >= COLS || ny >= ROWS;
  if (!TEST_MODE && (hitWall || onSnake(nx, ny, !eating))) {
    if (score > best) {
      best = score;
      prefs.putUShort("best", best);
    }
    state = GAME_OVER;
    stateSince = millis();
    return;
  }

  head = (head + 1) % MAX_LEN;
  sx[head] = nx;
  sy[head] = ny;
  if (eating) {
    if (!TEST_MODE || length < TEST_MAX_LENGTH) length++;
    score++;
    if (!TEST_MODE && stepDelay > MIN_DELAY + SPEEDUP_PER_FOOD) stepDelay -= SPEEDUP_PER_FOOD;
    if (length < MAX_LEN) placeFood();
  }
}

// ---------------------------------------------------------------- drawing
void drawCell(uint8_t x, uint8_t y, bool filled) {
  int16_t px = FIELD_X + x * CELL, py = FIELD_Y + y * CELL;
  if (filled) display.fillRect(px, py, CELL - 1, CELL - 1, SSD1306_WHITE);
  else        display.drawRect(px, py, CELL - 1, CELL - 1, SSD1306_WHITE);
}

void drawGame() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.printf("SCORE %u", score);
  display.setCursor(80, 0);
  display.printf("BEST %u", best);
  display.drawRect(0, 8, 128, 56, SSD1306_WHITE);

  for (uint16_t i = 0; i < length; i++) {
    uint16_t k = (head + MAX_LEN - i) % MAX_LEN;
    drawCell(sx[k], sy[k], true);
  }
  // food: hollow square that blinks slightly
  if ((millis() / 250) % 4 != 0) drawCell(foodX, foodY, false);
  display.display();
}

void drawCentered(const char *text, int16_t y, uint8_t size) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(size);
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((128 - w) / 2, y);
  display.print(text);
}

void drawTitle() {
  display.clearDisplay();
  drawCentered("SNAKE", 6, 3);
  drawCentered("CUBE", 32, 1);
  if ((millis() / 500) % 2) drawCentered("touch any side", 50, 1);
  display.display();
}

void drawGameOver() {
  char buf[24];
  display.clearDisplay();
  drawCentered("GAME OVER", 4, 2);
  snprintf(buf, sizeof(buf), "score %u", score);
  drawCentered(buf, 28, 1);
  snprintf(buf, sizeof(buf), "best  %u", best);
  drawCentered(buf, 38, 1);
  if (millis() - stateSince > 1000 && (millis() / 500) % 2) drawCentered("touch to restart", 54, 1);
  display.display();
}

// ---------------------------------------------------------------- start screen
const uint8_t LOGO_W = 47;
const uint8_t LOGO_H = 50;
const uint8_t LOGO[] PROGMEM = {
  0x7F, 0xFF, 0xFC, 0x00, 0x00, 0x00,
  0x3F, 0xFF, 0xFF, 0x80, 0x00, 0x00,
  0x0F, 0xFF, 0xFF, 0xE0, 0x00, 0x00,
  0x07, 0xC0, 0x01, 0xF0, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0xF8, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0x7C, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0x3E, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0x3F, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0x3F, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0x1F, 0x00, 0x00,
  0x07, 0xC0, 0x00, 0x1F, 0x80, 0x00,
  0x07, 0xC0, 0x00, 0x1F, 0x80, 0x00,
  0x07, 0xC3, 0xFF, 0xFF, 0xC0, 0x00,
  0x07, 0xC1, 0xFF, 0xFF, 0xFC, 0x00,
  0x07, 0xC0, 0x7F, 0xFF, 0xFF, 0x00,
  0x07, 0xC0, 0x3E, 0x0F, 0xCF, 0x80,
  0x07, 0xC0, 0x3E, 0x0F, 0xC7, 0xC0,
  0x07, 0xC0, 0x3E, 0x0F, 0xC3, 0xE0,
  0x07, 0xC0, 0x3E, 0x0F, 0xC1, 0xF0,
  0x07, 0xC0, 0x3E, 0x0F, 0xC1, 0xF8,
  0x07, 0xC0, 0x3E, 0x0F, 0xC1, 0xF8,
  0x07, 0xC0, 0x3E, 0x0F, 0xC0, 0xF8,
  0x07, 0xC0, 0x3E, 0x0F, 0xC0, 0xFC,
  0x07, 0xC0, 0x3E, 0x0F, 0xC0, 0xFC,
  0x07, 0xC0, 0x3E, 0x1F, 0xC0, 0xFC,
  0x07, 0xC0, 0x3E, 0x1F, 0x80, 0x7E,
  0x07, 0xC0, 0x3E, 0x1F, 0x80, 0x7E,
  0x07, 0xC0, 0x3E, 0x1F, 0x80, 0x7E,
  0x07, 0xC0, 0x3E, 0x1F, 0x80, 0x7E,
  0x07, 0xC0, 0x3E, 0x3F, 0x00, 0x7E,
  0x07, 0xC0, 0x3E, 0x3F, 0x00, 0x7E,
  0x07, 0xC0, 0x3E, 0x3E, 0x00, 0x7E,
  0x07, 0xC0, 0x3E, 0x7C, 0x00, 0x7E,
  0x07, 0xC0, 0x3E, 0xF8, 0x00, 0x7E,
  0x07, 0xC0, 0x3F, 0xF0, 0x00, 0x7E,
  0x0F, 0xE0, 0x7F, 0xE0, 0x00, 0x7E,
  0x1F, 0xFF, 0xFF, 0x80, 0x00, 0x7E,
  0x7F, 0xFF, 0xFE, 0x00, 0x00, 0xFC,
  0x00, 0x00, 0x3E, 0x00, 0x00, 0xFC,
  0x00, 0x00, 0x3E, 0x00, 0x00, 0xFC,
  0x00, 0x00, 0x3E, 0x00, 0x00, 0xFC,
  0x00, 0x00, 0x3E, 0x00, 0x00, 0xF8,
  0x00, 0x00, 0x3E, 0x00, 0x01, 0xF8,
  0x00, 0x00, 0x3E, 0x00, 0x01, 0xF0,
  0x00, 0x00, 0x3E, 0x00, 0x03, 0xE0,
  0x00, 0x00, 0x3E, 0x00, 0x07, 0xE0,
  0x00, 0x00, 0x3E, 0x00, 0x0F, 0xC0,
  0x00, 0x00, 0x3F, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0xFF, 0xFF, 0xFC, 0x00,
  0x00, 0x03, 0xFF, 0xFF, 0xF0, 0x00,
};

void drawLoading(float part) {   // part: 0.0 = empty bar, 1.0 = full bar
  const uint8_t BAR_W = 80, BAR_H = 7;
  const uint8_t barX = (128 - BAR_W) / 2, barY = 64 - BAR_H;
  display.clearDisplay();
  display.drawBitmap((128 - LOGO_W) / 2, 0, LOGO, LOGO_W, LOGO_H, SSD1306_WHITE);
  display.drawRect(barX, barY, BAR_W, BAR_H, SSD1306_WHITE);
  display.fillRect(barX + 2, barY + 2, (BAR_W - 4) * part, BAR_H - 4, SSD1306_WHITE);
  display.display();
}

// Shows the logo while the bar fills up, then measures the resting value of
// every side. Hands off the cube until the bar is full.
void showLoading() {
  uint32_t start = millis();
  while (millis() - start < LOADING_TIME) {
    drawLoading((millis() - start) / (float)LOADING_TIME);
    delay(10);
  }
  drawLoading(1.0f);
  calibrateTouch();
}

// ---------------------------------------------------------------- main
void startScreenBus() {
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  Wire.setTimeOut(50);
}

bool screenAnswers() {
  Wire.beginTransmission(OLED_ADDR);
  return Wire.endTransmission() == 0;
}

void setup() {
  Serial.begin(115200);
  startScreenBus();

  if (!startTouch()) Serial.println("Touch sensor could not be started.");
  if (PRINT_TOUCH) calibrateTouch();

  // display.begin() does not notice a missing screen, so ask the screen first.
  // Blink the built-in LED until it answers.
  pinMode(LED_BUILTIN, OUTPUT);
  while (!screenAnswers()) {
    Serial.println("OLED not found. Check the 4 screen wires and OLED_ADDR (0x3C / 0x3D).");
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    if (PRINT_TOUCH) readTouch();
    delay(300);
    // The first try after power-up can fail and stay stuck, so restart the bus.
    Wire.end();
    startScreenBus();
  }
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  Serial.printf("Screen found after %lu ms.\n", (unsigned long)millis());
  display.setRotation(SCREEN_ROTATION);
  display.setTextColor(SSD1306_WHITE);

  prefs.begin("snake", false);
  best = prefs.getUShort("best", 0);
  randomSeed(esp_random());

  showLoading();
  stateSince = millis();
}

void loop() {
  Dir t = readTouch();

  switch (state) {
    case TITLE:
      if (t != DIR_NONE) newGame();
      else drawTitle();
      break;

    case PLAYING:
      handleTurn(t);
      if (millis() - lastStep >= stepDelay) {
        lastStep = millis();
        step();
      }
      if (state == PLAYING) drawGame();
      break;

    case GAME_OVER:
      if (t != DIR_NONE && millis() - stateSince > 1000) newGame();
      else drawGameOver();
      break;
  }
  delay(5);
}
