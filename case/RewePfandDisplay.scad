/*
    
    RewePfand Display
       
*/

$fn = $preview ? 20 : 200;

// Rundung, Löcher
rundungdm = 2.8 * 2;
rundungbohrdm = 3.4; // M3
gehaeusehoehe = 12;
// Überbemaßung in Zeichnung:
lochabstandlaenge = 86.20;
lochabstandbreite = 89.80 - 2 * 2.8;

// Bodenplatte
laenge = 91.80;
breite = 89.80;
hoehe = 3.0;

// Rahmen
rahmenbreite = 5.0;

// Brass insert M3
biM3da = 4.4; // rauer DM des Inserts
biM3h = 5.1 + 1.0; // Gesamthöhe des Inserts
// plus Senktiefe
biM3daPress = 3.7; // glatter DM des Inserts
biM3da2 = 4.8; // Fasendurchmesser 
biM3hf = 0.6; // Höhe der F.

tasteroffset = 43;

//taster();
gehaeuse();

//**********************************
module gehaeuse() {
  difference() {
    union() {
      // Bodenplatte
      translate([rundungdm / 2, 0, 0])
        cube([laenge - rundungdm, breite, hoehe]);
      translate([0, rundungdm / 2, 0])
        cube([laenge, breite - rundungdm, hoehe]);
      // runde Ecke
      /**/
      color("pink")for (x = [0:1]) {
        for (y = [0:1]) {
          translate(
            [
              rundungdm / 2 + x * (laenge - rundungdm),
              rundungdm / 2 + y * (breite - rundungdm),
              0,
            ]
          )
            cylinder(d=rundungdm, h=gehaeusehoehe + hoehe);
        }
      }
      /**/
      // Rahmen links/rechts
      color("green") {
        translate([0, rundungdm / 2, hoehe])
          cube([rahmenbreite, breite - rundungdm, gehaeusehoehe]);
        translate([laenge - rahmenbreite, rundungdm / 2, hoehe])
          cube([rahmenbreite, breite - rundungdm, gehaeusehoehe]);
      }
      // Rahmen vorne/hinten
      color("blue") {
        translate([rundungdm / 2, 0, hoehe])
          cube([laenge - rundungdm, rahmenbreite, gehaeusehoehe]);
        translate([rundungdm / 2, breite - rahmenbreite, hoehe])
          cube([laenge - rundungdm, rahmenbreite, gehaeusehoehe]);
      }
      // Füllstück für Halteseilloch
      color("brown")
        translate([rundungdm / 2, rundungdm / 2, hoehe])
          cube([25, 25, gehaeusehoehe - 1]);
      // Tasterloch
      translate([tasteroffset, 55, 2])
        cube([14, 20, 5]);
      // Akku
      color("pink")
        translate([30, 5, hoehe - 1])
          cube([58, 41, 9]);
      // Lader-PCB
      color("azure")
        translate([58, 61, hoehe - 1]) {
          cube([31, 25, 6]);
        }
    }
    union() {
      // runde Eckebohrung
      /**/
      for (x = [0:1]) {
        for (y = [0:1]) {
          translate(
            [
              rundungdm / 2 + x * (laenge - rundungdm),
              rundungdm / 2 + y * (breite - rundungdm),
              0,
            ]
          ) {
            // durchgehend  
            cylinder(d=rundungbohrdm, h=gehaeusehoehe + hoehe);
            // Loch für Sechskantmutter
            cylinder(d=6.7, h=3.1, $fn=6);
          }
        }
      }
      /**/
      // Loch für Halteseil
      translate([0, 0, (gehaeusehoehe + hoehe) / 2])
        thorus(20, 4);
      // Tasterloch
      translate([tasteroffset + 7, 82, (gehaeusehoehe + hoehe) / 2])
        rotate([-90, 0, 0])
          taster();
      // Akku
      color("black")
        translate([33, 5, hoehe - 1])
          akku();
      // Lader-PCB
      color("azure")
        translate([60, 63, hoehe - 1]) {
          cube([26, 25, 9]);
          translate([18, 10, 1.6])
            rotate([-90, 0, 0])
              usbconnector();
        }
    }
  }
}

//**********************************
module thorus(dinnen, radius) {
  rotate_extrude(convexity=10)
    translate([dinnen, 0, 0])
      circle(r=radius);
}

//**********************************
module taster() {
  hr = 7.8;
  cylinder(d=6.5, h=hr);

  rh = 3;
  translate([0, 0, hr - rh])
    cylinder(d1=6.5, d2=11, h=rh);

  s = 8.6;
  h = 30;
  translate([-s / 2, -s / 2, -h])
    cube([s, s, h]);
}

//**********************************
module akku() {
  cube([52 + 2, 36 + 2, 10 + 0.5]);
}

//**********************************
module usbconnector() {
  dist = 12;
  dd = 3.2;
  hh = 20;

  translate([( -dist + dd) / 2, -dd / 2, 0])
    cube([dist - dd, dd, hh]);

  translate([-dist / 2 + dd / 2, 0, 0])
    cylinder(d=dd, h=hh);

  translate([dist / 2 - dd / 2, 0, 0])
    cylinder(d=dd, h=hh);
}
