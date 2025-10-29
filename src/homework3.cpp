// ESP8266 RGB LED 控制
// by ChatGPT（GPT-5）
#include <Arduino.h>

const int RED_PIN = D2;
const int GREEN_PIN = D3;
const int BLUE_PIN = D4;

// 效果模式
enum Mode {
  STATIC = 0,
  STROBE = 1,  // 頻閃
  FADE = 2,    // 漸變
  BREATH = 3   // 呼吸
};

Mode currentMode = STATIC;
unsigned long lastUpdate = 0;
int fadeIndex = 0;
int breathValue = 0;
bool breathingUp = true;

// 顏色陣列 (R,G,B)
const int colorRGB[7][3] = {
  {255,   0,   0}, // 1 紅
  {0,   255,   0}, // 2 綠
  {0,     0, 255}, // 3 藍
  {255, 255,   0}, // 4 黃
  {0,   255, 255}, // 5 青
  {255,   0, 255}, // 6 紫
  {255, 255, 255}  // 7 白
};

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== ESP8266 RGB LED 控制 ===");
  Serial.println("顏色控制：輸入數字 1~7");
  Serial.println("效果控制：");
  Serial.println("s - 靜態顯示");
  Serial.println("f - 頻閃效果");
  Serial.println("g - 漸變效果");
  Serial.println("b - 呼吸效果");

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  analogWriteRange(255); // 設定 PWM 範圍
}

void setColor(int r, int g, int b) {
  // 若為共陽極 LED，反轉亮度值
  analogWrite(RED_PIN, 255 - r);
  analogWrite(GREEN_PIN, 255 - g);
  analogWrite(BLUE_PIN, 255 - b);
}

// 頻閃效果
void strobeEffect(int r, int g, int b) {
  unsigned long currentTime = millis();
  if (currentTime - lastUpdate >= 100) { // 每100ms切換一次
    static bool isOn = false;
    if (isOn) {
      setColor(0, 0, 0);
    } else {
      setColor(r, g, b);
    }
    isOn = !isOn;
    lastUpdate = currentTime;
  }
}

// 漸變效果
void fadeEffect() {
  unsigned long currentTime = millis();
  if (currentTime - lastUpdate >= 50) { // 每50ms更新一次
    int r = colorRGB[fadeIndex][0];
    int g = colorRGB[fadeIndex][1];
    int b = colorRGB[fadeIndex][2];
    setColor(r, g, b);
    
    fadeIndex = (fadeIndex + 1) % 7;
    lastUpdate = currentTime;
  }
}

// 呼吸效果
void breathEffect(int r, int g, int b) {
  unsigned long currentTime = millis();
  if (currentTime - lastUpdate >= 20) { // 每20ms更新一次
    if (breathingUp) {
      breathValue++;
      if (breathValue >= 255) {
        breathingUp = false;
      }
    } else {
      breathValue--;
      if (breathValue <= 0) {
        breathingUp = true;
      }
    }
    
    float ratio = breathValue / 255.0;
    setColor(r * ratio, g * ratio, b * ratio);
    lastUpdate = currentTime;
  }
}

void loop() {
  static int currentColor = 0;  // 當前選擇的顏色索引

  if (Serial.available()) {
    char input = Serial.read();
    
    if (input >= '1' && input <= '7') {
      currentColor = input - '1';
      Serial.printf("顏色 %d -> R:%d G:%d B:%d\n", 
        currentColor + 1, 
        colorRGB[currentColor][0],
        colorRGB[currentColor][1],
        colorRGB[currentColor][2]);
    } 
    else switch(input) {
      case 's': // 靜態顯示
        currentMode = STATIC;
        Serial.println("模式: 靜態顯示");
        break;
      case 'f': // 頻閃效果
        currentMode = STROBE;
        Serial.println("模式: 頻閃效果");
        break;
      case 'g': // 漸變效果
        currentMode = FADE;
        Serial.println("模式: 漸變效果");
        break;
      case 'b': // 呼吸效果
        currentMode = BREATH;
        Serial.println("模式: 呼吸效果");
        break;
      default:
        Serial.println("無效的輸入！");
        break;
    }
  }

  // 根據當前模式執行相應效果
  switch(currentMode) {
    case STATIC:
      setColor(colorRGB[currentColor][0],
              colorRGB[currentColor][1],
              colorRGB[currentColor][2]);
      break;
    case STROBE:
      strobeEffect(colorRGB[currentColor][0],
                  colorRGB[currentColor][1],
                  colorRGB[currentColor][2]);
      break;
    case FADE:
      fadeEffect();
      break;
    case BREATH:
      breathEffect(colorRGB[currentColor][0],
                  colorRGB[currentColor][1],
                  colorRGB[currentColor][2]);
      break;
  }
}
