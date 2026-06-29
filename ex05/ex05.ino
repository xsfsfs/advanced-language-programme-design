// --- 引脚定义 ---
#define TOUCH_PIN 4      // 触摸引脚 (T0)
#define LED_PIN 2        // 板载LED引脚

// --- PWM 属性设置 ---
const int freq = 5000;       // 频率 5000Hz
const int resolution = 8;    // 分辨率 8位 (0-255)

// --- 触摸与档位变量 ---
#define TOUCH_THRESHOLD 20   // 触摸阈值，根据实际情况微调
bool lastTouchState = false; // 记录上一次的触摸状态（用于边缘检测）
int speedMode = 1;           // 速度档位：1档(慢)、2档(中)、3档(快)

// --- 呼吸灯控制变量 ---
int dutyCycle = 0;           // 当前占空比 (0-255)
bool breathingUp = true;     // 呼吸方向：true为逐渐变亮，false为逐渐变暗
int breathDelay = 15;        // 默认1档对应的延时时间 (单位:毫秒)

void setup() {
  Serial.begin(115200);
  delay(1000);

  // 初始化 ESP32 新版 PWM 配置
  ledcAttach(LED_PIN, freq, resolution);

  Serial.println("多档位触摸调速呼吸灯已启动！当前档位：1档（慢速）");
}

void loop() {
  // ==================== 核心部分 1：触摸检测与档位切换 ====================
  int touchValue = touchRead(TOUCH_PIN);
  bool currentTouchState = (touchValue < TOUCH_THRESHOLD);

  // 边缘检测：只有在"刚摸到"的瞬间才触发档位切换
  if (currentTouchState == true && lastTouchState == false) {
    delay(50); // 软件防抖
    if (touchRead(TOUCH_PIN) < TOUCH_THRESHOLD) {

      // 档位循环切换：1 -> 2 -> 3 -> 1
      speedMode++;
      if (speedMode > 3) {
        speedMode = 1;
      }

      // 根据档位更新呼吸灯的延时时间（延时越小，呼吸越快）
      if (speedMode == 1) breathDelay = 15; // 慢速档
      else if (speedMode == 2) breathDelay = 8;  // 中速档
      else if (speedMode == 3) breathDelay = 3;  // 快速档

      Serial.print("检测到触摸！切换至档位: ");
      Serial.print(speedMode);
      Serial.print(" | 呼吸延时: ");
      Serial.print(breathDelay);
      Serial.println("ms");
    }
  }
  // 更新触摸状态供下一次循环比对
  lastTouchState = currentTouchState;


  // ==================== 核心部分 2：非阻塞式呼吸灯逻辑 ====================
  // 注意：不能像实验3那样使用 long-running 的 for 循环，否则在呼吸过程中程序会漏掉触摸事件。
  // 我们让 loop() 每执行一次，占空比只改变 1 级。

  ledcWrite(LED_PIN, dutyCycle); // 写入当前亮度

  if (breathingUp) {
    dutyCycle++; // 逐渐变亮
    if (dutyCycle >= 255) {
      breathingUp = false; // 达到最亮，开始变暗
    }
  } else {
    dutyCycle--; // 逐渐变暗
    if (dutyCycle <= 0) {
      breathingUp = true;  // 达到最暗，开始变亮
    }
  }

  // 这里的延时决定了单步变化的快慢，受 speedMode 控制
  delay(breathDelay);
}
