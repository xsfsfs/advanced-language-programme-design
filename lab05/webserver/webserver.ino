#include <WiFi.h>
#include <WebServer.h>

// const char* ssid = "YOUR_WIFI_SSID";
// const char* password = "YOUR_WIFI_PASSWORD";

const char* ap_ssid = "ESP32-LAB108";
const char* ap_pass = "12345678"; // 至少8位

// --- 三通道 LED 引脚定义 ---
const int LED_PINS[3] = {18, 19, 21};  // R, G, B 三个 PWM 通道

// --- PWM 属性设置 ---
const int freq = 5000;       // 频率 5000Hz
const int resolution = 8;    // 分辨率 8位 (占空比范围: 0-255)

// 当前 PWM 亮度值（每个通道独立维护）
int currentPWM[3] = {0, 0, 0};

WebServer server(80);

int clampPWM(int v) {
  if (v < 0) return 0;
  if (v > 255) return 255;
  return v;
}

int clampChannel(int c) {
  if (c < 0) return 0;
  if (c > 2) return 2;
  return c;
}

String makePage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 三通道调光器</title>
  <style>
    * { margin: 0; padding: 0; box-sizing: border-box; }
    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto,
                   "Helvetica Neue", Arial, "PingFang SC", "Microsoft YaHei", sans-serif;
      min-height: 100vh;
      background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
      display: flex;
      align-items: center;
      justify-content: center;
      padding: 20px;
      color: #2d3748;
    }
    .card {
      background: #ffffff;
      border-radius: 20px;
      padding: 32px 28px;
      box-shadow: 0 20px 60px rgba(0, 0, 0, 0.25);
      max-width: 480px;
      width: 100%;
    }
    h1 {
      font-size: 24px;
      text-align: center;
      margin-bottom: 4px;
      letter-spacing: 0.5px;
    }
    .subtitle {
      text-align: center;
      color: #718096;
      font-size: 13px;
      margin-bottom: 22px;
    }
    .preview {
      background: #1a202c;
      border-radius: 14px;
      padding: 24px 16px;
      margin-bottom: 24px;
      text-align: center;
    }
    .bulb {
      width: 84px;
      height: 84px;
      border-radius: 50%;
      margin: 0 auto 12px;
      background: #2d3748;
      box-shadow: inset 0 4px 10px rgba(0,0,0,0.5);
      transition: background 0.15s, box-shadow 0.15s;
    }
    .rgb-value {
      color: #e2e8f0;
      font-family: 'Courier New', Courier, monospace;
      font-size: 14px;
      letter-spacing: 0.5px;
    }
    .channel {
      margin-bottom: 16px;
    }
    .ch-header {
      display: flex;
      align-items: center;
      margin-bottom: 8px;
    }
    .ch-dot {
      width: 12px;
      height: 12px;
      border-radius: 50%;
      margin-right: 8px;
      box-shadow: 0 0 8px currentColor;
    }
    .ch-name {
      flex: 1;
      font-size: 13px;
      font-weight: 600;
      color: #4a5568;
    }
    .ch-value {
      font-family: 'Courier New', Courier, monospace;
      font-size: 14px;
      font-weight: 700;
      color: #2d3748;
      min-width: 32px;
      text-align: right;
    }
    input[type=range] {
      -webkit-appearance: none;
      appearance: none;
      width: 100%;
      height: 8px;
      border-radius: 4px;
      outline: none;
      background: #e2e8f0;
    }
    input[type=range]::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 20px;
      height: 20px;
      border-radius: 50%;
      background: #fff;
      border: 3px solid #667eea;
      cursor: pointer;
      box-shadow: 0 2px 6px rgba(0,0,0,0.2);
    }
    input[type=range]::-moz-range-thumb {
      width: 20px;
      height: 20px;
      border-radius: 50%;
      background: #fff;
      border: 3px solid #667eea;
      cursor: pointer;
    }
    .slider-r { background: linear-gradient(to right, #fed7d7, #e53e3e); }
    .slider-g { background: linear-gradient(to right, #c6f6d5, #38a169); }
    .slider-b { background: linear-gradient(to right, #bee3f8, #3182ce); }
    .btn-row {
      display: flex;
      gap: 10px;
      margin-top: 18px;
    }
    .btn-off {
      flex: 1;
      padding: 11px 0;
      background: #edf2f7;
      color: #4a5568;
      border: none;
      border-radius: 10px;
      font-size: 14px;
      font-weight: 600;
      cursor: pointer;
      transition: background 0.2s, color 0.2s;
      font-family: inherit;
    }
    .btn-off:hover { background: #e2e8f0; color: #2d3748; }
    .footer {
      text-align: center;
      color: #a0aec0;
      font-size: 12px;
      margin-top: 18px;
      letter-spacing: 0.5px;
    }
  </style>
</head>
<body>
  <div class="card">
    <h1>ESP32 三通道调光器</h1>
    <div class="subtitle">第二部分：滑块控制 RGB LED 亮度</div>

    <div class="preview">
      <div class="bulb" id="bulb"></div>
      <div class="rgb-value" id="rgbValue">RGB(0, 0, 0)</div>
    </div>

    <div class="channel">
      <div class="ch-header">
        <span class="ch-dot" style="background:#e53e3e; color:#e53e3e"></span>
        <span class="ch-name">通道 1 · GPIO 18</span>
        <span class="ch-value" id="v0">0</span>
      </div>
      <input type="range" min="0" max="255" value="0" class="slider-r" id="s0" oninput="setChannel(0, this.value)">
    </div>

    <div class="channel">
      <div class="ch-header">
        <span class="ch-dot" style="background:#38a169; color:#38a169"></span>
        <span class="ch-name">通道 2 · GPIO 19</span>
        <span class="ch-value" id="v1">0</span>
      </div>
      <input type="range" min="0" max="255" value="0" class="slider-g" id="s1" oninput="setChannel(1, this.value)">
    </div>

    <div class="channel">
      <div class="ch-header">
        <span class="ch-dot" style="background:#3182ce; color:#3182ce"></span>
        <span class="ch-name">通道 3 · GPIO 21</span>
        <span class="ch-value" id="v2">0</span>
      </div>
      <input type="range" min="0" max="255" value="0" class="slider-b" id="s2" oninput="setChannel(2, this.value)">
    </div>

    <div class="btn-row">
      <button class="btn-off" onclick="setAll(0)">全部关闭</button>
      <button class="btn-off" onclick="setAll(255)">全部最亮</button>
    </div>

    <div class="footer">Powered by ESP32</div>
  </div>

  <script>
    function setChannel(ch, val) {
      val = parseInt(val) || 0;
      val = Math.max(0, Math.min(255, val));
      document.getElementById('v' + ch).innerText = val;
      updatePreview();
      fetch(`/setPWM?ch=${ch}&value=${val}`).catch(err => console.error('设置失败:', err));
    }
    function setAll(val) {
      val = parseInt(val) || 0;
      for (let i = 0; i < 3; i++) {
        document.getElementById('s' + i).value = val;
        document.getElementById('v' + i).innerText = val;
      }
      updatePreview();
      fetch(`/setAll?r=${val}&g=${val}&b=${val}`).catch(err => console.error('设置失败:', err));
    }
    function updatePreview() {
      const r = parseInt(document.getElementById('v0').innerText);
      const g = parseInt(document.getElementById('v1').innerText);
      const b = parseInt(document.getElementById('v2').innerText);
      const css = 'rgb(' + r + ',' + g + ',' + b + ')';
      const bulb = document.getElementById('bulb');
      if (r + g + b > 0) {
        bulb.style.background = 'radial-gradient(circle at 30% 30%, #ffffff, ' + css + ')';
        bulb.style.boxShadow = '0 0 20px ' + css + ', 0 0 50px ' + css;
      } else {
        bulb.style.background = '#2d3748';
        bulb.style.boxShadow = 'inset 0 4px 10px rgba(0,0,0,0.5)';
      }
      document.getElementById('rgbValue').innerText = 'RGB(' + r + ', ' + g + ', ' + b + ')';
    }
    // 加载时同步 ESP32 当前状态
    fetch('/getPWM').then(r => r.text()).then(text => {
      const parts = text.split(',');
      if (parts.length === 3) {
        for (let i = 0; i < 3; i++) {
          const v = parseInt(parts[i]) || 0;
          document.getElementById('s' + i).value = v;
          document.getElementById('v' + i).innerText = v;
        }
        updatePreview();
      }
    });
  </script>
</body>
</html>
)rawliteral";
  return html;
}

void handleRoot() {
  server.send(200, "text/html; charset=UTF-8", makePage());
}

// /setPWM?ch=N&value=NNN
void handleSetPWM() {
  if (server.hasArg("ch") && server.hasArg("value")) {
    int ch = server.arg("ch").toInt();
    int v  = server.arg("value").toInt();
    ch = clampChannel(ch);
    v  = clampPWM(v);
    currentPWM[ch] = v;
    ledcWrite(LED_PINS[ch], 255 - v);
    Serial.print("通道 "); Serial.print(ch);
    Serial.print(" (GPIO "); Serial.print(LED_PINS[ch]);
    Serial.print(") PWM = "); Serial.println(v);
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing 'ch' or 'value' argument");
  }
}

// /setAll?r=NN&g=NN&b=NN
void handleSetAll() {
  int r = server.hasArg("r") ? server.arg("r").toInt() : currentPWM[0];
  int g = server.hasArg("g") ? server.arg("g").toInt() : currentPWM[1];
  int b = server.hasArg("b") ? server.arg("b").toInt() : currentPWM[2];
  r = clampPWM(r); g = clampPWM(g); b = clampPWM(b);
  currentPWM[0] = r; currentPWM[1] = g; currentPWM[2] = b;
  ledcWrite(LED_PINS[0], 255 - r);
  ledcWrite(LED_PINS[1], 255 - g);
  ledcWrite(LED_PINS[2], 255 - b);
  Serial.print("批量设置: "); Serial.print(r);
  Serial.print(", "); Serial.print(g);
  Serial.print(", "); Serial.println(b);
  server.send(200, "text/plain", "OK");
}

// 返回 "r,g,b"
void handleGetPWM() {
  String s = String(currentPWM[0]) + "," + String(currentPWM[1]) + "," + String(currentPWM[2]);
  server.send(200, "text/plain", s);
}

void setup() {
  Serial.begin(115200);

  // 初始化三个 PWM 通道
  for (int i = 0; i < 3; i++) {
    ledcAttach(LED_PINS[i], freq, resolution);
    ledcWrite(LED_PINS[i], 255 - currentPWM[i]);
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_pass);

  Serial.println("AP已开启");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/setPWM", handleSetPWM);
  server.on("/setAll", handleSetAll);
  server.on("/getPWM", handleGetPWM);
  server.begin();
}

void loop() {
  server.handleClient();
}
