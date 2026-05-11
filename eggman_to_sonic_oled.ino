#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C
#define SDA_PIN 21
#define SCL_PIN 22
#define MORPH_FRAMES 48
#define MORPH_FRAME_DELAY_MS 55
#define HOLD_FRAMES 32
#define HOLD_FRAME_DELAY_MS 70
#define SPARKLE_BLINK_MS 140
#define TEXT_APPEAR_THRESHOLD 0.6f
#define TEXT_BLINK_CYCLE_FRAMES 4

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static float lerpFloat(float a, float b, float t) {
  return a + (b - a) * t;
}

void drawMorphFace(float t) {
  const int cx = SCREEN_WIDTH / 2;
  const int cy = SCREEN_HEIGHT / 2;

  const int headW = (int)lerpFloat(54.0f, 40.0f, t);
  const int headH = (int)lerpFloat(46.0f, 40.0f, t);
  const int headR = (int)lerpFloat(10.0f, 14.0f, t);
  display.drawRoundRect(cx - headW / 2, cy - headH / 2, headW, headH, headR, SSD1306_WHITE);

  const int spikes = (int)lerpFloat(0.0f, 6.0f, t);
  for (int i = 0; i < spikes; i++) {
    int sx = cx - 24 + (i * 8);
    int sy = cy - headH / 2;
    display.drawTriangle(sx, sy, sx + 4, sy - 10, sx + 8, sy, SSD1306_WHITE);
  }

  const int eyeY = cy - 8;
  const int eyeDX = (int)lerpFloat(10.0f, 8.0f, t);
  display.fillCircle(cx - eyeDX, eyeY, 2, SSD1306_WHITE);
  display.fillCircle(cx + eyeDX, eyeY, 2, SSD1306_WHITE);

  const int browLift = (int)lerpFloat(0.0f, 3.0f, t);
  display.drawLine(cx - eyeDX - 5, eyeY - 6 + browLift, cx - eyeDX + 5, eyeY - 6 - browLift, SSD1306_WHITE);
  display.drawLine(cx + eyeDX - 5, eyeY - 6 - browLift, cx + eyeDX + 5, eyeY - 6 + browLift, SSD1306_WHITE);

  const int noseR = (int)lerpFloat(5.0f, 2.0f, t);
  display.fillCircle(cx, cy - 1, noseR, SSD1306_WHITE);

  const float moustacheStrength = 1.0f - t;
  if (moustacheStrength > 0.05f) {
    const int len = (int)(18 * moustacheStrength);
    const int drop = (int)(7 * moustacheStrength);
    display.drawLine(cx - 4, cy + 2, cx - 4 - len, cy + 2 + drop, SSD1306_WHITE);
    display.drawLine(cx - 4, cy + 5, cx - 4 - len + 3, cy + 6 + drop, SSD1306_WHITE);
    display.drawLine(cx + 4, cy + 2, cx + 4 + len, cy + 2 + drop, SSD1306_WHITE);
    display.drawLine(cx + 4, cy + 5, cx + 4 + len - 3, cy + 6 + drop, SSD1306_WHITE);
  }

  const int mouthW = (int)lerpFloat(20.0f, 24.0f, t);
  const int mouthY = cy + 13;
  const int smile = (int)lerpFloat(-4.0f, 5.0f, t);
  display.drawLine(cx - mouthW / 2, mouthY, cx, mouthY + smile, SSD1306_WHITE);
  display.drawLine(cx, mouthY + smile, cx + mouthW / 2, mouthY, SSD1306_WHITE);

  if (t > 0.75f) {
    int sparkleOffset = ((millis() / SPARKLE_BLINK_MS) % 2 == 0) ? 0 : 1;
    display.drawPixel(cx - 24, cy - 20 - sparkleOffset, SSD1306_WHITE);
    display.drawPixel(cx + 24, cy - 20 + sparkleOffset, SSD1306_WHITE);
    display.drawPixel(cx - 26, cy - 18, SSD1306_WHITE);
    display.drawPixel(cx + 26, cy - 18, SSD1306_WHITE);
  }
}

void drawVictoryText(bool blinkOn) {
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(30, 54);
  display.print("SONIC WINS!");
  if (blinkOn) {
    display.drawLine(20, 62, 108, 62, SSD1306_WHITE);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("SSD1306 init failed. Check wiring and I2C address.");
    for (;;) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  for (int frame = 0; frame <= MORPH_FRAMES; frame++) {
    float t = frame / (float)MORPH_FRAMES;
    display.clearDisplay();
    drawMorphFace(t);
    drawVictoryText(t > TEXT_APPEAR_THRESHOLD && (frame % TEXT_BLINK_CYCLE_FRAMES < 2));
    display.display();
    delay(MORPH_FRAME_DELAY_MS);
  }

  for (int hold = 0; hold < HOLD_FRAMES; hold++) {
    float pulseAnimationValue = (hold % 8 < 4) ? 1.0f : 0.92f;
    display.clearDisplay();
    drawMorphFace(pulseAnimationValue);
    drawVictoryText(hold % 2 == 0);
    display.display();
    delay(HOLD_FRAME_DELAY_MS);
  }
}
