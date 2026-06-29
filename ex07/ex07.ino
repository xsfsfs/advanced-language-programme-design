#include <WiFi.h>
#include <WebServer.h>

// --- WiFi 设置 ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- 引脚与 PWM 设置 ---
const int LED_PIN = 2;       // 板载 LED 引脚 (或外接 LED 引脚)
const int freq = 5000;       // PWM 频率 5000Hz
const int resolution = 8;    // 分辨率 8位 (占空比范围: 0-255)

// 创建 WebServer 对象，监听 80 端口
WebServer server(80);

// --- 前端网页 HTML 与 JS ---
String getHTML() {
  // 使用 R"rawliteral(...)rawliteral" 可以方便地编写包含双引号的多行字符串
  return R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 Web 无极调光器</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #f4f4f9; }
    .slider-container { margin: 40px auto; width: 80%; max-width: 400px; }
    /* 美化滑动条 */
    input[type=range] { width: 100%; height: 15px; border-radius: 5px; background: #ddd; outline: none; }
    h1 { color: #333; }
    .value-display { font-size: 24px; font-weight: bold; color: #007BFF; margin-top: 20px; }
  </style>
</head>
<body>
  <h1>ESP32 无极调光器</h1>

  <div class="slider-container">
    <input type="range" min="0" max="255" value="0" id="pwmSlider" oninput="updateBrightness(this.value)">
  </div>

  <div class="value-display">当前亮度: <span id="pwmValue">0</span></div>

  <script>
    // JavaScript 函数：处理滑动条数值变化
    function updateBrightness(val) {
      // 1. 实时更新网页上的数字显示
      document.getElementById('pwmValue').innerText = val;

      // 2. 使用 fetch() 在后台向 ESP32 发送 GET 请求，不刷新网页
      // 请求格式类似： `http://192.168.x.x/setPWM?value=128`
      fetch(`/setPWM?value=${val}`);
    }
  </script>
</body>
</html>
)rawliteral";
}

// --- 路由处理函数 ---

// 当访问根目录 "/" 时，发送 HTML 网页
void handleRoot() {
  server.send(200, "text/html; charset=UTF-8", getHTML());
}

// 当接收到 "/setPWM" 请求时，解析数据并控制 LED
void handleSetPWM() {
  // 检查请求中是否包含名为 "value" 的参数
  if (server.hasArg("value")) {

    // 提取参数并转换为整数
    String pwmStr = server.arg("value");
    int pwmValue = pwmStr.toInt();

    // 安全起见，将数值限制在 0-255 之间
    pwmValue = constrain(pwmValue, 0, 255);

    // 将解析出的占空比写入 LED
    ledcWrite(LED_PIN, pwmValue);

    // 回复前端：操作成功
    server.send(200, "text/plain", "OK");

    // 在串口打印调试信息
    Serial.print("收到调光请求，当前占空比: ");
    Serial.println(pwmValue);
  } else {
    // 如果请求格式不对，返回 400 错误
    server.send(400, "text/plain", "Missing 'value' argument");
  }
}

void setup() {
  Serial.begin(115200);

  // 1. 初始化 PWM
  ledcAttach(LED_PIN, freq, resolution);
  ledcWrite(LED_PIN, 0); // 开机默认熄灭

  // 2. 连接 WiFi
  WiFi.begin(ssid, password);
  Serial.print("正在连接 WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi 连接成功!");
  Serial.print("请在浏览器中访问: http://");
  Serial.println(WiFi.localIP());

  // 3. 注册 Web 路由
  server.on("/", handleRoot);          // 绑定主页界面
  server.on("/setPWM", handleSetPWM);  // 绑定调光 API 接口

  // 4. 启动服务器
  server.begin();
}

void loop() {
  // 不断监听并处理客户端的请求
  server.handleClient();
}
