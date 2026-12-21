const uint8_t PinLED = 21;

enum blinkmode_t { blink1s,
                   blinkflashshort,
                   blinkflashlong } blinkmode = blinkflashshort;
enum blinkfarbe_t { rot,
                    blau,   
                    gruen,  
                    weiss   //
} blinkfarbe = rot;

//***********************************************************************************************
void HeartBeatTask(void* parameter) {
  uint32_t lastwm = 50000;

  bool ledon = false;
  uint32_t blinktime = 1000;
  uint8_t helligkeit = 10;

  do {
    if (ledon) {
      neopixelWrite(PinLED, 0, 0, 0);
      ledon = false;
      switch (blinkmode) {
        case blink1s:
          {
            blinktime = 500;
            break;
          }
        case blinkflashshort:
          {
            blinktime = 5000;
            break;
          }
        case blinkflashlong:
          {
            blinktime = 5000;
            break;
          }
      }
    } else {
      uint8_t hr = 0, hg = 0, hb = 0;
      switch (blinkfarbe) {
        case rot:
          {
            hr = helligkeit;
            break;
          }
        case blau:
          {
            hb = helligkeit;
            break;
          }
        case gruen:
          {
            hg = helligkeit;
            break;
          }
        case weiss:
          {
            hr = helligkeit;
            hg = helligkeit;
            hb = helligkeit;
            break;
          }
      }
      neopixelWrite(PinLED, hr, hg, hb);
      switch (blinkmode) {
        case blink1s:
          {
            blinktime = 500;
            break;
          }
        case blinkflashshort:
          {
            blinktime = 100;
            break;
          }
        case blinkflashlong:
          {
            blinktime = 200;
            break;
          }
      }
      ledon = true;
    }
    /**/
    uint32_t cwm = uxTaskGetStackHighWaterMark(NULL);
    if (cwm < lastwm) {
      Serial.print("HeartBeatTask StackHighWaterMark: ");
      Serial.println(cwm);
      lastwm = cwm;
    }
    /**/

    vTaskDelay(blinktime / portTICK_PERIOD_MS);
  } while (1);
}

//***********************************************************************************************
void setupHeartbeatTask() {
  xTaskCreatePinnedToCore(
    HeartBeatTask,
    "HeartBeatTask",
    1700,  // Stack size ausgemessen via cwm
    NULL,
    1,
    NULL,
    0);  // core 0
}


//*********************************************************************************************************************
//*********************************************************************************************************************
//*********************************************************************************************************************
enum sntprtcsyncprocess_t { srspwait,
                            srspdoit,
                            srspdone } sntprtcsyncprocess = srspwait;
//*********************************************************************************************************************
void time_is_set(struct timeval* tv) {
  sntprtcsyncprocess = srspdoit;
  /* looks like we can not do much in the callback... the println() fails:
  Serial.println("The NTP server was called!");
  setupRTC();
  */
}

//*********************************************************************************************************************
//*********************************************************************************************************************
//*********************************************************************************************************************
#define ntpSource "pool.ntp.org"
// https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
#define ntpTimeZone "CET-1CEST,M3.5.0,M10.5.0/3"

//*********************************************************************************************************************
void setupTimeHandling() {
  // sets the callback and updates the RTC
  sntp_set_time_sync_notification_cb(time_is_set);
  configTzTime(ntpTimeZone, ntpSource);
}

//*********************************************************************************************************************
void showTime() {          // found somewhere
  time_t now;              // this are the seconds since Epoch (1970) GMT
  tm tm;                   // a readable structure
  time(&now);              // read the current time and store to now
  localtime_r(&now, &tm);  // update the structure tm with the current time
  char buf[50];
  strftime(buf, sizeof(buf), " %F %T %Z wday=%w", &tm);  // https://www.cplusplus.com/reference/ctime/strftime/
  Serial.print("now:");
  Serial.print(now);  // in UTC!
  Serial.print(buf);
  if (tm.tm_isdst == 1) {  // Daylight Saving Time flag
    Serial.print(" DST");
  } else {
    Serial.print(" standard");
  }
  Serial.println();
}

//
