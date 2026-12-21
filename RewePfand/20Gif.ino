// http://www.technoblogy.com/show?45YI
// https://raw.githubusercontent.com/technoblogy/minimal-gif-decoder/refs/heads/main/minimal-gif-decoder-flash.ino

class GIFDisplay {
private:
  File file;
  display_t* display;

  typedef struct {
    int16_t rest;
    uint8_t last;
  } cell_t;

  // Display-Daten
  int const xsize = 400;
  int ysize = 300;
  int xoff = 0;
  int yoff = 0;
  int invert = 0;
  int rotate = 2;
  int bgr = 1;

  // Global - colour
  int fore = 0xFFFF;  // White

  cell_t Table[4096];
  uint16_t ColourTable[256];
  uint8_t Nbuf;
  uint32_t Buf;
  int Width, Block;
  int Pixel = 0;
  uint16_t pcount = 0;

  //------------------------------------------------
  void init() {
    ysize = 300;
    invert = 0;
    rotate = 2;
    bgr = 1;
    fore = 0xFFFF;  // White
    Pixel = 0;
    pcount = 0;
  }

  //------------------------------------------------
  void PlotPoint(int x, int y) {
    if (fore != 0xFFF) {
      display->drawPixel(x + xoff, 300-(y - yoff), 0x00);
    } else {
      display->drawPixel(x + xoff, 300-(y - yoff), 0xff);
    }
    /** /
    Serial.print(x);
    Serial.print(":");
    Serial.print(y);
    if (pcount % 16 == 0) {
      Serial.println();
    } else {
      Serial.print(" ");
    }
    /**/
    pcount++;
  }

  //------------------------------------------------
  uint16_t Colour(int r, int g, int b) {
    return ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4);
    // return (r & 0xf8) << 8 | (g & 0xfc) << 3 | b >> 3;
  }

  //------------------------------------------------
  uint8_t ReadByte() {
    return file.read();
  }

  //------------------------------------------------
  uint16_t ReadInt() {
    return (uint16_t)ReadByte() | ((uint16_t)ReadByte()) << 8;  // ((uint16_t)file.read() << 8) + (file.read());
  }

  //------------------------------------------------
  void SkipNBytes(uint8_t bytes) {
    while (bytes > 0) {
      ReadByte();
      bytes--;
    }
  }

  //------------------------------------------------
  boolean Power2(int x) {
    return (x & (x - 1)) == 0;
  }

  //------------------------------------------------
  int GetNBits(int n) {
    while (Nbuf < n) {
      if (Block == 0) Block = ReadByte();
      Buf = ((uint32_t)ReadByte() << Nbuf) | Buf;
      Block--;
      Nbuf = Nbuf + 8;
    }
    int result = ((1 << n) - 1) & Buf;
    Buf = Buf >> n;
    Nbuf = Nbuf - n;
    return result;
  }

  //------------------------------------------------
  void Error(uint8_t error) {
    Serial.print("GIF: Error ");
    Serial.println(error);
  }

  //------------------------------------------------
  uint8_t FirstPixel(int c) {
    uint8_t last;
    do {
      last = Table[c].last;
      c = Table[c].rest;
    } while (c != -1);
    return last;
  }

  //------------------------------------------------
  void PlotSequence(int c) {
    // Measure backtrack
    int i = 0, rest = c;
    while (rest != -1) {
      rest = Table[rest].rest;
      i++;
    }
    // Plot backwards
    Pixel = Pixel + i - 1;
    rest = c;
    while (rest != -1) {
      fore = ColourTable[Table[rest].last];
      PlotPoint(Pixel % Width, ysize - Pixel / Width - 1);
      Pixel--;
      rest = Table[rest].rest;
    }
    Pixel = Pixel + i + 1;
  }

  //------------------------------------------------
  void ShowGifSub() {
    const char* head = "GIF89a";

    for (int p = 0; head[p]; p++)
      if (ReadByte() != head[p]) {
        Error(2);
      }

    int width = ReadInt();
    ReadInt();  // Height
    uint8_t field = ReadByte();
    SkipNBytes(2);  // background, and aspect
    uint8_t colbits = max(1 + (field & 7), 2);
    int colours = 1 << colbits;
    int clr = colours;
    int end = 1 + colours;
    int free = 1 + end;
    uint8_t bits = 1 + colbits;
    Width = width;
    Pixel = 0;

    // Parse colour table
    for (int c = 0; c < colours; c++) {
      ColourTable[c] = Colour(ReadByte(), ReadByte(), ReadByte());
    }

    // Initialise table
    for (int c = 0; c < colours; c++) {
      Table[c].rest = -1;
      Table[c].last = c;
    }

    // Parse blocks
    do {
      uint8_t header = ReadByte();
      if (header == 0x2C) {  // Image block
        SkipNBytes(8);
        if (ReadByte() != 0) Error(3);  // Not interlaced/local
        SkipNBytes(1);
        Nbuf = 0;
        Buf = 0;
        Block = 0;
        boolean stop = false;
        int code = -1, last = -1;
        do {
          last = code;
          code = GetNBits(bits);
          if (code == clr) {
            free = 1 + end;
            bits = 1 + colbits;
            code = -1;
          } else if (code == end) {
            stop = true;
          } else if (last == -1) {
            PlotSequence(code);
          } else if (code <= free) {
            if (free < 4096) {
              Table[free].rest = last;
              if (code == free) Table[free].last = FirstPixel(last);
              else Table[free].last = FirstPixel(code);
              free++;
              if (Power2(free) && (free < 4096)) bits++;
            }
            PlotSequence(code);
          }
        } while (!stop);
        if (ReadByte() != 0) Error(4);
      } else if (header == 0x21) {  // Extension block
        SkipNBytes(1);              // GCE
        int length = ReadByte();
        SkipNBytes(1 + length);
      } else if (header == 0x3b) {  // Terminating byte
        return;
      }
    } while (true);
  }

public:
  GIFDisplay(display_t* display) {
    this->display = display;
  }

  void ShowGif(const String filename, const uint16_t xofs, const uint16_t yofs) {
    if (display) {
      init();
      file = FFat.open(filename, FILE_READ, true);
      xoff = xofs;
      yoff = yofs;
      ShowGifSub();
      file.close();

      Serial.println(pcount);
    }
  }
};

//
