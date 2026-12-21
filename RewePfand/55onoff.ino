const uint8_t PinOnOff = 7;

//********************************************************************************************************************************
void keepon() {
  pinMode(PinOnOff, OUTPUT);
  digitalWrite(PinOnOff, HIGH);
}

//********************************************************************************************************************************
void turnoff() {
  digitalWrite(PinOnOff, LOW);
  // werden wir diesen Code je erreichen?
  delay(1000);
  pinMode(PinOnOff, INPUT);
}

//********************************************************************************************************************************
inline void notAusLoop() {
  static uint32_t ticker = 0;
  static uint16_t sekunden = 0;

  if (millis() - ticker >= 1000) {
    ticker = millis();
    sekunden++;

    // it all needs less than 60 seconds
    if (sekunden >= 60) {
      blinkfarbe = rot;
      turnoff();
    }
  }
}

//