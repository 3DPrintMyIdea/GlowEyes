# GlowEyes build guide

*Version française : [GUIDE_FR.md](GUIDE_FR.md)*

*GlowEyes is made by **[3DPrint My Idea](https://3dprintmyidea.fr)**. Follow and like it on [MakerWorld](https://makerworld.com/en/@3DPrintMyIDea) to see the next creatures.*

This guide shows how to give a 3D-printed creature animated eyes: two round screens, a small ESP32 board, a USB power bank and, optionally, a glowing nose. Everything is then set from your phone, with no app to install.

<p>
<img src="renne_face.jpg" width="320" alt="Reindeer with GlowEyes">
<img src="renne_profil.jpg" width="320" alt="Close-up: animated eye and glowing nose">
</p>

*The reindeer in the photos is the "Rentier 75cm NoAMS" model by O.HA 3D (MakerWorld). With the designer's permission, its modified parts are shared as a print profile on the original model (see [What about the reindeer?](#what-about-the-reindeer)).*

## 1. Parts

| Qty | Part | Notes |
|---|---|---|
| 2 | **GC9A01** 1.28" 240 x 240 round screen | **Ø38 round board** with a pin tab (see the drawing below). 7 pins (GND VCC SCL SDA RES DC CS) or 8 with BLK: BLK also lets you adjust the brightness. |
| 1 | **ESP32** board | **ESP32-S3 Super Mini** (recommended, fastest) or **Seeed XIAO ESP32-C3** (slower but smooth, about 25 frames/s). XIAO ESP32-S3 and classic ESP32 DevKit work too. |
| 1 | **USB power bank** + short USB cable | Or a USB wall charger. An **angled** plug makes it easier to fit. |
| ≈ 4 m | Soft silicone wire, 26 to 28 AWG | Soldered wires: Dupont connectors are too bulky to go through a head. |
| | Heat-shrink tubing | To insulate every joint. |
| option | **WS2812B** LED on a small board (≈ 10 mm) + **330 Ω** resistor | The glowing nose. Add a 1N4148 diode if the nose flickers (see below). |
| option | 2 pairs of 8-pin **MX 1.25** plugs with pre-crimped wires | One plug per eye, to take everything apart without a soldering iron: see the [plug-in version](#plug-in-version-with-mx-125-connectors). |

### Where to buy

The parts used for the reindeer in the photos (Amazon France, no affiliate links). The same products are usually listed on other Amazon stores and AliExpress under the same names:

| Part | Link | What to check if you buy elsewhere |
|---|---|---|
| Screens (pack of 2) | [AYWHP GC9A01 1.28" pack of 2](https://www.amazon.fr/dp/B0HG15P8BZ) | **GC9A01** chip, **240 x 240**, Ø38 round board. Not the 0.71" round screens, nor bare GC9A01 panels with a ribbon cable. |
| ESP32 board | [ESP32-S3 Super Mini (Ulegqin)](https://www.amazon.fr/dp/B0GY7SQGXV) | **ESP32-S3** (not S2 or C3) in the Super Mini format, with USB-C. Alternative: [Seeed XIAO ESP32-C3](https://www.seeedstudio.com/Seeed-XIAO-ESP32C3-p-5431.html). |
| Nose LED | [BTF-LIGHTING WS2812B](https://www.amazon.fr/dp/B088K6C7TJ) | A pre-scored panel of 100 **WS2812B** LEDs: snap off a single LED for the nose (3 pads: 5V, GND, DIN). A single LED on a Ø10 round board works too. The panel lasts for years. |
| Magnets (eye mounting) | [Neodymium magnets 6 x 3 mm](https://www.amazon.fr/dp/B00Z7ZBTLC) | Ø6 x 3 mm, N52. |
| Plugs (option) | [460-piece MX 1.25 connector kit (Harissess)](https://amzn.eu/d/02daND4d) | **1.25 mm** pitch, **Molex PicoBlade** compatible, male and female **8-pin** housings, pre-crimped 28 AWG wires. JST GH plugs have the same pitch but **do not mate** with these. |
| Power bank | Action Re-Load 5,000 mAh (100 x 65 x 16 mm) | For the reindeer's head: a slim model, **100 x 65 x 16 mm max**. Any 5 V USB output. |

Silicone wire, heat-shrink and the 330 Ω resistor: any brand will do.

### The right screen

What matters is the **board shape**: the eye cup is a Ø39.2 mm round pocket. Only the Ø38 round board with its pin tab fits. Square boards with 4 holes, boards with mounting ears and bare screens on a ribbon do not fit, even with the same GC9A01 chip.

In a creature designed for them, square boards with 4 holes work very well: just pick their **Screen model** in the app settings (1.11 and later).

<img src="ecran_gc9a01_en.svg" width="100%" alt="The right screen: Ø38 round board with a pin tab. Does not fit: square board with 4 holes, board with ears, bare screen on a ribbon">

## 2. Wiring

Both screens are wired **in parallel** to the same pins, except **CS**: one pin per eye.

| Screen | XIAO ESP32-C3 | ESP32-S3 Super Mini | XIAO ESP32-S3 | ESP32 DevKit |
|---|---|---|---|---|
| VCC | 3V3 | 3V3 | 3V3 | 3V3 |
| GND | GND | GND | GND | GND |
| SCL | D8 | 12 | D8 | 18 |
| SDA | D10 | 11 | D10 | 23 |
| DC | D3 | 4 | D3 | 16 |
| RST (RES) | D4 | 5 | D4 | 17 |
| BLK (if present) | D5 | 6 | D5 | 4 |
| CS **left** eye | D6 | 10 | D1 | 5 |
| CS **right** eye | D7 | 9 | D2 | 22 |

| Nose (WS2812B) | XIAO ESP32-C3 | ESP32-S3 Super Mini | XIAO ESP32-S3 | ESP32 DevKit |
|---|---|---|---|---|
| 5V | 5V | 5V | 5V | 5V (VIN) |
| GND | GND | GND | GND | GND |
| DIN, through the 330 Ω resistor | D0 | 2 | D6 | 13 |

**ESP32-S3 Super Mini**

<img src="cablage_s3_supermini_en.svg" width="100%" alt="ESP32-S3 Super Mini wiring diagram">

**XIAO ESP32-C3**

<img src="cablage_xiao_c3_en.svg" width="100%" alt="XIAO ESP32-C3 wiring diagram">

For the XIAO ESP32-S3 and the ESP32 DevKit, follow the tables above.

Keep in mind:
- **Screen VCC goes to 3V3, never to 5V.**
- **Left and right are the creature's own** (its left eye is on your right when you face it).
- **Solder the wires straight onto the screens**: trim the pins to 3 mm, solder, then heat-shrink. The shared wires of both eyes join near the board (splice + heat-shrink), then one wire per signal goes to the board.
- **Length**: up to about 20 cm between the board and the screens. Longer wires can scramble the picture.
- **Nose**: DIN is the pad on the side of the incoming arrow. If the nose flickers or shows wrong colours, put a 1N4148 diode in series on its 5V wire (ring towards the LED).

### Plug-in version, with MX 1.25 connectors

A small plug on each cable, close to the board: every eye unplugs without a soldering iron. Handy to assemble the head, replace a screen, or fix a left / right mix-up by simply swapping the two plugs.

<img src="prises_mx125.jpg" width="100%" alt="On the left, one white plug per eye between the board and the screens. On the right, a full cable from the board to the screen">

<img src="cablage_prises_mx125_en.svg" width="100%" alt="ESP32-S3 Super Mini wiring diagram with one 8-pin MX 1.25 plug per eye">

The diagram is drawn for the ESP32-S3 Super Mini. For another board, keep the same plugs and follow the pins in the tables above.

1. **Take 8 wires per eye**, each in a different colour, with a male contact at one end and a female contact at the other. The ones in the kit are 16 cm long: cut them to keep **5 cm on the board side** (female contact) and **11 cm on the screen side** (male contact). With other wires, stay under 20 cm in total.
2. **On the board, solder the female halves.** Both eyes share the same pins except CS, so most pins take 2 wires. Twist them together before soldering.
3. **On the screen, solder the male halves**, following the name printed on the screen, not its position: the pin order varies by seller. Insulate every joint.
4. **Run the wires through the head before fitting the plug.** The 8-pin plug is 12 mm wide: it does not go through a Ø12 channel. The bare contacts do, then click them into their housing.
5. **Keep the same order in all four housings**: GND, VCC, SCL, SDA, RES, DC, CS, BLK. Once the plug is closed, each colour must meet the same colour. With a 7-pin screen, the 8th way stays empty.
6. **Mark the left and right eyes** with a ring of heat-shrink: the two plugs are identical.
7. **Check with a multimeter before plugging USB in**: no contact between 3V3 and GND, 5V and GND, or 5V and 3V3.

Always unplug the power before plugging or unplugging an eye.

## 3. Flashing the board

**Easiest: the [one-click install page](https://3dprintmyidea.fr/gloweyes/en/#installer).** Plug the board in, pick its model, click "Install". Only from a PC or a Mac, with Chrome or Edge (not from a phone). The page always installs the latest version.

**By hand, with the `.bin` file** (Chrome or Edge browser):
1. From the [latest release](../../../releases/latest), download the **`gloweyes-<board>-complete.bin`** file for your board: `xiao_c3`, `supermini`, `xiao_s3` or `esp32`.
   **Take the one ending in `-complete`.** The `gloweyes-<board>.bin` file next to it is only the program, for updates from the app: flashed at `0x0` on a new board, the board won't start.
2. Open Espressif's official tool: <https://espressif.github.io/esptool-js/>
3. Plug the board in over USB (power bank unplugged) with a cable that carries data (many only charge), click **Connect** and pick its port. If nothing shows up, unplug, hold the board's **BOOT** button and plug it back in.
4. Address **`0x0`**, choose the file, then **Program**. Unplug and plug back in when it's done.

**For tinkerers**: PlatformIO project, `pio run -e xiao_c3 -t upload` (or `supermini`, `xiao_s3`, `esp32`). Pins are set in [`src/config.h`](../src/config.h).

After that, updates are installed **from the app**, no cable needed.

## 4. First power-up

For 4 seconds, each screen shows a **green arrow** and a letter, **L** (left eye) or **R** (right eye). Until the app has been opened once from a phone, the screens show **G/L** and **D/R** (French and English letters together); after that, only the letter of your phone's language.
- **The arrow must point to the top of the head.** If it points down, pick the other **Screen model** (round or square board) in the app settings, 1.11 and later. A new device picks "square board" by itself when a BLK wire is connected: with a round 8-pin screen, choose "round board". If it lies on its side, turn the screen in its socket (or change `ROTATION_G` / `ROTATION_D` in config.h).
- **The letter L (or G/L) must show in the creature's left eye.** If not, swap the two CS wires, or swap the two screens.
- On a creature with side eyes (reindeer), both eyes glance **towards the muzzle** together. If they glance backwards, swap the two screens.
- **Giant Easter bunny** (1.20 and later): in the app, open **Settings**, **Creature and name**, pick **Bunny** and save. The eyes then look straight ahead, with its own eyelids and colours. A new board always starts as a reindeer.

## 5. The GlowEyes app

Each device has its own WiFi: a name like **GlowEyes-7F3A** and a random password created on first start.

1. On first start, the left eye shows a **QR code** (**blue** screen, "1. WiFi"): point your phone camera at it and accept the connection. The right eye shows the WiFi name and password in plain text.
2. A **green** tick confirms the connection. On some phones the app opens by itself. If not, a **second QR code** (**orange** screen, "2. The app") appears right after a phone connects, at any time and however it joined the WiFi: scan it to open the app, or go to **http://192.168.4.1**.

<img src="ecrans_acces_en.svg" width="100%" alt="What the eyes show: blue screen for the creature's own WiFi, green screen once connected, orange screen to open the app, 6 digits to be recognised on your home WiFi">

> **Do not post a photo of the blue screen**: its QR code holds the WiFi password of your creature, even if the right eye is out of the picture. Wait until the eyes come alive, or hide the QR code.

A ring empties around each screen: it is the time left before the eyes come back. The eyes come alive as soon as the app is open, or after 3 minutes if no phone connects. Until a phone has connected once, the QR code comes back at every start.

- **To see the QR code again**: switch off and on 3 times in a row (or more), leaving it on for less than 15 seconds each time. Before 1.19.9: exactly 3 times, less than 5 seconds. It stays on screen for 2 minutes.
- **Once the home WiFi is set**: at every start, the left eye shows a QR code that opens the app, for 8 seconds, with no code to type (1.11 and later). Your phone must be on the home WiFi.
- **No screens connected**: the WiFi name and password are printed on the serial console (115200 baud), for example the one on the install page. Press Enter to show them again.
- **Updating from a version before 1.10**: a device that was already set up keeps its WiFi name and the password **gloweyes**. That password is the same on every older device: to get your own, reinstall the `-complete` file (next point), then set the device up again.
- **Reinstalling the `-complete` file** erases the settings, so the device creates a new password.

The app has four tabs:
- **Eyes**: on/off, iris colour (8 colours, any custom colour or **rainbow**), style (realistic, manga or chibi), eyelid colour to match the filament around the eye (1.11.1 and later), mood (calm, normal, lively), brightness, Blink and Wink buttons.
- **Nose**: colour, brightness and effects (steady, pulse, blink, flicker, rainbow).
- **Schedule**: up to 6 automatic on/off time slots, with week days. Changes are saved by themselves.
- **Settings**: creature name and language, home WiFi and Home Assistant, screen model, power bank and updates. Tap a line to open it.

### The app on your home WiFi

Once the home WiFi is set, the app also opens at **http://\<name\>.local** (for example `http://gloweyes.local`, or the name you gave your creature), without switching WiFi.

#### Why a code?

GlowEyes is a small computer on your WiFi. Before version 1.11, anyone on that WiFi (a guest, a neighbour who knows the password) could open the app: change the colours, but also edit the WiFi settings or install another program on the board. Before 1.10, the password of the creature's own WiFi was also the same on every device.

Now each device has its own password, and you must **be in front of the creature** to take control of it: the creature itself shows the code. Once is enough, with no account to create, and the check never goes through the Internet.

#### Getting recognised, once per phone or computer

1. Open the app: the "First visit" screen appears.
2. Tap **Show the code**: a 6-digit code shows on both eyes, 3 digits on top and 3 below, for 90 seconds (the ring shows the time left). Nothing to unplug.
3. Type it. That's it, this device won't be asked again.

#### Good to know

- A code works only once: each new device asks for its own.
- The phone used to set the home WiFi is recognised by itself if it opens the app within 10 minutes.
- **Can't see the eyes?** Tap "Use the password": it is the one of the creature's own WiFi, not of your home WiFi.
- **On the creature's own WiFi**, no code is needed: its password is enough. This is the way in if a screen is broken.
- The code is asked again if you clear the browser data, switch browsers, or browse privately.
- The app has two addresses: the `.local` name and the IP address. Since 1.11.1, a phone recognised on one is recognised on the other too: the page reloads once by itself, this is normal.
- **To forget every recognised phone**, reinstall the `-complete` file: the settings are erased and a new password is created.
- **Home Assistant** goes through your MQTT server, with its own password: no code is asked on that side.
- **What it does not do**: this keeps curious people out, it does not replace a good password on your router. The app is not encrypted on the local network, like many small connected devices. Never open the creature to the Internet in your router settings; to control it from afar, use Home Assistant.

### GlowEyes+, the optional pack (1.19 and later)

The free version works with the **Reindeer** setting and keeps all its features. The GlowEyes+ pack adds:
- more than 20 special eyes: animals, magic and Halloween;
- 10 animated moods, alone or in sequence;
- the **Another creature** setting: angle, position and size of each eye, eyelid shape, eye background.

**Free trial**: Settings tab, **Add-on**, then "Try it for 30 minutes". It works once per device and needs your home WiFi. When it ends, the free version comes back by itself.

The pack is bought once, for the life of the device: [price and contents](https://3dprintmyidea.fr/gloweyes/licence/?l=en). It runs on every board, but the animations are clearly less smooth on the ESP32-C3: try it before buying.

**Privacy**: the trial and the purchase send 3dprintmyidea.fr the device number, taken from its chip. The app also asks whether the board may report its version, model and creature every day. Without your consent, this information is not sent.

### The app on your home screen

Nothing to install from an app store: the app can be added to the home screen with its own icon. On your home WiFi, first open **http://\<name\>.local**: this address never changes.
- **iPhone, iPad** (Safari): **Share** (sometimes behind the **···** button), **Add to Home Screen**, then **Add**. The first time, the icon may ask for the code once more.
- **Android** (Chrome): **⋮** menu, **Add to Home screen**, then **Create shortcut** if Chrome offers it.

The same steps are in the app, Settings tab, **Home screen icon** (1.11.2 and later).

### Updates

Settings tab, **Update and repair**: the app looks for the latest version and installs it, and the eyes show the progress. Home WiFi is needed. Your settings are kept.

**Something wrong? (1.19.9 and later)** In the same section, **Repair** downloads and installs the latest version again and keeps every setting. **Reset to factory** does the same, then erases everything: name, colours, schedule, WiFi and Home Assistant. A GlowEyes+ licence stays on the board. The WiFi QR code then comes back on the eyes.

**Does the creature restart by itself? (1.19.10 and later)** The same section shows the **Latest starts**: what restarted the board and how long it had been running. Several "power cut" lines in a short time: try another cable, then another charger (5 V, 2 A), and check the 5 V and GND solder joints. **Low-power WiFi**, in the Settings tab, also lowers the current drawn by the radio.

**Send a diagnostic (1.19.11 and later)** In the same section, the app prepares a technical report and shows all of it. **Send** passes it to the workshop and gives you a code to pass on; **Copy** lets you paste it into a message, without internet. It contains no WiFi name or password, no address and no Home Assistant login, and it is deleted after 30 days.

**Automatic updates (1.12 and later)**: by default, nothing is installed without you. If you would rather not think about it, turn on the switch in **Update**. The creature then installs new versions two days after finding them, at a quiet time: right after start-up, at night between 2 and 5 am, or with the eyes off. If a new version does not start properly, the board goes back to the previous one by itself.

**Signed versions (1.12 and later)**: every published version is signed by the workshop, with a key kept outside GitHub. Before an automatic installation, the board checks this signature and refuses any program without it. With the "Install" button, the check is done too and the app shows the result, but it does not block anything yet: this is an observation period.

**A `.bin` file sent by hand** must be signed too, and made for your board: otherwise it is refused and the current version keeps running. The app checks the file as soon as you choose it: it shows its version and signature, and nothing is sent until you press "Install". The `gloweyes-<board>.bin` files of 1.12 and later are fine, older ones are not.

**Building your own version?** It is installed through the USB port of the board, like a new board, never from the app or over WiFi. So someone on your network cannot replace the program remotely.

**Privacy**: once on your home WiFi, the creature asks GitHub, once a day and at each start-up, whether a new version exists. GitHub counts these reads, which gives an idea of how many creatures are in use. No identifier, setting or name is sent. As with any website, GitHub sees your Internet address; the workshop only sees totals.

**Coming from 1.10 or an older version:**
- Nothing to redo: name, WiFi, password, colours, schedule and Home Assistant are kept.
- After the update, **the first phone that opens the app within 10 minutes is recognised by itself**. The others go once through the code shown on the eyes.
- If a page left open says "Offline", reload it.
- A power cut during an update is harmless: the previous version stays in place, just start again.

### Home Assistant

Set the MQTT server in the Settings tab. The creature shows up by itself: Eyes and Nose lights, Blink and Wink buttons, style, mood, schedule and firmware update. Since 1.19.9: Restart button, link to the app, WiFi signal, IP address and last boot, and options in the language of the app. No code is asked there.

**For tinkerers, since 1.11**: commands sent straight to the creature's address (scripts, `rest_command`) and the app shown inside a Home Assistant "Webpage" card are refused. Use the MQTT entities instead. Wireless upload from PlatformIO needs the device password: `upload_protocol = espota` and `upload_flags = --auth=<password>`.

### Something wrong?

- **A mirrored, scrambled or wrongly coloured eye after plugging in**: since 1.11, the screens recover by themselves within 30 seconds. If it stays, it is a wire, a plug or the screen: swap the two screens to see if the fault follows.
- **The eyelids close from the bottom up**: pick the other **Screen model** in the Settings.
- **The app stops answering after unplugging and plugging back in**: wait a minute, the creature reconnects by itself. With several WiFi access points of the same name, it joins the closest one.

## 6. Fitting the eyes into your creature

Size of the most common screen module (check yours):
- **Ø38** round board, **Ø35** black display area;
- **45 mm** long including the tab, tab **23 mm** wide;
- **4 mm** thick at the edge, components in the middle of the back.

What works well on the reindeer:
- **The eye**: an opening of about Ø33 in front of the screen, a Ø39.2 seat for the round board, a notch for the tab (so the screen can't turn), then a ring of 1 mm **adhesive foam** stuck on the screen edge and a spacer that presses the screen against the wall. Put **a dot of glue** on the spacer once it is in place, so it can't shift when you handle the head. **No dome needed**: the bare screen behind the eyelid looks great.
- **Taking it apart**: each eye cup is held by 2 Ø6 x 3 magnets, with 2 magnets facing them. No glue.
- **Wires**: a Ø12 channel per eye leading to a cavity that holds the board and the power bank. Leave room for the USB plug.
- **An already printed creature**: with low infill, a head can be hollowed with a rotary tool and drilled with a long bit. Planning the cavity in the file before printing is much easier.

## 7. Battery life

About 1 W in total: eyes, red nose and WiFi. A 5,000 mAh power bank lasts about **12 to 15 hours** (estimate), a 10,000 mAh one twice as long. For every evening of the season, a USB charger is a better fit.

The **GlowEyes WiFi** stays on at all times by default. To save battery, turn off **GlowEyes WiFi always on** in the Settings tab and choose how long it stays on with no phone connected (1 to 240 minutes). After that, switch the creature off, then on to get it back. If it is on your router, the app stays available through your home WiFi, and the GlowEyes WiFi comes back by itself after about a minute if the router is lost. Exception: in power bank mode without a router, it stays on, otherwise the power bank would switch off. (From 1.19.9.)

**Power bank** mode is on by default (Settings tab). The creature never goes into deep sleep, otherwise the power bank would think nothing is plugged in and switch itself off.

## What about the reindeer?

The reindeer in the photos is the beautiful model by **O.HA 3D** on MakerWorld. To fit the electronics, its head, eye cups, tuft, muzzle and nose were modified: a cavity under the tuft of fur for the board and the power bank, channels to the eyes and nose, screen seats, plus a case for the board and screen spacers. **With the designer's permission, these parts are shared as a print profile on the original model: [Animated Screen Eyes + Glowing Nose (GlowEyes)](https://makerworld.com/en/models/3373859-rentier-75cm-noams#profileId-4420344).** The reindeer itself stays under its designer's licence: give the original model a boost!

**The two screen spacers are not the same height, that's normal**: the head is not symmetrical. The taller one (21 mm, `screen_spacer_R`) goes in the **right eye**, the shorter one (16 mm, `screen_spacer_L`) in the **left eye**. Swapped, they still fit, but one eye cup won't close flat and the other screen will rattle. They work either way up: turn them so the slot lets the wires through.

Everything electronic is free for personal use: the firmware, the app and this guide. Questions and ideas are welcome in the repository's [Issues](../../../issues).

## 📸 Has your creature come to life?

**Show it off!** Post a photo or a video and tag **[3DPrint My Idea on Facebook](https://www.facebook.com/3DPrintMyIdea/)** or **[@3dprintmyidea on Instagram](https://www.instagram.com/3dprintmyidea/)**, with **#GlowEyes**. The best ones may be reshared, with your permission.

**Did this guide help you?** You can buy the workshop a coffee: it funds test screens and the next creatures.

[![Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/3dprintmyidea)

---

*GlowEyes, its app and this guide are made by [3DPrint My Idea](https://3dprintmyidea.fr). A like on [MakerWorld](https://makerworld.com/en/@3DPrintMyIDea) is always appreciated.*
