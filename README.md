# Sometimes solutions are overengineered and overpriced

![Alt text](/images/ansichts.jpg?raw=true "Ansicht")

No AI was used for writing this text. Enjoy a humanly engineered piece in bad English.

Every once in a while I get a delivery from Rewe, an online grocery shopping service. They pick up my deposit bottles & cans and their deposit bags (They deliver goods in bags that are multi use and very sturdy. A bag costs 0,50 € deposit, for that it is a steal.).

The day before delivery I usually count the bags, bottles and cans. I write down the numbers on a piece of paper. Next to a symbol that represents bags, bottles and cans. Because communication is sometimes difficult.

But writing on dead wood is so nineties. We live in a digital age!

This solution was made with parts I had in my drawers, nothing was bought for it. (That is quite easy due to a mild form of impulse buying disorder.)

It is a simple project.

# The fun

I want to have a solution that does it with WiFi, uses NO energy in stand-by-mode and has auto-turn-off. So we end with this:

![Alt text](/images/plan-overviews.jpg?raw=true "Übersicht")

# the hardware

Charge+Protect, Step-Up, ESP32-S3 zero and WeAct 4.2" e-paper are jelly bean components. The switch is a simple circuit:

![Alt text](/images/plan-schalters.jpg?raw=true "Schalter")

A MOSFET is used as a power switch. It is turned on by a push button. The ESP32 boots and first thing it does is to pull the transistor high. Now the switch can be released.

It is build with a standard p-channel MOSFET, a NPN transistor and two resistors (100k, 10k). The first suitable MOSFET I found in my drawer was a IRF9540, transistor is a BC547. Resistor values are uncritical, 100k or higher is ok, for 10k almost everything goes.

![Alt text](/images/schalters.jpg?raw=true "Schalter")

Wiring up the components is straight forward following the overview plan. GPIO assignment of the e paper display is documented within the source code of [30gfx.ino](RewePfand/30gfx.ino). The switch uses GPIO7 defined in [55onoff.ino](RewePfand/55onoff.ino).

![Alt text](/images/innens.jpg?raw=true "Innen")

It is a rats nest of wires. JST male/female connectors are used for battery connection (2-pin) (not shown, hidden behind e-paper board) and to connect the switch/step up with the ESP32 S3 Zero (3-pin). Everything is shrink tubed (I love it!), protected with kapton tape (Not so much love.) and glued in place with "Uhu Ultra Montagekleber" (I love it very much!).

Battery is a 103450 with 2500 mAh. Mine has a protection circuit build in, so this German Engineer made it with double protection, 200% Planerfüllung.

Configure the step up board to 5 V, check it twice. It connects to the Zeros 5 V pin.

The case is designed with OpenScad [RewePfandDisplay.scad](case/RewePfandDisplay.scad), STL is in [RewePfandDisplay.stl](case/RewePfandDisplay.stl). It needs 4 M3x16 screws, washers and nuts (I used nylon ones).

# the software

I assume you have the Arduino IDE environment, a web server and a MQTT broker running. 

Web stuff is in [Rewe/Pfand](Rewe/Pfand). You need to change the MQTT broker ip in [Rewe/Pfand/index.js](Rewe/Pfand/index.js).

The Arduino project is in [RewePfand](RewePfand). It is well documented with real comments. Only thing you need to do is install the needed libraries.

![Alt text](/images/ansichts.jpg?raw=true "Ansicht")

That is it.

# Stuff I used

* PubSubClient from https://github.com/knolleary/pubsubclient/
* GxEPD2 from https://github.com/ZinggJM/GxEPD2/
* a gif decoder from https://raw.githubusercontent.com/technoblogy/minimal-gif-decoder/refs/heads/main/minimal-gif-decoder-flash.ino
* Arduino core for ESP32 WiFi chip from https://github.com/espressif/arduino-esp32
* Infinidash certification NDA toolkit
* no AI tools were used
