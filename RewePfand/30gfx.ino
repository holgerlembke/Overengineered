//********************************************************************************************************************************
// ESP32S3 CS(SS)=10,SCL(SCK)=12,SDA(MOSI)=11,BUSY=3,RES(RST)=46,DC=9
const uint8_t CS_PIN = 10;
const uint8_t BUSY_PIN = 4;
const uint8_t RES_PIN = 5;
const uint8_t DC_PIN = 9;
const uint8_t SCL_PIN = 12;  // internal
const uint8_t SDA_PIN = 11;  // internal


// GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!
//  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!
//   GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!
//    GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!  GxEPD2!!

//********************************************************************************************************************************
void displaypage() {
  // Erneuter Aufruf? Abweisen.
  if (display) {
    return;
  }

  blinkfarbe = blau;

  //SPI.begin(SCL_PIN, -1, SDA_PIN, CS_PIN);

  display = new GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT>(
    GxEPD2_420_GDEY042T81(/*CS=5*/ CS_PIN, /*DC=*/DC_PIN, /*RES=*/RES_PIN, /*BUSY=*/BUSY_PIN));  // 400x300, SSD1683

  display->init(115200);
  displayPage();
  // signal
  blinkfarbe = weiss;
}


//********************************************************************************************************************************
void displayPage() {
  display->fillScreen(0xff);
  // display->setRotation(1);

  const int16_t xofstxt = 210;
  const int16_t xofst = (taschen > 9) ? -20 : 0;
  const int16_t xofsf = (flaschen > 9) ? -20 : 0;
  // Reihenfolge tauschen. Hält den Lieferservice aktiv.
  const uint8_t r = random(0, 10);  // 0..9
  const int16_t topt = (r >= 5) ? 0 : 150;
  const int16_t topf = (topt == 0) ? 150 : 0;

  display->setTextColor(GxEPD_BLACK);

  display->setFont(&FreeSans24pt7b);
  display->setTextSize(3);
  display->setCursor(xofstxt + xofst, topt + 130);
  display->print(taschen);
  display->setCursor(xofstxt + xofsf, topf + 130);
  display->print(flaschen);

  display->setFont(&FreeSans12pt7b);
  display->setRotation(1);
  display->setTextSize(1);
  display->setCursor(0,16);
  display->print(datum);

  display->setRotation(0);
  GIFDisplay* gifdisplay = new GIFDisplay(display);
  gifdisplay->ShowGif(staticfiles.files[0], 90 + xofst, topt);
  gifdisplay->ShowGif(staticfiles.files[1], 120 + xofsf, topf);
  delete gifdisplay;

  display->display();
  display->powerOff();
  display->hibernate();
}

//