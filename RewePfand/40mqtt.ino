PubSubClient* mqttclient = NULL;
WiFiClient* espClient = NULL;

//********************************************************************************************************************************
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String topics = String(topic);
  String payloads = "";
  for (int i = 0; i < length; i++) {
    payloads += char(payload[i]);
  }

#ifdef debugmode
  Serial.print("T: ");
  Serial.print(topics);
  Serial.print(" P: ");
  Serial.print(payloads);
  Serial.println();
#endif

  if (topics.endsWith("/Flaschen")) {
    flaschen = payloads.toInt();
  } else  //
    if (topics.endsWith("/Taschen")) {
      taschen = payloads.toInt();
    } else  //
      if (topics.endsWith("/Datum")) {
        datum = payloads;
      }
}

//********************************************************************************************************************************
inline void setupmqtt() {
  if (espClient) {
    return;
  }
  espClient = new WiFiClient();
  mqttclient = new PubSubClient(*espClient);
  mqttclient->setBufferSize(2 * 1024);
  mqttclient->setCallback(mqttCallback);  // callback darf nicht in einer class sein

  IPAddress apip;
  if (apip.fromString(mqttserver)) {
    mqttclient->setServer(apip, 1883);
  } else {
    mqttclient->setServer(mqttserver.c_str(), 1883);
  }
}

//********************************************************************************************************************************
inline void deletemqtt() {
  if (espClient) {
    delete mqttclient;
    delete espClient;
    mqttclient = NULL;
    espClient = NULL;
  }
}

//********************************************************************************************************************************
inline void loopmqtt() {
  if (espClient) {
    if (mqttclient->connected()) {  // verbunden wifi+mqtt
      mqttclient->loop();
    } else {
      String clientId = "RewePfand" + String(random(0xffff), HEX);
      if (mqttclient->connect(clientId.c_str())) {
        mqttclient->subscribe(mqttTopic.c_str());
      }
    }
  }
}

//