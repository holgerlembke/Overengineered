//********************************************************************************************************************************
void setupFileSystem() {
  // setupSDCard();

  if (FFat.begin(true)) {
#ifdef debugmode
    Serial.print("FFAT: ");
    Serial.print(FFat.totalBytes() / 1024);
    Serial.print(" KiB total, ");
    Serial.print(FFat.usedBytes() / 1024);
    Serial.print(" KiB used, ");
    Serial.print(FFat.freeBytes() / 1024);
    Serial.println(" KiB free.");
    Serial.println(FFat.mountpoint());
    listDir(FFat, "/", 10);
#endif
  } else {
    Serial.println(F("FFat File System not inited."));
  }
}

//********************************************************************************************************************************
void listDir(fs::FS &fs, const char *dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\r\n", dirname);

  File root = fs.open(dirname);
  if (!root) {
    Serial.println("- failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println(" - not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels) {
        listDir(fs, file.path(), levels - 1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("\tSIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

//********************************************************************************************************************************
int32_t fetchToFile(String url, String filename, fs::FS &fs) {
  int32_t result = -1;

  NetworkClientSecure *client = NULL;

  String res = url.substring(0, 8);  // https://
  res.toLowerCase();
  if (res.startsWith("https:")) {
    client = new NetworkClientSecure;
    client->setInsecure();
  }

  HTTPClient http;

  //Serial.print("[HTTP] begin...\n");
  // Serial.printf("[URL] %s\n", url.c_str());
  if (client) {
    http.begin(*client, url);
  } else {
    http.begin(url);
  }

  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    NetworkClient *stream = http.getStreamPtr();
    // Datei existiert?
    bool needsfetch = !fs.exists(filename);

    // Datei hat gleiche Größe?
    int len = http.getSize();
    if (!needsfetch) {
      File file = fs.open(filename, FILE_READ, true);
      needsfetch = (file.size() != len);
      file.close();
    }

    if (needsfetch) {
      File file = fs.open(filename, FILE_WRITE, true);
      uint8_t buff[1024] = {};
      result = 0;
      //--
      while (http.connected() && (len > 0 || len == -1)) {
        size_t size = stream->available();

        if (size) {
          size_t c = stream->readBytes(buff, ((size > sizeof(buff)) ? sizeof(buff) : size));
          size_t w = file.write(buff, c);
          if (w != c) {
            // panik!
          }
          result += c;
          if (len > 0) {
            len -= c;
          }
        }
        delay(1);
      }
      //--
    file.close();
    }
  } else {
    Serial.print(url);
    Serial.print(" : Result ");
    Serial.print(http.errorToString(httpCode));
    Serial.print(" (");
    Serial.print(httpCode);
    Serial.print(")");
    Serial.println();
  }

  http.end();
  if (client) {
    delete client;
  }

  return result;
}

//