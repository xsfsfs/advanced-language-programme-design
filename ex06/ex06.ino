// --- 引脚定义 ---
// 请确保在面包板上，这两个引脚输出后串联了电阻再接LED正极，LED负极接地(GND)
const int ledPinA = 18;  // 灯 A 的引脚
const int ledPinB = 19;  // 灯 B 的引脚

// --- PWM 属性设置 ---
const int freq = 5000;       // 频率 5000Hz
const int resolution = 8;    // 分辨率 8位 (占空比范围: 0-255)

void setup() {
  Serial.begin(115200);
  delay(1000);

  // 初始化两个独立的 PWM 物理输出
  // 在新版 ESP32 Arduino 核心中，ledcAttach 会自动分配底层定时器通道
  ledcAttach(ledPinA, freq, resolution);
  ledcAttach(ledPinB, freq, resolution);

  Serial.println("交替渐变双闪灯效已启动！");
}

void loop() {
  // 阶段 1：灯 A 逐渐变亮 (0->255)，灯 B 逐渐变暗 (255->0)
  for(int dutyCycleA = 0; dutyCycleA <= 255; dutyCycleA++) {

    // 计算反相占空比
    int dutyCycleB = 255 - dutyCycleA;

    // 分别写入两个引脚
    ledcWrite(ledPinA, dutyCycleA);
    ledcWrite(ledPinB, dutyCycleB);

    // 延时控制渐变速度，数值越小交替越快
    delay(5);
  }

  // 阶段 2：灯 A 逐渐变暗 (255->0)，灯 B 逐渐变亮 (0->255)
  for(int dutyCycleA = 255; dutyCycleA >= 0; dutyCycleA--) {

    // 反相占空比逻辑依然适用
    int dutyCycleB = 255 - dutyCycleA;

    ledcWrite(ledPinA, dutyCycleA);
    ledcWrite(ledPinB, dutyCycleB);

    delay(5);
  }
}
