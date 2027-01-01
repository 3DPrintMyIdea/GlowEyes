# GlowEyes

![GlowEyes](docs/banniere.gif)

Animated eyes for 3D-printed creatures (starting with a reindeer, more to come): two round GC9A01 screens (240×240), an optional WS2812B LED in the nose, an ESP32 and a USB power bank in the head, and a phone web app over the creature's own WiFi hotspot. No app to install, no cloud.

**Made by [3DPrint My Idea](https://3dprintmyidea.fr)**, a 3D printing workshop in the Vosges (France). If you like it, follow and like [3DPrint My Idea on MakerWorld](https://makerworld.com/en/@3DPrintMyIDea): it is what keeps new creatures coming.

GlowEyes helped you? You can buy the workshop a coffee: it funds test screens and the next creatures.

[![Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/3dprintmyidea)

**⚡ New to this? Install it in one click: [English](https://3dprintmyidea.fr/gloweyes/en/) · [Français](https://3dprintmyidea.fr/gloweyes/)** (parts, wiring and an install button on a single page, from a PC or a Mac with Chrome or Edge)

**👉 Build guide: [English](docs/GUIDE.md) · [Français](docs/GUIDE_FR.md)** (parts, wiring, flashing from the browser, the app, fitting the eyes)

*Français plus bas.*

## Features

- **Three eye styles**: realistic (textured iris, cornea highlights, rounded eyelids), manga (big glossy iris) and chibi (dark sparkly eyes). Happy « ^ ^ » eyes and a heart on the wink in the manga and chibi styles. The eyelid colour can be matched to your filament.
- **Creatures**: reindeer (side eyes, mirrored gaze towards the nose) and, from 1.20, [Easter bunny](https://makerworld.com/en/models/4003081-giant-easter-bunny-55-cm-no-ams) (eyes facing forward, its own realistic eyes and eyelids). The creature and its name are set in the app.
- **Lifelike gaze**: saccades and micro-saccades, breathing pupil, single and double blinks, three moods (calm, normal, lively).
- **8 iris colours** (brown, hazel, green, blue, grey, violet, pink, gold), any custom colour, or a slowly cycling **rainbow**.
- **Glowing nose**: colour, brightness, effects (steady, pulse, blink, flicker, rainbow).
- **GlowEyes web app** (FR/EN): scan the QR code shown on the eye at first start, the page opens by itself (captive portal, or http://192.168.4.1).
- **Private by default** (1.11 and later): anyone on your WiFi used to be able to open the app, change the settings or load another program. Now you must be in front of the creature: each phone types once a 6-digit code shown on the eyes. No account, and the check never goes through the Internet. [Why and how](docs/GUIDE.md#why-a-code).
- **Schedule**: up to 6 time slots with week days and time zone. Time comes from the internet (home WiFi) or from the phone. Between slots, the creature deep-sleeps when nothing can reach it.
- **Home Assistant**: home WiFi and MQTT are set in the app; MQTT discovery creates lights, buttons, selects, numbers, a schedule switch and a firmware update entity.
- **Online updates** from this repository's GitHub releases (app or Home Assistant), optional automatic updates (off by default), or upload an official `.bin` from the browser.
- **Signed firmware** (1.12 and later): over the air, the board only accepts files signed by the workshop. Your own builds go through the USB port.

- **Optional pack, GlowEyes+** (1.19 and later): more than 20 special eyes, animated moods, and the "Another creature" setting to fit your own models. [What is in it](https://3dprintmyidea.fr/gloweyes/licence/?l=en). The free version keeps all the features above. The code of the pack is not in this repository.

## Boards

| PlatformIO env | Board | Notes |
|---|---|---|
| `supermini` | ESP32-S3 Super Mini or any ESP32-S3 | recommended, fastest |
| `xiao_c3` | Seeed XIAO ESP32-C3 | single core, about 25 frames/s, smooth |
| `xiao_s3` | Seeed XIAO ESP32-S3 | as fast as the Super Mini |
| `esp32` | classic ESP32 DevKit (WROOM) | frame drawn in bands (less RAM), larger board |

Designed to run from a **USB power bank** (power bank mode on by default, so it never switches itself off).

Pins, screen rotation, mirroring and default name are in [`src/config.h`](src/config.h). Each device creates its own random hotspot password on first start (set `PA_MDP` to force one).

## Build and flash

**Easiest**: the [one-click install page](https://3dprintmyidea.fr/gloweyes/en/) (PC or Mac, Chrome or Edge). It always installs the latest release.

To build it yourself:

```
pip install platformio
pio run -e xiao_c3 -t upload
```

Or flash by hand the `…-<board>-complete.bin` file of a [release](../../releases/latest) at address `0x0` from your browser with [Espressif's web tool](https://espressif.github.io/esptool-js/) (step by step in the [build guide](docs/GUIDE.md#3-flashing-the-board)).

On first power-up each screen shows a green arrow and the letter L (left) or R (right), G / D in French, both until the app has been opened once: adjust `ROTATION_G/D`, `SENS_G/D` and `PIN_CS_G/D` if needed.

## Releases

Each release holds, per board:

- `gloweyes-<board>-complete.bin`: **first flash of a new board**, at address `0x0` (bootloader, partitions and program).
- `gloweyes-<board>.bin`: signed program only, for updates from the app. Not for a new board.

Plus `gloweyes.json` (version and notes, checked once a day by each creature).

## Credits

Designed for the *Rentier 75cm NoAMS* reindeer by O.HA 3D on MakerWorld. The reindeer model itself is **not** part of this repository: get it from its author and respect its licence. Firmware by 3DPrint My Idea.

---

## En français

Yeux animés pour créatures imprimées en 3D (un renne, un [lapin de Pâques géant](https://makerworld.com/en/models/4003081-giant-easter-bunny-55-cm-no-ams) depuis la 1.20, d'autres à venir) : deux écrans ronds GC9A01, une LED WS2812B facultative dans le nez, un ESP32 et une batterie externe USB dans la tête, et une appli web sur le téléphone par le WiFi de la créature (« GlowEyes »). Rien à installer, aucun cloud.

**⚡ [Installation en un clic](https://3dprintmyidea.fr/gloweyes/)** : les pièces, le câblage et un bouton d'installation sur une seule page, depuis un PC ou un Mac avec Chrome ou Edge.

**👉 [Guide de montage en français](docs/GUIDE_FR.md)** : matériel, câblage, installation du programme depuis le navigateur, appli, intégration des yeux.

**En option, GlowEyes+** (1.19 et plus) : plus de 20 regards spéciaux, des humeurs animées et le réglage « Autre créature » pour équiper vos propres modèles. [Ce qu'il contient](https://3dprintmyidea.fr/gloweyes/licence/?l=fr). La version gratuite garde toutes ses fonctions. Le code du pack n'est pas dans ce dépôt.

GlowEyes vous a servi ? Vous pouvez [offrir un café à l'atelier sur Ko-fi](https://ko-fi.com/3dprintmyidea) : il finance les écrans de test et les prochaines créatures.

L'appli règle la créature (renne ou lapin) et son nom, les yeux (8 teintes, couleur libre ou arc-en-ciel, style réaliste, manga ou chibi, couleur des paupières, caractère du regard), le nez, la programmation horaire, le WiFi maison et Home Assistant (MQTT, découverte automatique), et installe les mises à jour publiées ici. Sur le WiFi de la maison, il faut être devant la créature pour en prendre le contrôle : un code affiché sur les yeux se tape une fois par téléphone, pour qu'un invité ou un voisin ne puisse pas changer les réglages ni installer un autre programme ([pourquoi et comment](docs/GUIDE_FR.md#pourquoi-un-code-)). Aucun compte, et la reconnaissance se fait sans Internet. Cartes : ESP32-S3 Super Mini (conseillée), XIAO ESP32-C3, XIAO ESP32-S3, ESP32 classique. Réglages de câblage dans `src/config.h`.

## License

GlowEyes is released under the [PolyForm Noncommercial License 1.0.0](LICENSE): free for personal, hobby, educational and other noncommercial use. **Selling devices, kits or prints that include GlowEyes requires written permission** from 3DPrint My Idea (https://3dprintmyidea.fr).

GlowEyes est sous licence [PolyForm Noncommercial 1.0.0](LICENSE) : usage personnel, loisir, éducatif et non commercial libre. **Vendre des objets, kits ou impressions qui intègrent GlowEyes demande l'accord écrit** de 3DPrint My Idea (https://3dprintmyidea.fr).

The update screen uses the DejaVu font, under [its own licence](docs/LICENSE-DejaVu.txt). / L'écran de mise à jour utilise la police DejaVu, sous [sa propre licence](docs/LICENSE-DejaVu.txt).
