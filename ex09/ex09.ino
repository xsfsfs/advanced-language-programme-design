#include <WiFi.h>
#include <WebServer.h>

// --- WiFi 设置 ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- 传感器设置 ---
const int TOUCH_PIN = 4;     // 触摸防区传感器引脚 (T0)

// 创建 WebServer 对象，监听 80 端口
WebServer server(80);

// --- 前端网页 HTML 与 JS (精美仪表盘版) ---
String getHTML() {
  return R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>ESP32 传感器仪表盘</title>
  <style>
    :root {
      --bg-dark: #0a0f18;
      --card-bg: rgba(20, 28, 43, 0.75);
      --accent-cyan: #00f0ff;
      --accent-red: #ff3c6a;
      --accent-green: #00ff88;
      --text-main: #ffffff;
      --text-sub: #7b8ea5;
    }
    
    body {
      margin: 0;
      font-family: 'Segoe UI', Roboto, Helvetica, sans-serif;
      background: var(--bg-dark);
      background-image: radial-gradient(circle at center, #152238 0%, #0a0f18 100%);
      color: var(--text-main);
      display: flex;
      justify-content: center;
      align-items: center;
      height: 100vh;
      overflow: hidden;
    }

    .dashboard {
      background: var(--card-bg);
      backdrop-filter: blur(16px);
      -webkit-backdrop-filter: blur(16px);
      border: 1px solid rgba(255, 255, 255, 0.08);
      border-radius: 24px;
      padding: 40px;
      width: 85%;
      max-width: 360px;
      text-align: center;
      box-shadow: 0 30px 60px rgba(0, 0, 0, 0.6);
      position: relative;
    }

    /* 顶部 Live 状态灯 */
    .header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 30px;
    }
    
    .title {
      font-size: 18px;
      font-weight: 600;
      color: var(--text-sub);
      letter-spacing: 1px;
      margin: 0;
    }

    .live-indicator {
      display: flex;
      align-items: center;
      font-size: 12px;
      color: var(--accent-green);
      font-weight: bold;
      letter-spacing: 1px;
    }

    .dot {
      width: 8px;
      height: 8px;
      background-color: var(--accent-green);
      border-radius: 50%;
      margin-right: 6px;
      box-shadow: 0 0 10px var(--accent-green);
      animation: pulse 1.5s infinite;
    }

    @keyframes pulse {
      0% { transform: scale(0.95); opacity: 0.5; box-shadow: 0 0 0 0 rgba(0, 255, 136, 0.7); }
      70% { transform: scale(1.1); opacity: 1; box-shadow: 0 0 0 6px rgba(0, 255, 136, 0); }
      100% { transform: scale(0.95); opacity: 0.5; box-shadow: 0 0 0 0 rgba(0, 255, 136, 0); }
    }

    /* SVG 环形仪表盘 */
    .gauge-container {
      position: relative;
      width: 220px;
      height: 220px;
      margin: 0 auto;
    }

    svg {
      transform: rotate(-90deg);
      width: 100%;
      height: 100%;
    }

    .gauge-bg {
      fill: none;
      stroke: rgba(255, 255, 255, 0.05);
      stroke-width: 15;
    }

    .gauge-progress {
      fill: none;
      stroke: var(--accent-cyan);
      stroke-width: 15;
      stroke-linecap: round;
      /* 这里的 565 是圆的周长 (2 * pi * r) 约等于 565 */
      stroke-dasharray: 565;
      stroke-dashoffset: 565; 
      transition: stroke-dashoffset 0.3s cubic-bezier(0.4, 0, 0.2, 1), stroke 0.3s ease;
      filter: drop-shadow(0 0 8px var(--accent-cyan));
    }

    /* 内部数字显示 */
    .gauge-data {
      position: absolute;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      display: flex;
      flex-direction: column;
      align-items: center;
    }

    .value {
      font-size: 64px;
      font-weight: 800;
      color: #fff;
      font-family: 'Courier New', monospace;
      line-height: 1;
      text-shadow: 0 0 20px rgba(255, 255, 255, 0.3);
      transition: color 0.3s ease;
    }

    .unit {
      font-size: 14px;
      color: var(--text-sub);
      margin-top: 5px;
      text-transform: uppercase;
      letter-spacing: 2px;
    }

    .tips {
      margin-top: 35px;
      color: var(--text-sub);
      font-size: 13px;
      line-height: 1.5;
    }
  </style>
</head>
<body>

  <div class="dashboard">
    <div class="header">
      <h2 class="title">T0 SENSOR</h2>
      <div class="live-indicator"><div class="dot"></div> LIVE</div>
    </div>
    
    <div class="gauge-container">
      <svg viewBox="0 0 200 200">
        <circle class="gauge-bg" cx="100" cy="100" r="90"></circle>
        <circle class="gauge-progress" id="progressRing" cx="100" cy="100" r="90"></circle>
      </svg>
      
      <div class="gauge-data">
        <div class="value" id="sensorValue">--</div>
        <div class="unit">Capacity</div>
      </div>
    </div>
    
    <div class="tips">手指越靠近传感器引脚<br>环形仪表盘能量越高</div>
  </div>

  <script>
    const sensorValueEl = document.getElementById('sensorValue');
    const progressRing = document.getElementById('progressRing');
    
    // r=90 的圆，周长 C = 2 * PI * 90 ≈ 565.48
    const circumference = 565.48;

    setInterval(() => {
      fetch('/getSensorData')
        .then(response => response.text())
        .then(data => {
          const rawValue = parseInt(data);
          
          if (!isNaN(rawValue)) {
            // 1. 更新文字显示
            sensorValueEl.innerText = rawValue;

            // ================== 【已标定】 ==================
            const TOUCH_MAX = 1500; // 没摸时的基准值（圆环为空）
            const TOUCH_MIN = 0;    // 摸紧时的最低值（圆环为满）
            // ===============================================

            // 2. 数据可视化转换逻辑 (自适应映射)
            let percentage = 0;
            if (rawValue <= TOUCH_MIN) {
              percentage = 100;
            } else if (rawValue >= TOUCH_MAX) {
              percentage = 0;
            } else {
              // 此时底层的数学公式相当于：100 - (rawValue / 10)
              percentage = 100 - ((rawValue - TOUCH_MIN) / (TOUCH_MAX - TOUCH_MIN) * 100);
            }

            // 3. 计算并设置 SVG 环形进度条的偏移量
            const offset = circumference - (percentage / 100) * circumference;
            progressRing.style.strokeDashoffset = offset;

            // 4. 动态颜色反馈 (当能量超过 70% 触发红色警示)
            if (percentage > 70) {
              progressRing.style.stroke = 'var(--accent-red)';
              progressRing.style.filter = 'drop-shadow(0 0 10px var(--accent-red))';
              sensorValueEl.style.color = 'var(--accent-red)';
            } else {
              progressRing.style.stroke = 'var(--accent-cyan)';
              progressRing.style.filter = 'drop-shadow(0 0 10px var(--accent-cyan))';
              sensorValueEl.style.color = '#fff';
            }
          }
        })
        .catch(err => console.error("数据拉取失败: ", err));
    }, 300); // 300ms 刷新
  </script>

</body>
</html>
)rawliteral";
}

// --- 路由处理函数 ---
void handleRoot() {
  server.send(200, "text/html; charset=UTF-8", getHTML());
}

void handleGetSensorData() {
  int touchValue = touchRead(TOUCH_PIN);
  server.send(200, "text/plain", String(touchValue));
}

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);
  Serial.print("正在连接 WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi 连接成功!");
  Serial.print("请访问: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/getSensorData", handleGetSensorData);
  server.begin();
}

void loop() {
  server.handleClient();
}
