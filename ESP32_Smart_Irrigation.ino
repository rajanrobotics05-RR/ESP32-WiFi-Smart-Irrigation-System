
#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// GPIO pins
const int SOIL_PIN = 34;
const int RELAY_PIN = 26;

// Relay configuration
// Most relay modules are active LOW.
// Change this if your module is active HIGH.
const bool RELAY_ACTIVE_LOW = true;

// Soil calibration examples
// Adjust after testing your own sensor.
const int DRY_THRESHOLD = 2800;
const int WET_THRESHOLD = 1800;
const bool WET_IS_LOWER = true;

// Pump safety limit
const unsigned long MAX_PUMP_TIME = 10000;

WebServer server(80);

int soilValue = 0;
String soilStatus = "Checking";

bool autoMode = true;
bool pumpOn = false;
bool sensorValid = false;

unsigned long pumpStartTime = 0;
unsigned long lastReadTime = 0;

const unsigned long READ_INTERVAL = 1000;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Smart Irrigation</title>
<style>
body {
  font-family: Arial, sans-serif;
  background: #eef3f8;
  text-align: center;
  padding: 15px;
}
.card {
  max-width: 430px;
  margin: auto;
  background: white;
  padding: 22px;
  border-radius: 16px;
  box-shadow: 0 3px 14px #0002;
}
h2 { color: #173765; }
.value {
  font-size: 40px;
  font-weight: bold;
  color: #0878bd;
  margin: 14px;
}
.status {
  font-size: 23px;
  font-weight: bold;
  margin: 15px;
}
button {
  border: none;
  padding: 13px 18px;
  margin: 6px;
  border-radius: 8px;
  color: white;
  background: #0878bd;
  font-size: 15px;
}
.stop { background: #d62828; }
.green { background: #218838; }
.small { color: #666; font-size: 13px; }
.bar {
  height: 14px;
  background: #ddd;
  border-radius: 10px;
  overflow: hidden;
}
#level {
  height: 14px;
  width: 0%;
  background: #218838;
}
</style>
</head>
<body>
<div class="card">
  <h2>Rajan Robotics</h2>
  <h3>Smart Irrigation System</h3>
  <hr>

  <p>Soil Sensor Reading</p>
  <div class="value" id="reading">----</div>

  <div class="bar">
    <div id="level"></div>
  </div>

  <div id="soil" class="status">Connecting...</div>
  <hr>

  <p>Operating Mode: <b id="mode">--</b></p>
  <button onclick="setMode('auto')">AUTO MODE</button>
  <button onclick="setMode('manual')">MANUAL MODE</button>

  <hr>
  <p>Pump Status: <b id="pump">--</b></p>
  <button class="green" onclick="setPump('on')">PUMP ON</button>
  <button class="stop" onclick="setPump('off')">PUMP OFF</button>

  <p id="message" class="small"></p>
  <p class="small">Local ESP32 Wi-Fi Dashboard</p>
  <p class="small">No Internet Required</p>
</div>

<script>
async function updateData() {
  try {
    const response = await fetch('/data');
    const data = await response.json();

    document.getElementById('reading').textContent =
      data.value;

    document.getElementById('soil').textContent =
      data.soil;

    document.getElementById('soil').style.color =
      data.valid ? '#0878bd' : 'red';

    document.getElementById('mode').textContent =
      data.mode;

    document.getElementById('pump').textContent =
      data.pump ? 'RUNNING' : 'OFF';

    document.getElementById('level').style.width =
      (data.value / 4095 * 100) + '%';

    document.getElementById('message').textContent =
      data.message;

  } catch (error) {
    document.getElementById('message').textContent =
      'Connection lost';
  }
}

async function setMode(mode) {
  await fetch('/mode?value=' + mode);
  updateData();
}

async function setPump(state) {
  const response = await fetch('/pump?value=' + state);
  const data = await response.json();

  document.getElementById('message').textContent =
    data.message;

  updateData();
}

setInterval(updateData, 1000);
updateData();
</script>
</body>
</html>
)rawliteral";

void setPump(bool state) {
  pumpOn = state;

  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, state ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  }

  if (state) {
    pumpStartTime = millis();
    Serial.println("Pump ON");
  } else {
    Serial.println("Pump OFF");
  }
}

int readSoilSensor() {
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(SOIL_PIN);
    delay(5);
  }

  return total / 10;
}

void updateSoilStatus() {
  soilValue = readSoilSensor();

  if (WET_IS_LOWER) {
    if (soilValue >= DRY_THRESHOLD) {
      soilStatus = "DRY";
    } else if (soilValue <= WET_THRESHOLD) {
      soilStatus = "WET";
    } else {
      soilStatus = "MOIST";
    }
  } else {
    if (soilValue <= DRY_THRESHOLD) {
      soilStatus = "DRY";
    } else if (soilValue >= WET_THRESHOLD) {
      soilStatus = "WET";
    } else {
      soilStatus = "MOIST";
    }
  }

  sensorValid = true;

  Serial.print("Soil ADC: ");
  Serial.print(soilValue);
  Serial.print(" | Status: ");
  Serial.println(soilStatus);
}

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleData() {
  String message = "";

  if (!sensorValid) {
    message = "Sensor reading unavailable";
  } else if (pumpOn) {
    message = "Water pump is running";
  } else if (soilStatus == "DRY" && autoMode) {
    message = "Dry soil - waiting for next watering cycle";
  } else {
    message = "System operating normally";
  }

  String json = "{";
  json += "\"value\":" + String(soilValue) + ",";
  json += "\"soil\":\"" + soilStatus + "\",";
  json += "\"valid\":";
  json += sensorValid ? "true" : "false";
  json += ",\"mode\":\"";
  json += autoMode ? "AUTO" : "MANUAL";
  json += "\",\"pump\":";
  json += pumpOn ? "true" : "false";
  json += ",\"message\":\"" + message + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

void handleMode() {
  if (!server.hasArg("value")) {
    server.send(400, "text/plain", "Missing mode");
    return;
  }

  String mode = server.arg("value");

  if (mode == "auto") {
    autoMode = true;
    setPump(false);
    server.send(200, "text/plain", "Auto mode enabled");
  } else if (mode == "manual") {
    autoMode = false;
    setPump(false);
    server.send(200, "text/plain", "Manual mode enabled");
  } else {
    server.send(400, "text/plain", "Invalid mode");
  }
}

void handlePump() {
  if (!server.hasArg("value")) {
    server.send(400, "application/json",
                "{\"message\":\"Missing pump command\"}");
    return;
  }

  String command = server.arg("value");
  String message;

  if (autoMode) {
    message = "Select MANUAL mode before manual pump control";
  } else if (command == "on") {
    setPump(true);
    message = "Manual pump activated";
  } else if (command == "off") {
    setPump(false);
    message = "Pump stopped";
  } else {
    server.send(400, "application/json",
                "{\"message\":\"Invalid command\"}");
    return;
  }

  server.send(200, "application/json",
              "{\"message\":\"" + message + "\"}");
}

void setup() {
  Serial.begin(115200);

  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Ensure pump starts OFF
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    digitalWrite(RELAY_PIN, LOW);
  }

  analogReadResolution(12);
  analogSetPinAttenuation(SOIL_PIN, ADC_11db);

  updateSoilStatus();

  WiFi.softAP(ssid, password);

  Serial.println("\nSmart Irrigation Started");
  Serial.print("Wi-Fi IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/mode", handleMode);
  server.on("/pump", handlePump);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();

  if (millis() - lastReadTime >= READ_INTERVAL) {
    lastReadTime = millis();
    updateSoilStatus();
  }

  // Automatic irrigation
  if (autoMode && sensorValid && !pumpOn &&
      soilStatus == "DRY") {
    setPump(true);
  }

  // Stop watering when soil becomes wet
  if (autoMode && pumpOn && soilStatus == "WET") {
    setPump(false);
  }

  // Safety timeout in both operating modes
  if (pumpOn &&
      millis() - pumpStartTime >= MAX_PUMP_TIME) {
    setPump(false);
    Serial.println("Pump stopped: 10-second safety limit");
  }
}
