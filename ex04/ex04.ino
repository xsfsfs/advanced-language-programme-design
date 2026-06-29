// --- 引脚定义 ---
#define TOUCH_PIN 4  // 触摸引脚 (T0)
#define LED_PIN 2    // 板载LED引脚

// --- 触摸阈值 ---
// 注意：请根据串口监视器实际测试的数值进行修改。通常在15~30之间。
#define THRESHOLD 20

// --- 状态变量 ---
bool ledState = false;       // 记录LED当前的亮灭状态 (false为灭, true为亮)
bool lastTouchState = false; // 记录上一次循环时的触摸状态，用于边缘检测

void setup() {
  Serial.begin(115200);
  delay(1000); // 等待串口稳定

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // 确保开机时LED是熄灭的

  Serial.println("自锁开关已启动，等待触摸...");
}

void loop() {
  // 1. 读取当前触摸传感器的值
  int touchValue = touchRead(TOUCH_PIN);

  // 2. 判断当前是否正在被触摸 (小于阈值代表被触摸)
  bool currentTouchState = (touchValue < THRESHOLD);

  // 3. 边缘检测逻辑 (核心)
  // 如果当前是"被触摸(true)"，且上一次是"未触摸(false)"，说明这是刚接触的瞬间！
  if (currentTouchState == true && lastTouchState == false) {

    // 4. 软件防抖 (Debounce)
    // 手指刚接触引脚时，容抗变化可能会有剧烈波动(抖动)。我们等待50毫秒让信号稳定。
    delay(50);

    // 再次确认50ms后是否依然处于触摸状态（过滤掉干扰脉冲）
    if (touchRead(TOUCH_PIN) < THRESHOLD) {

      // 5. 翻转状态并执行输出
      ledState = !ledState;              // 如果原来是true变false，false变true
      digitalWrite(LED_PIN, ledState);   // 将新状态写入LED

      // 串口打印当前状态
      Serial.print("检测到触摸！当前LED状态: ");
      Serial.println(ledState ? "ON (亮)" : "OFF (灭)");
    }
  }

  // 6. 更新状态，供下一次 loop() 循环进行对比
  lastTouchState = currentTouchState;

  // 稍微加一点延时，防止主循环跑得太快导致串口卡死
  delay(10);
}
