#include <WiFi.h>
#include <WebServer.h>

// --- WiFi 设置 ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- 引脚设置 ---
const int LED_PIN = 2;       // 板载报警指示灯
const int TOUCH_PIN = 4;     // 触摸防区传感器 (T0)
const int TOUCH_THRESHOLD = 20; // 触摸触发阈值，请根据实际情况微调

// 创建 WebServer 对象，监听 80 端口
WebServer server(80);

// --- 全局状态变量 (状态机核心) ---
bool isArmed = false;     // 系统是否已布防 (默认未布防)
bool isAlarming = false;  // 是否正在处于报警触发状态 (默认安全)

// --- LED 闪烁控制变量 (非阻塞延时) ---
unsigned long previousMillis = 0;
const long blinkInterval = 100; // 报警时 LED 闪烁的间隔(毫秒)
bool ledState = LOW;

// --- 前端网页 HTML (专业精美版) ---
String getHTML() {
  // 定义UI状态变量
  String stateClass = "disarmed";
  String statusTitle = "系统未布防";
  String statusDesc = "所有传感器已休眠，环境安全";
  String icon = "💤";

  if (isAlarming) {
    stateClass = "alarming";
    statusTitle = "🚨 警报触发 🚨";
    statusDesc = "检测到防区异常入侵，请立即处理！";
    icon = "🚨";
  } else if (isArmed) {
    stateClass = "armed";
    statusTitle = "监控中";
    statusDesc = "系统已布防，雷达与触摸传感器已激活";
    icon = "🛡️";
  }

  // 现代专业 UI 模板 (HTML + CSS)
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>智能安防控制中心</title>
  <style>
    :root {
      --bg-color: #0f172a;
      --card-bg: rgba(30, 41, 59, 0.7);
      --text-main: #f8fafc;
      --text-sub: #94a3b8;
      --color-green: #10b981;
      --color-red: #ef4444;
      --color-gray: #64748b;
    }
    
    body {
      margin: 0;
      padding: 0;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
      background: var(--bg-color);
      background-image: radial-gradient(circle at top right, #1e293b 0%, #0f172a 100%);
      color: var(--text-main);
      display: flex;
      justify-content: center;
      align-items: center;
      min-height: 100vh;
    }

    /* 毛玻璃卡片设计 */
    .dashboard {
      background: var(--card-bg);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.1);
      border-radius: 24px;
      padding: 40px 30px;
      width: 85%;
      max-width: 400px;
      text-align: center;
      box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.5);
    }

    .title {
      font-size: 20px;
      font-weight: 600;
      margin-bottom: 40px;
      color: var(--text-sub);
      letter-spacing: 2px;
    }

    /* 状态指示器圆环 */
    .indicator-wrapper {
      position: relative;
      width: 140px;
      height: 140px;
      margin: 0 auto 30px;
      display: flex;
      justify-content: center;
      align-items: center;
      border-radius: 50%;
      background: rgba(15, 23, 42, 0.5);
    }

    .icon {
      font-size: 60px;
      z-index: 10;
    }

    .ring {
      position: absolute;
      top: 0; left: 0; right: 0; bottom: 0;
      border-radius: 50%;
      border: 4px solid transparent;
      box-sizing: border-box;
    }

    /* 状态动画逻辑 */
    .disarmed .ring { border-color: var(--color-gray); opacity: 0.5; }
    
    .armed .ring { 
      border-color: var(--color-green); 
      animation: breathe 3s ease-in-out infinite;
      box-shadow: 0 0 20px rgba(16, 185, 129, 0.4);
    }
    
    .alarming .ring { 
      border-color: var(--color-red); 
      animation: strobe 0.6s ease-in-out infinite;
      box-shadow: 0 0 30px rgba(239, 68, 68, 0.8);
    }

    @keyframes breathe {
      0%, 100% { transform: scale(1); opacity: 0.8; }
      50% { transform: scale(1.1); opacity: 0.3; }
    }
    @keyframes strobe {
      0%, 100% { transform: scale(1); opacity: 1; }
      50% { transform: scale(1.15); opacity: 0.1; }
    }

    .status-title { font-size: 28px; font-weight: bold; margin-bottom: 10px; }
    .status-desc { font-size: 14px; color: var(--text-sub); margin-bottom: 40px; line-height: 1.5; }

    /* 现代按钮设计 */
    .btn-group { display: flex; gap: 15px; justify-content: center; }
    .btn {
      flex: 1;
      padding: 16px 0;
      border-radius: 14px;
      border: none;
      font-size: 16px;
      font-weight: bold;
      cursor: pointer;
      color: white;
      transition: all 0.2s;
      text-decoration: none;
    }
    
    .btn:active { transform: scale(0.95); }
    
    .btn-arm {
      background: linear-gradient(135deg, #10b981 0%, #059669 100%);
      box-shadow: 0 4px 15px rgba(16, 185, 129, 0.3);
    }
    
    .btn-disarm {
      background: linear-gradient(135deg, #ef4444 0%, #dc2626 100%);
      box-shadow: 0 4px 15px rgba(239, 68, 68, 0.3);
    }

    /* 针对不同状态改变标题颜色 */
    .armed .status-title { color: var(--color-green); }
    .alarming .status-title { color: var(--color-red); animation: shake 0.5s infinite; }
    .disarmed .status-title { color: var(--color-gray); }

    @keyframes shake {
      0% { transform: translateX(0); }
      25% { transform: translateX(-5px); }
      50% { transform: translateX(5px); }
      75% { transform: translateX(-5px); }
      100% { transform: translateX(0); }
    }
  </style>
</head>
<body>

  <div class="dashboard )rawliteral" + stateClass + R"rawliteral(">
    <div class="title">IoT SECURITY CENTER</div>
    
    <div class="indicator-wrapper">
      <div class="ring"></div>
      <div class="icon">)rawliteral" + icon + R"rawliteral(</div>
    </div>

    <div class="status-title">)rawliteral" + statusTitle + R"rawliteral(</div>
    <div class="status-desc">)rawliteral" + statusDesc + R"rawliteral(</div>

    <div class="btn-group">
      <a href="/arm" class="btn btn-arm" style="flex: 1; display: block;">布防</a>
      <a href="/disarm" class="btn btn-disarm" style="flex: 1; display: block;">撤防</a>
    </div>
  </div>

</body>
</html>
)rawliteral";

  return html;
}

// --- 路由处理函数 ---

void handleRoot() {
  server.send(200, "text/html; charset=UTF-8", getHTML());
}

void handleArm() {
  isArmed = true;       // 进入布防状态
  isAlarming = false;   // 确保初始报警状态为假
  Serial.println("系统已布防！防区开启。");
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleDisarm() {
  isArmed = false;      // 退出布防状态
  isAlarming = false;   // 解除报警锁定
  digitalWrite(LED_PIN, LOW); // 强制熄灭 LED
  Serial.println("系统已撤防！报警已解除。");
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(ssid, password);
  Serial.print("正在连接 WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi 连接成功!");
  Serial.print("请在浏览器中访问安防面板: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/arm", handleArm);
  server.on("/disarm", handleDisarm);
  server.begin();
}

void loop() {
  server.handleClient();

  if (isArmed == true && isAlarming == false) {
    if (touchRead(TOUCH_PIN) < TOUCH_THRESHOLD) {
      isAlarming = true; 
      Serial.println("🚨 警报！检测到非法入侵！ 🚨");
    }
  }

  if (isAlarming == true) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= blinkInterval) {
      previousMillis = currentMillis;  
      ledState = !ledState;            
      digitalWrite(LED_PIN, ledState);
    }
  }
}
