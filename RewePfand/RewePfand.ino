/*

    Plattform:
       esp32 zero s3 4+2

        usb cdc on boot: enabled
        flash size: 4 mb
        partition scheme: default 1.2 app, 1.5 fatfs
        psram: QSPI (2mb)

                        USB 
                  5v          gpio43
     gnd         gnd          gpio44
     3v3         3v3          gpio13
              gpio01          gpio12  scl
              gpio02          gpio11  sda
              gpio03 jag      gpio10  cs
     busy     gpio04          gpio09  dc
     reset    gpio05          gpio08
              gpio05          gpio07

    Display:
      https://raw.githubusercontent.com/WeActStudio/WeActStudio.EpaperModule/refs/heads/master/Example/EpaperModuleTest_Arduino_ESP32S3/EpaperModuleTest_Arduino_ESP32S3.ino
*/

// base class GxEPD2_GFX can be used to pass references or pointers to the display instance as parameter, uses ~1.2k more code
// enable or disable GxEPD2_GFX base class
// What?
#define ENABLE_GxEPD2_GFX 0

// Add some stuff during development. Turn off for deployment!
#define debugmode

#include <esp_chip_info.h>         //
#include <esp_sntp.h>              //
/**/                               //
#include <WiFi.h>                  //
#include <WiFiMulti.h>             //
#include <HTTPClient.h>            //
/**/                               //
#include <GxEPD2_BW.h>             // https://github.com/ZinggJM/GxEPD2
#include <Fonts/FreeSans24pt7b.h>  // .. in libraries\Adafruit_GFX_Library\Fonts
#include <Fonts/FreeSans12pt7b.h>  // .. in libraries\Adafruit_GFX_Library\Fonts
/**/                               //
#include <Wire.h>                  //
/**/                               //
#include <PubSubClient.h>          // https://github.com/knolleary/pubsubclient
/**/                               //
#include <privatedata.h>           // https://github.com/holgerlembke/privatedata has all the privatedata_ stuff
/**/                               //
#include <FS.h>                    // File System Support
#include <FFat.h>                  // +

const String webserver4statics = String("http://") + privatedata_webserverdomain + "/Rewe/Pfand/";

// GIFs müssen uninterlaced/non-interlaced sein
// drei Grpßen vorhanden: 100, 150 u. 300 hoch
struct staticfiles_t {
  const String urls[2] = {
    webserver4statics + "taschezu150.gif",
    webserver4statics + "doseflascheui150.gif"
  };
  const String files[2] = {  //
    "/tasche.gif",           //
    "/doseflasche.gif"
  };
} staticfiles;

const String mqttserver = privatedata_mqttserver;
const String mqttTopic = "Rewe/Pfand/#";

int16_t flaschen = -1;
int16_t taschen = -1;
String datum = "";

// Werden wir das vollständig umsetzen? oderbeim alten konzept bleiben?
enum phase_t { none,
               setupok,
               wifiok,
               mqttok,
               itisdone } phase = none;

//***********************************************************************************************
void setup() {
  // self power
  keepon();

#ifdef debugmode
  delay(2500);
  Serial.begin(115200);
  // while (!Serial) {
  //   delay(100);
  // }
  delay(2500);

  Serial.println(F("\nRewePfand " __DATE__ " " __TIME__));
#endif

  setupHeartbeatTask();
  bootinfo();
  setupWifi();
  setupFileSystem();
  setupmqtt();
  phase = setupok;
}

//***********************************************************************************************
void loop() {
#ifdef debugmode
  loopMemoryMonitor();
#endif
  loopWifiAccess();

  if (WiFi.status() == WL_CONNECTED) {
    phase = wifiok;
  } else {
    phase = setupok;
  }

  if (WiFi.status() == WL_CONNECTED) {
    static bool tue1x = false;
    if (!tue1x) {
      fetchstatics();
      tue1x = true;
    }

    loopmqtt();
    if ((flaschen != -1) && (taschen != -1) && (datum != "")) {
      displaypage();
      turnoff();
      flaschen = -1;
    }
  }

  notAusLoop();

  // Reduce cpu load: 0,128 mA vs. 0,150 mA
  delay(1);
}
