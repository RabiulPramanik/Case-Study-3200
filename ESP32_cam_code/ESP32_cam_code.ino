#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// ===========================
// 1. ওয়াইফাই কনফিগারেশন
// ===========================
const char* ssid = "MERCUSYS_C9E2";
const char* password = "81095674";

// ===========================
// 2. ROBOTIC UI (আপনার ডিজাইন অপরিবর্তিত)
// ===========================
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <title>MECHA CONTROLLER</title>
  <style>
    :root { --primary: #00f3ff; --danger: #ff0055; --bg: #050505; --panel: #141414; }
    body { font-family: sans-serif; background-color: var(--bg); color: var(--primary); text-align: center; margin: 0; padding: 5px; height: 100vh; display: flex; flex-direction: column; align-items: center; overflow: hidden; }
    h3 { margin: 5px 0; font-size: 12px; letter-spacing: 2px; color: #888; text-transform: uppercase; }
    #video-box { position: relative; width: 95%; max-width: 400px; height: 35vh; border: 1px solid var(--primary); box-shadow: 0 0 8px rgba(0, 243, 255, 0.3); margin-bottom: 5px; overflow: hidden; background: #000; border-radius: 4px; }
    img { width: 100%; height: 100%; object-fit: cover; }
    .dashboard { display: flex; flex-direction: row; justify-content: center; gap: 5px; width: 100%; height: 60vh; max-width: 600px; }
    .panel { flex: 1; background: var(--panel); border-radius: 8px; padding: 5px; display: flex; flex-direction: column; justify-content: center; }
    button { background: rgba(0, 243, 255, 0.05); border: 1px solid var(--primary); color: var(--primary); cursor: pointer; transition: 0.1s; border-radius: 6px; display: flex; align-items: center; justify-content: center; touch-action: manipulation; }
    button:active { background: var(--primary); color: #000; box-shadow: 0 0 10px var(--primary); }
    button:active svg { fill: #000; }
    svg { width: 20px; height: 20px; fill: var(--primary); pointer-events: none; }
    .btn-stop { border-color: var(--danger); } .btn-stop svg { fill: var(--danger); } .btn-stop:active { background: var(--danger); } .btn-stop:active svg { fill: #fff; }
    .dpad { display: grid; grid-template-columns: 1fr 1fr 1fr; grid-template-rows: 1fr 1fr 1fr; gap: 6px; height: 120px; margin-bottom: 5px; }
    .fwd { grid-column: 2; grid-row: 1; } .left { grid-column: 1; grid-row: 2; } .stop { grid-column: 2; grid-row: 2; } .right { grid-column: 3; grid-row: 2; } .back { grid-column: 2; grid-row: 3; }
    .speed-ctrl { display: flex; gap: 5px; height: 35px; } .speed-ctrl button { flex: 1; font-size: 10px; font-weight: bold;}
    .arm-row { display: flex; justify-content: space-between; align-items: center; margin-bottom: 5px; background: #1a1a1a; padding: 3px 5px; border-radius: 4px; }
    .label { font-size: 9px; width: 40px; text-align: left; color: #aaa; font-weight: bold;}
    .pair { display: flex; gap: 4px; flex: 1; } .pair button { flex: 1; height: 32px; } 
  </style>
</head>
<body>
  <div id="video-box"><img src="/stream" id="photo" alt="SYSTEM OFFLINE"></div>
  <div class="dashboard">
    <div class="panel">
      <h3>DRIVE</h3>
      <div class="dpad">
        <button class="fwd" onmousedown="s('FWD')" ontouchstart="s('FWD')" onmouseup="s('STOP')" ontouchend="s('STOP')"><svg viewBox="0 0 24 24"><path d="M12 4l-8 8h6v8h4v-8h6z"/></svg></button>
        <button class="left" onmousedown="s('LEFT')" ontouchstart="s('LEFT')" onmouseup="s('STOP')" ontouchend="s('STOP')"><svg viewBox="0 0 24 24"><path d="M4 12l8-8v6h8v4h-8v6z"/></svg></button>
        <button class="stop btn-stop" onclick="s('STOP')"><svg viewBox="0 0 24 24"><path d="M6 6h12v12H6z"/></svg></button>
        <button class="right" onmousedown="s('RIGHT')" ontouchstart="s('RIGHT')" onmouseup="s('STOP')" ontouchend="s('STOP')"><svg viewBox="0 0 24 24"><path d="M20 12l-8-8v6H4v4h8v6z"/></svg></button>
        <button class="back" onmousedown="s('BACK')" ontouchstart="s('BACK')" onmouseup="s('STOP')" ontouchend="s('STOP')"><svg viewBox="0 0 24 24"><path d="M12 20l-8-8h6V4h4v8h6z"/></svg></button>
      </div>
      <div class="speed-ctrl"><button onclick="s('SPD_DN')">SLOW</button>
      <button onclick="s('SPD_UP')">FIRST</button>
      </div>
    </div>
    <div class="panel">
      <h3>ROBOTIC ARM</h3>
      <div class="arm-row"><span class="label">BASE</span>
        <div class="pair">
          <button onmousedown="s('B_L')" ontouchstart="s('B_L')" onmouseup="s('A_STOP')" ontouchend="s('A_STOP')"><svg viewBox="0 0 24 24"><path d="M15.41 7.41L14 6l-6 6 6 6 1.41-1.41L10.83 12z"/></svg></button>
          <button onmousedown="s('B_R')" ontouchstart="s('B_R')" onmouseup="s('A_STOP')" ontouchend="s('A_STOP')"><svg viewBox="0 0 24 24"><path d="M10 6L8.59 7.41 13.17 12l-4.58 4.59L10 18l6-6z"/></svg></button>
        </div>
      </div>
      <div class="arm-row"><span class="label">SHLDR</span>
        <div class="pair">
          <button onmousedown="s('S_U')" ontouchstart="s('S_U')" onmouseup="s('A_STOP')" ontouchend="s('A_STOP')"><svg viewBox="0 0 24 24"><path d="M7.41 15.41L12 10.83l4.59 4.58L18 14l-6-6-6 6z"/></svg></button>
          <button onmousedown="s('S_D')" ontouchstart="s('S_D')" onmouseup="s('A_STOP')" ontouchend="s('A_STOP')"><svg viewBox="0 0 24 24"><path d="M7.41 8.59L12 13.17l4.59-4.58L18 10l-6 6-6-6z"/></svg></button>
        </div>
      </div>
      <div class="arm-row"><span class="label">ELBOW</span>
        <div class="pair">
          <button onmousedown="s('E_U')" ontouchstart="s('E_U')" onmouseup="s('A_STOP')" ontouchend="s('A_STOP')"><svg viewBox="0 0 24 24"><path d="M7.41 15.41L12 10.83l4.59 4.58L18 14l-6-6-6 6z"/></svg></button>
          <button onmousedown="s('E_D')" ontouchstart="s('E_D')" onmouseup="s('A_STOP')" ontouchend="s('A_STOP')"><svg viewBox="0 0 24 24"><path d="M7.41 8.59L12 13.17l4.59-4.58L18 10l-6 6-6-6z"/></svg></button>
        </div>
      </div>
      <div class="arm-row"><span class="label">GRIP</span>
        <div class="pair"><button onclick="s('G_OP')">{ }</button>
        <button onclick="s('G_CL')">><</button>
      </div>
    </div>
    </div>
  </div>
  <script>
    function s(c) {
      console.log("CMD: " + c);
      // ESP32 কে রিকোয়েস্ট পাঠানো
      fetch('/control?cmd=' + c); 
    }
    document.getElementById("photo").onerror = function() {
      setTimeout(() => { document.getElementById("photo").src = "/stream?t=" + Date.now(); }, 1000);
    };
  </script>
</body>
</html>
)rawliteral";

// ===========================
// 3. HANDLERS (Same as your code)
// ===========================

static esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t * fb = NULL;
  esp_err_t res = ESP_OK;
  char * part_buf[64];
  res = httpd_resp_set_type(req, "multipart/x-mixed-replace; boundary=frame");
  if(res != ESP_OK) return res;
  while(true){
    fb = esp_camera_fb_get();
    if (!fb) { res = ESP_FAIL; } 
    else {
      if(res == ESP_OK){
        size_t hlen = snprintf((char *)part_buf, 64, "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", fb->len);
        res = httpd_resp_send_chunk(req, (const char *)part_buf, hlen);
      }
      if(res == ESP_OK) res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);
      if(res == ESP_OK) res = httpd_resp_send_chunk(req, "\r\n--frame\r\n", 12);
    }
    if(fb){ esp_camera_fb_return(fb); fb = NULL; }
    if(res != ESP_OK) break;
  }
  return res;
}

// কমান্ড হ্যান্ডলার (এটি Serial পোর্টে কমান্ড পাঠাবে)
static esp_err_t cmd_handler(httpd_req_t *req){
  char* buf;
  size_t buf_len;
  char variable[32] = {0,};
  
  buf_len = httpd_req_get_url_query_len(req) + 1; 
  if (buf_len > 1) {
    buf = (char*)malloc(buf_len);
    if(!buf){ httpd_resp_send_500(req); return ESP_FAIL; }
    if (httpd_req_get_url_query_str(req, buf, buf_len) == ESP_OK) {
      if (httpd_query_key_value(buf, "cmd", variable, sizeof(variable)) == ESP_OK) {
        
        // [গুরুত্বপূর্ণ পরিবর্তন] 
        // কমান্ডটি Serial এর মাধ্যমে Arduino-তে পাঠানো হচ্ছে
        Serial.println(variable);
      }
    }
    free(buf);
  }
  httpd_resp_send(req, "OK", 2);
  return ESP_OK;
}

static esp_err_t index_handler(httpd_req_t *req){
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, index_html, HTTPD_RESP_USE_STRLEN);
}

void startCameraServer(){
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;
  
  httpd_uri_t index_uri = { .uri = "/", .method = HTTP_GET, .handler = index_handler, .user_ctx = NULL };
  httpd_uri_t stream_uri = { .uri = "/stream", .method = HTTP_GET, .handler = stream_handler, .user_ctx = NULL };
  httpd_uri_t cmd_uri = { .uri = "/control", .method = HTTP_GET, .handler = cmd_handler, .user_ctx = NULL };

  httpd_handle_t stream_httpd = NULL;
  if (httpd_start(&stream_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(stream_httpd, &index_uri);
    httpd_register_uri_handler(stream_httpd, &stream_uri);
    httpd_register_uri_handler(stream_httpd, &cmd_uri);
  }
}

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); 
  
  // [MODIFIED] স্পিড 9600 করা হলো Arduino SoftwareSerial এর জন্য
  Serial.begin(9600); 
  
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 5; config.pin_d1 = 18; config.pin_d2 = 19; config.pin_d3 = 21;
  config.pin_d4 = 36; config.pin_d5 = 39; config.pin_d6 = 34; config.pin_d7 = 35;
  config.pin_xclk = 0; config.pin_pclk = 22; config.pin_vsync = 25; config.pin_href = 23;
  config.pin_sscb_sda = 26; config.pin_sscb_scl = 27; config.pin_pwdn = 32; config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  
  if(psramFound()){ config.frame_size = FRAMESIZE_VGA; config.jpeg_quality = 10; config.fb_count = 2; } 
  else { config.frame_size = FRAMESIZE_QVGA; config.jpeg_quality = 12; config.fb_count = 1; }
  
  if (esp_camera_init(&config) != ESP_OK) return;
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  // কানেকশন পর্যন্ত অপেক্ষা
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
  }
  
  // আইপি এড্রেস প্রিন্ট করা
  Serial.println(""); 
  Serial.println(""); 
  Serial.print("http://"); 
  Serial.println(WiFi.localIP());
  Serial.println(""); 
  
  startCameraServer();
}

void loop() { delay(1000); }