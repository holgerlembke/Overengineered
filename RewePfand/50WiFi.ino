WiFiMulti wifiMulti;

//********************************************************************************************************************************
void setupWifi() {
  WiFi.mode(WIFI_AP);
  wifiMulti.addAP(privatedata_mySSID, privatedata_myWAP2);
}

//********************************************************************************************************************************
inline void loopWifiAccess() {
  // Wifi-Verbindung
  static uint32_t wifiticker = 0;
  const uint32_t connectTimeoutMs = 5000;
  enum wifics_t { connected,
                  waiting,
                  retry };
  static wifics_t wifistatus = retry;
  static int8_t waitdelay = 0;  // -127..128?

  //--------------------------
  if (millis() - wifiticker > 1000) {
    wifiticker = millis();
    switch (wifistatus) {
      case connected:
        {
          if (WiFi.status() != WL_CONNECTED) {
            waitdelay = random(20) + 20;
            wifistatus = waiting;
            blinkfarbe = rot;
          }
          break;
        }
      case waiting:
        {
          waitdelay--;
          if (waitdelay == 0) {
            wifistatus = retry;
          }
          break;
        }
      case retry:
        {
          if (wifiMulti.run(connectTimeoutMs) == WL_CONNECTED) {
            Serial.print("WiFi connected: ");
            Serial.println(WiFi.localIP());
            blinkfarbe = gruen;
          }
          wifistatus = connected;  // immer. connected prüft dann, ob es geklappt hat, ggf. neues wait
          break;
        }
    }
  }
}

//
