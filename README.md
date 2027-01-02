# Yoto Mini – Open ESPHome Firmware

Custom [ESPHome](https://esphome.io) firmware that turns a **Yoto Mini** into a fully local,
Home Assistant–integrated kids' audio player: NFC cards, Music Assistant streaming,
Bluetooth from a phone, offline playback from the built-in storage, an on-device menu,
and a colour screen – with no Yoto cloud account involved.

> **About this project.** I'm a software developer, but not a hardware developer – which is
> why this firmware is built together with Claude (Anthropic). Claude handles much of the
> hardware-specific work, such as the drivers for the chips on the board, and helps write the
> code and documentation. I direct the work and check every change before it's released:
> the code is reviewed for security vulnerabilities as well as poor design decisions, and each
> release is tested on a real Yoto Mini. Every release is also compiled automatically by
> GitHub Actions before it's published. Every feature listed below has been tested and is
> working on real hardware.

**Quick reference:** the [wiki](https://github.com/Scags104/Yoto-Mini-ESPHome/wiki) has short
pages for installing, cards, bedtime features, Home Assistant and troubleshooting.

---

## Contents

- [Features](#features)
- [Supported audio formats](#supported-audio-formats)
- [Hardware](#hardware)
- [Controls](#controls)
- [On-device menu](#on-device-menu)
- [Screen](#screen)
- [Home Assistant integration](#home-assistant-integration)
- [Built-in storage](#built-in-storage)
- [Installation](#installation)
- [Offline cards](#offline-cards)
- [Headphone boost](#headphone-boost)
- [Volume limit](#volume-limit)
- [Sleep sounds and sleep timer](#sleep-sounds-and-sleep-timer)
- [Wake clock](#wake-clock)
- [Backup and restore](#backup-and-restore)
- [Configuration notes](#configuration-notes)
- [Development and releases](#development-and-releases)
- [Troubleshooting](#troubleshooting)
- [Restoring the stock firmware](#restoring-the-stock-firmware)
- [Credits](#credits)
- [Disclaimer](#disclaimer)

---

## Features

### Audio
- **Speaker** via the AW88194 smart amp (stock factory DSP setup ported from Open Yoto)
- **Headphones** via the ES8156 DAC, with **automatic speaker/headphone switching**
- **Music Assistant** playback over **Sendspin**, including per-source pause/resume
- **Bluetooth A2DP** – stream from a phone to the Yoto, with track info and phone controls (AVRCP)
- **Local playback** from the built-in eMMC storage (folders play as playlists)
- **Internet radio** straight from the menu – stations listed in `stations.txt` on the storage
- **Chimes** for startup, card scans, power-off, low battery, Bluetooth pairing and connection
- Volume applied in software, so the knob controls speaker and headphones alike
- **Headphone boost** (optional) – lets the knob go past 100 % with headphones in, up to 200 %
- **Volume limit** – a maximum volume, and an optional lower one at night
- **Sleep sounds** – white, pink and brown noise generated on the device (no files, no Wi-Fi)
- Built-in mixer and resampler: chimes play over music; non-44.1 kHz audio is converted

### Cards (NFC)
- CR95HF reader driver (written for this project)
- **Offline cards** – link a card to a storage folder, file or radio station in `cards.txt`
  (or straight from the menu); it plays without Home Assistant or the internet
- Optional **pause or stop when the card is removed**, like the stock Yoto
- **Command cards** – a card can start the toothbrush timer, a sleep timer or sleep sounds,
  set the volume, or stop everything
- Card scans become **Home Assistant tag events** (for Node-RED or automations)
- Card removal event, and an on-screen tick/cross from your automation (`show_result`)

### Controls
- Two rotary knobs decoded in **hardware (ESP32 PCNT)** with a glitch filter – no missed or
  reversed steps on fast spins
- Knob push buttons, power button, two-button **menu gesture**

### Screen (240×240 colour)
- Boot splash while starting up (until Home Assistant and the clock are ready)
- Clock (12-hour, kept by the onboard RTC even without Wi-Fi)
- Now playing: title, artist/track number, cover art, paused state
- Volume overlay, card feedback, Bluetooth pairing screen
- Status bar: headphones, Wi-Fi signal, Bluetooth, battery %/icon
- Screen timeout after inactivity; brightness control
- **Themes:** Bubble (soft pastels), Night Sky (calm navy), Color Blocks (bold colour), and
  Classic (the original look). Switch from the menu, the admin page or Home Assistant.
- **Menu styles:** Tiles, Carousel, List or Compact, or Auto (follows the theme)
- **Clock styles:** Digital, Analog (clock face with hands), Minimal
- **Night mode:** automatically switches to the Night Sky theme and dims the screen between set hours

| Bubble | Night Sky | Color Blocks |
| --- | --- | --- |
| ![Bubble](Screenshots/theme-bubble.png) | ![Night Sky](Screenshots/theme-night-sky.png) | ![Color Blocks](Screenshots/theme-color-blocks.png) |

![Menu styles: Tiles, Carousel, List, Compact](Screenshots/menu-styles.png)
- **Wake clock** ("OK to wake"): a moon from bedtime, a sun at the wake time, optional chime

### Power & battery
- Battery level and voltage (CW2215B fuel gauge), charging state and USB detection (SGM41513)
- Stock charger configuration (ported from Open Yoto)
- **Charge limit** (battery care) – hold the charge at e.g. 80 % while on USB
- **Auto power-off** after inactivity on battery
- **Low-battery** chime at 7 %, automatic power-off at 3 %
- **Sleep timer** (15–60 min), fading out over the last 45 seconds
- **Toothbrush timer**: 4 × 30 s teeth quarters + 15 s tongue, spoken cues, background music,
  countdown screen; from the menu or a Home Assistant button (`esphome.yoto_toothbrush` event)
- Hold the power button for a clean power-off (saves the audiobook position first)

### Web admin page (port 8080)
- **Login** (username/password from `secrets.yaml`)
- **Overview**: player state, volume, battery, charging, Wi-Fi, storage, sensors
- **Settings**: every device setting (display, sound, power, Bluetooth, …) – the same ones
  Home Assistant shows; new settings appear automatically
- **Files**: file manager, plus an in-browser **text editor** for `.txt` files
  (e.g. `stations.txt` via *Radio stations*, `cards.txt` via *Offline cards*)
- **Backup**: download every setting plus `cards.txt` and `stations.txt` as one file, and
  restore it (also onto another Yoto)

### Built-in storage
- eMMC mounted as FAT with long UTF-8 file names
- **Web file manager**: browse, upload (with progress), download, delete (including whole
  folders), create folders, play
- **Resume** where you left off, per book folder
- **Cover art** from `cover.jpg` in the book folder
- Opened from Home Assistant's **"Visit"** link on the device page

### Connectivity
- Wi-Fi with Home Assistant API (encrypted) and encrypted OTA updates
- **Away mode**: Bluetooth turns on automatically after 2 minutes without home Wi-Fi, and off
  again once you're home and no phone is connected
- mDNS discovery for Home Assistant, Music Assistant (Sendspin) and the file manager

---

## Supported audio formats

### Built-in storage

| Format | Extension | Status | Notes |
| --- | --- | --- | --- |
| MP3 | `.mp3` | ✅ Recommended | 44.1 kHz plays without resampling. Supports mid-file resume. |
| FLAC | `.flac` | ✅ Supported | Resumes at the start of the saved track. |
| WAV | `.wav` | ✅ Supported | Resumes at the start of the saved track. |
| Opus | `.opus`, Ogg-Opus `.ogg` | ⚠️ May stutter | Always 48 kHz; decode + resample is heavy for this chip. |
| Ogg Vorbis | `.ogg` | ❌ Not supported | Not included in ESPHome. Skipped with a log message. |
| AAC | `.m4a`, `.m4b`, `.aac` | ❌ Not supported | Not included in ESPHome's decoder. Convert to MP3. |

**Recommended encoding for audiobooks** (mono, 64 kbps, ~28 MB per hour):

```bash
ffmpeg -i input.m4b -ac 1 -ar 44100 -c:a libmp3lame -b:a 64k output.mp3
```

For music, use `-ac 2 -b:a 128k`.

### Streaming sources

| Source | Format |
| --- | --- |
| Music Assistant (Sendspin) | FLAC preferred (PCM fallback), 44.1 kHz / 16-bit / stereo, decoded in internal RAM |
| Bluetooth from a phone | A2DP, received at 44.1 kHz / 16-bit |
| Home Assistant `play_media` URLs | MP3, FLAC, WAV over http(s) |
| Internet radio (`stations.txt`) | MP3 streams (http preferred); `.m3u` / `.pls` links resolved; no AAC or HLS (`.m3u8`) |
| Home Assistant TTS / announcements | Played over the current audio, which is ducked by 20 dB |

### Cover art

`cover.jpg` (also checked: `folder.jpg`, `cover.jpeg`, `cover.png`, `folder.png`) in the book
folder, shown at up to 120×120. The on-device JPEG decoder needs a **baseline, 4:2:0**
JPEG – make covers with:

```bash
convert input.png -resize 240x -sampling-factor 4:2:0 -strip -interlace none -quality 85 cover.jpg
```

(`magick` instead of `convert` on ImageMagick 7.)

---

## Hardware

Tested on **Yoto Mini, board configuration #04** (colour GC9306 screen, single IO expander).
Hardware details come from the Open Yoto project and Adafruit's Yoto work.

| Part | Function | Connection |
| --- | --- | --- |
| ESP32-WROVER-E (N8R8) | MCU, 8 MB flash, 8 MB PSRAM | – |
| ET6416 IO expander | Buttons, power hold, display CS/DC/RST, amp control | I2C `0x20` |
| ES8156 | Headphone DAC | I2C `0x08`, I2S |
| AW88194 | Speaker smart amp | I2C `0x34`, I2S |
| CR95HF | NFC reader | UART1 (GPIO32/33), 57600 8N2 |
| GC9306 | 240×240 TFT | SPI (GPIO23/22), backlight GPIO26 |
| CW2215B | Battery fuel gauge | I2C `0x64` |
| SGM41513 | Charger | I2C `0x1A` |
| PCF8563-compatible | Real-time clock | I2C `0x51` |
| eMMC | Storage | SDMMC 4-bit (GPIO14/15/2/4/12/13) |
| Rotary encoders | Knobs | GPIO39/35 (left), GPIO36/27 (right) |

I2C: SDA GPIO21, SCL GPIO25. I2S: MCLK GPIO0, BCLK GPIO5, LRCLK GPIO18, DOUT GPIO19.

---

## Controls

| Control | Action |
| --- | --- |
| Left knob – turn | Volume (past 100 % with headphone boost on) |
| Right knob – turn | Next / previous track (phone, Music Assistant or storage folder) |
| Either knob – click | Play / pause (per source) |
| Left knob – hold 0.8 s | **Full stop** (any source; also stops the phone over Bluetooth) |
| Right knob – hold 3 s | Bluetooth pairing (3-minute window) |
| Right knob – hold 1 s, menu open | Open a locked Settings |
| Both knob buttons together | Open / close the menu |
| Power button – press | Screen on/off (closes the menu if open) |
| Power button – hold 2 s | Power off (on battery) |

**Play/pause by source:**
- **Bluetooth** – play/pause on the phone
- **Storage** – local pause/resume; when stopped, a click resumes the last book
- **Music Assistant** – pauses and resumes the Music Assistant queue

---

## On-device menu

Open with **both knob buttons together**. Turn either knob to move, **left click = select**,
**right click = back**. Closes after 30 s without input.

```
Menu
├── Library        folders · Resume / Play from start / Play this folder / Link a card
├── Radio          stations from stations.txt, by genre
├── Bedtime        Sleep sounds · Sleep timer · Wake clock · Night mode
├── Toothbrush     2 min 15 s brushing timer
└── Settings       (locked: hold the right knob button to open)
    ├── Sound         Max volume · Headphone boost
    ├── Screen        Brightness · Screen timeout · Theme · Menu style · Clock style · Settings lock
    ├── Connections   Wi-Fi · Bluetooth · Pair a device · Bluetooth when away
    ├── Cards         Offline cards · Card removed
    ├── Power         Auto power-off · Restart · Power off
    └── Info          Firmware, IP, Wi-Fi signal, battery, charging, storage free, uptime, ESPHome
```

**Settings lock** (on by default): a click on Settings shows "Hold right button to open";
hold the right knob button for 1 s to open it. Turn the lock off under Settings → Screen,
on the admin page or in Home Assistant.

---

## Screen

| State | Shown |
| --- | --- |
| Idle | Large clock, AM/PM and date |
| Playing / paused | Cover art (if any), title, artist or "Track N of M", "Paused" |
| Volume change | Percentage and bar (amber past 100 % with headphone boost) |
| Card scanned | Green tick (with the name for offline cards); then your automation's tick/cross and message |
| Bluetooth pairing | Bluetooth symbol, countdown |
| Status bar | Headphones · Wi-Fi signal · Bluetooth · battery % · battery |

---

## Home Assistant integration

### Entities

| Entity | Type |
| --- | --- |
| Media player | Music Assistant (Sendspin), storage, Bluetooth, HA URLs |
| Battery, Battery voltage | Sensors |
| Charging, Charging state, USB power | Binary sensor / text / binary sensor |
| Charge limit | Number (60–100 %, 100 = off) |
| Auto power-off, Screen timeout | Numbers (minutes, 0 = never) |
| Screen | Light (backlight + brightness) |
| Theme, Menu style, Clock style | Selects |
| Night mode, Night mode start/end, Night mode brightness | Switch / numbers |
| Bluetooth, Bluetooth when away | Switches |
| Settings lock | Switch |
| Bluetooth connected, Bluetooth source | Binary sensor / text |
| Headphones | Binary sensor |
| Maximum volume, Night maximum volume | Number (10–100 %) |
| Headphone boost, Headphone boost level | Switch / number (110–200 %) |
| Wake clock, Wake sound | Switch |
| Bedtime, Wake time | Select (15-minute steps) |
| Last tag | Text sensor |
| Offline cards | Select (Always local / Only without Wi-Fi) |
| Card removed | Select (Keep playing / Pause / Stop) |
| IP address, Wi-Fi signal | Diagnostics |
| Storage size, Storage free | Diagnostics (MB) |
| Heap free, PSRAM free, Uptime | Diagnostics |
| Restart | Button |

### Events

| Event | Data |
| --- | --- |
| `tag_scanned` | Standard Home Assistant tag event (tag ID = card UID, e.g. `04-A1-B2-…`) |
| `esphome.yoto_tag_removed` | `tag_id` |
| `esphome.yoto_card_local` | `tag_id`, `name`, `media` – a card from `cards.txt` started playing locally |
| `esphome.yoto_button` | `button`: `left`, `right`, `power`, `right_knob`; `action`: `press`, `long_press`, `next`, `previous` |
| `esphome.yoto_power` | `action: power_off` |

### Actions

| Action | Fields | Use |
| --- | --- | --- |
| `esphome.yoto_show_result` | `success` (bool), `message` (text) | Show a tick/cross after matching a card |
| `esphome.yoto_play_file` | `path` (e.g. `/Books/The Hobbit`) | Play a storage file or folder |

> Enable **"Allow the device to perform Home Assistant actions"** in the ESPHome integration
> options, or tag scans and events won't reach Home Assistant.

---

## Built-in storage

- **Admin page / file manager:** `http://yoto.local:8080` (or the device IP) – also Home
  Assistant's **Visit** link on the device page. Login required. Port 8081 is used internally
  for audio streams and only accepts connections from the Yoto itself.
- **Folders play as playlists** in file-name order – number chapters `01 …`, `02 …`.
- **Resume:** position saved every 30 s and on pause/stop/power-off, in a hidden `.resume`
  file per folder. Finishing a book clears it.
- **Limits:** listings show the first 300 items; folder playlists take up to 500 tracks.
  Huge folders (e.g. the stock Yoto icon cache) can be removed with *Delete* / *Delete all here*.
- Hidden files (starting with `.`) are not listed.
- **Toothbrush timer sounds:** the spoken cues are built into the firmware from
  `sounds/toothbrush/`; the background music goes on the storage as `/toothbrush/tb_music.mp3`
  (in `storage/toothbrush/` in this bundle).
- **Offline cards:** `cards.txt` at the top level – see [Offline cards](#offline-cards).
- **Radio stations:** upload `stations.txt` to the top level of the storage – one station per
  line as `Genre | Name | stream URL` (genres become submenus) or `Name | stream URL`
  (a starter file is in `storage/stations.txt` in this bundle).

---

## Installation

### What you need

- A Yoto Mini (board config #04), opened to the main board
- A **3.3 V** USB-to-serial adapter, fine wire / pogo pin, soldering iron, multimeter
- ESPHome **2026.11.0** or newer (enforced by `min_version`), and `esptool` v5 (`pipx install esptool`)
- Music Assistant **2.10.7** or newer (Sendspin encryption, required by ESPHome 2026.10)
- Internet access for the ESPHome build: the two stock amp files are downloaded
  automatically (see [Amp files](#amp-files))

### 1. Connect serial and enter download mode

The 5-pad header at the top of the board is **GND, EN, TX, RX, GND**. Find each with a
continuity test against the ESP32 module pins. Power the player from its own USB-C port, not
from the adapter.

On this revision **GPIO0 is not on the header** – use a pogo pin or wire on the module's
GPIO0 pin (find it by continuity). **GPIO2 must also be held low** for a working download mode.

Enter download mode: hold GPIO0 and GPIO2 to GND → tap EN to GND → release. The serial
monitor shows `boot:0x27 (DOWNLOAD_BOOT…)`. Repeat before **every** esptool command.

### 2. Back up the stock firmware

```bash
esptool --chip esp32 --port /dev/ttyUSB0 --before no-reset --after no-reset flash-id
esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
  read-flash 0x0 0x800000 yoto-stock.bin
esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
  verify-flash 0x0 yoto-stock.bin
```

The file must be exactly 8 388 608 bytes. **Keep it safe** – it's your way back to stock.

### 3. Set up the ESPHome config

The firmware is an ESPHome **remote package**: your config is a short file that pulls
everything else from this repository at a release tag. Nothing else needs downloading – the
components, sounds, pictures, fonts and amp files are all fetched by the build.

In your ESPHome config folder, create two files:

**`yoto.yaml`** – copy [`yoto.yaml`](yoto.yaml) from this repo:

```yaml
substitutions:
  name: yoto
  friendly_name: yoto

packages:
  yoto:
    url: https://github.com/Scags104/Yoto-Mini-ESPHome
    ref: stable
    files: [yoto-mini.yaml]
    refresh: 1d

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password

api:
  encryption:
    key: !secret yoto_key

yoto_storage:
  username: !secret yoto_admin_user
  password: !secret yoto_admin_password

time:
  - id: !extend rtc
    timezone: America/New_York
  - id: !extend ha_time
    timezone: America/New_York
```

**`secrets.yaml`** – from [`secrets.example.yaml`](secrets.example.yaml): your Wi-Fi, an API
key (`openssl rand -base64 32`) and a username/password for the admin page.

`ref:` chooses which version you get:

| `ref:` | You get |
| --- | --- |
| `stable` (default) | The newest release, every time you install. |
| `v1.0.1` (a release tag) | That version, until you change it. See [Releases](https://github.com/Scags104/Yoto-Mini-ESPHome/releases). |
| `dev` | The development version: untested changes, shown as version `dev`. |

ESPHome checks GitHub for changes at most once a day (`refresh: 1d`). To pick up a release
straight away, install once with `refresh: always`.
To run more than one Yoto, give each its own file with a different `name`.

**Time zone:** change both `timezone:` lines to yours, using its
[tz database name](https://en.wikipedia.org/wiki/List_of_tz_database_time_zones) – e.g.
`Europe/London`, `America/Los_Angeles`, `Australia/Sydney`. The Yoto uses it whenever Home
Assistant isn't connected (offline, and for the first moments after starting), so with the
wrong one the offline clock and night mode are off by hours. Daylight saving is handled
automatically.

#### Amp files

The speaker amp (AW88194) needs two stock Yoto files: `factory_aw88194_fw.bin` (2036 bytes)
and `factory_aw88194_cfg_rev04.bin` (924 bytes). They aren't part of this project. Instead,
the build downloads them from [Open Yoto](https://github.com/tensorfish/open-yoto)
(`firmware/components/aw88194/`), pinned to one commit and checked against the known stock
files, and caches them – so there's nothing to do.

If the download isn't possible (offline build, or the files ever move), download the two
files yourself, put them next to `yoto.yaml`, and point the amp at them:

```yaml
yoto_aw88194:
  firmware: factory_aw88194_fw.bin
  dsp_config: factory_aw88194_cfg_rev04.bin
```

If either file is missing, the wrong size or doesn't match, the build stops straight away
with a message saying which file and how to fix it.

### 4. First flash (serial)

In the ESPHome dashboard: **Install → Manual download → Factory format**. Then, entering
download mode before each command:

```bash
esptool --chip esp32 --port /dev/ttyUSB0 --before no-reset --after no-reset erase-flash
esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
  write-flash 0x0 firmware.factory.bin
```

Release GPIO0/GPIO2 and tap EN to boot.

### 5. Every update after that

1. Check the [release notes](https://github.com/Scags104/Yoto-Mini-ESPHome/releases) for
   anything to do before or after updating.
2. On `ref: stable` there's nothing to change. If you pinned a version, change `ref:` to the
   new one (e.g. `ref: v1.1.0`).
3. Install over Wi-Fi from the ESPHome dashboard (**Install → Wirelessly**). Bootloader
   rollback is enabled, so a bad update reverts automatically.

The Home Assistant device page shows the installed version (e.g. *Firmware: 1.1.0*).
Settings, saved values and the storage contents are kept across updates.

**Customising:** anything in your `yoto.yaml` is merged over the package, so you can change or
add to any part of it without forking – e.g. a different log level:

```yaml
logger:
  level: INFO
```

### 6. Home Assistant & Music Assistant

- Adopt the device in Home Assistant's ESPHome integration and enable **"Allow the device to
  perform Home Assistant actions"**.
- Enable the **Sendspin** provider in Music Assistant – the Yoto appears as a player.

---

## Offline cards

Cards listed in `cards.txt` (top level of the storage) play straight from the Yoto, with no
Home Assistant or internet needed (radio still needs Wi-Fi). Cards that aren't listed go to
Home Assistant as before.

The **Offline cards** setting (menu → Settings → Cards, admin page → Cards, or Home Assistant) picks
when `cards.txt` is used:

| Mode | On Wi-Fi | No Wi-Fi |
| --- | --- | --- |
| **Always local** (default) | Listed cards play locally; no tag event | Listed cards play locally |
| **Only without Wi-Fi** | Every card goes to Home Assistant as a normal tag scan | Listed cards play locally |

```
# Card UID | Name | what to play
04-A1-B2-C3-D4-E5-F6 | Gruffalo | /Stories/Gruffalo
04-11-22-33-44-55-66 | Lullaby | /Music/Lullabies/01 Twinkle.mp3
04-99-88-77-66-55-44 | Classic FM | radio: Classic FM
04-12-34-56-78-9A-BC | My stream | https://example.com/stream.mp3
```

- **What to play:** a folder (plays as a playlist and resumes where it left off), a single
  file, `radio: <name>` for a station in `stations.txt`, a stream URL, or
  `noise: brown` / `pink` / `white` for sleep sounds.
- **Command cards** do something instead of playing:

  | Line | Does |
  | --- | --- |
  | `UID \| Teeth \| cmd: toothbrush` | Starts the toothbrush timer |
  | `UID \| Bedtime \| cmd: sleep 30` | Sleep timer for 30 minutes (`sleep 0` cancels it) |
  | `UID \| cmd: noise brown` | Sleep sounds (same as `noise: brown`) |
  | `UID \| cmd: volume 40` | Sets the volume to 40 % (still within the volume limit) |
  | `UID \| cmd: stop` | Full stop, like holding the left knob |

  Removing a command card does nothing (except for sleep sounds, which follow *Card removed*).
- **Paths are written as they are**, spaces included: `/Main Folder/Sub Folder`. No quotes or
  `\` escapes are needed (they're accepted and ignored if you add them). Upper/lower case
  doesn't matter.
- **Name** is optional (`UID | what to play` works too); it's shown on screen when the card
  is scanned. UIDs match with or without dashes, in any case.
- **Linking from the menu:** Library → open a folder → *Link a card* → scan the card. The line
  is added to `cards.txt` for you (scanning an already-linked card moves it to the new folder).
- **Linking from the admin page:** *Offline cards* opens `cards.txt` in the editor. Scan a
  card, press *Add last scanned card*, fill in the name and what to play, then *Save*.
  The UID is also shown as **Last tag** in Home Assistant and on the Overview page.
- **Card removed** (menu → Settings → Cards, admin page → Cards, or Home Assistant):
  - *Keep playing* (default): nothing happens.
  - *Pause*: pauses; putting the **same card** back resumes.
  - *Stop*: full stop, like holding the left knob.

  This works for Home Assistant cards too. It only applies to the card that started what's
  playing: if you started something else from the menu or Bluetooth since, removing the card
  does nothing.
- When a listed card plays locally, it **doesn't** send the normal `tag_scanned` event, so Home Assistant or Node-RED
  can't start something else over the local playback. Instead they send
  `esphome.yoto_card_local` (`tag_id`, `name`, `media`) for logging, and update **Last tag**.
  If a listed card's target is missing, the normal tag event is sent instead.
- If a listed folder, file or station is missing, the screen shows **Not found** and the log
  says which.
- Cards are ignored while the toothbrush timer runs.
- **Testing without Wi-Fi:** menu → Settings → Connections → **Wi-Fi** → Off (asks to confirm). Home
  Assistant, the admin page and Music Assistant are unreachable until you turn it back on in the
  same menu, or restart the Yoto (Wi-Fi is always on after a restart). With *Bluetooth when
  away* on, Bluetooth switches on after 2 minutes without Wi-Fi, as it would away from home.

---

## Headphone boost

Turn on **Headphone boost** (menu → Settings → Sound, the admin page's Sound page, or Home Assistant).
With headphones in and the volume at 100 %, keep turning the left knob to go past 100 %; the
screen shows the boost in amber. Turning back down steps the boost off first, then lowers the
volume as normal.

- Each 10 % step adds 2 dB, so 200 % is +20 dB over normal.
- Up to about 130 % stays clean. Above that it gets louder, but very loud tracks can crackle; if
  one does, back off a step or two.
- **Headphone boost level** sets how far the knob can go (110–200 %).
- The speaker isn't affected, and the boost resets when headphones are unplugged or the volume
  drops below 100 %.
- Kids' headphones often have their own volume limiter (about 85 dB), which caps how loud they
  get whatever the setting.

Please mind young ears: 200 % is a big jump over the normal maximum.

---

## Volume limit

**Maximum volume** (menu → Settings → Sound, admin page → Sound, or Home Assistant) caps the volume
from every source: the knob, Home Assistant, Music Assistant and Bluetooth. Anything asking
for more is turned down to the limit. **Night maximum volume** is a lower cap while night
mode is on; when night mode starts, a louder volume is turned down to it. 100 % means no
extra limit.

With a maximum below 100 %, the headphone boost can't be reached (the knob never gets to 100 %).

---

## Sleep sounds and sleep timer

**Sleep sounds** are generated on the Yoto itself, so they need no files or Wi-Fi and never
end: **brown** (deep, like a waterfall – usually the most restful), **pink** (like steady
rain) and **white** (bright, like a fan). Start them from the menu (*Bedtime → Sleep sounds*), a card
(`noise: brown`), or Home Assistant (play media `noise://brown`). They fade in over 2 seconds;
next/previous track (on the Yoto or in Home Assistant) changes the colour.

The **sleep timer** (menu → *Bedtime → Sleep timer*, or a `cmd: sleep 30` card) now fades the volume out
over its last 45 seconds, then stops playback and puts the volume back for next time.
Setting or cancelling the timer during the fade restores the volume straight away.

---

## Wake clock

An "OK to wake" clock for little ones. With **Wake clock** on (menu → Bedtime, admin page →
Wake clock, or Home Assistant):

- from **Bedtime** the screen shows a moon and *Time to sleep*;
- at the **Wake time** it changes to a sun and *Good morning!* for an hour, with a gentle
  chime if **Wake sound** is on;
- otherwise it's the normal clock.

The screen stays on during both (dimmed by night mode, if that's on), and sleep sounds can
play over the moon. Since the screen stays on all night, use the Yoto on USB power: on battery,
auto power-off still applies.

---

## Backup and restore

On the admin page, **Backup** downloads one file with every setting (the same ones Home
Assistant shows) plus `cards.txt` and `stations.txt`. **Restore** loads such a file back –
onto the same Yoto after a reset, or onto a second one to set it up the same way. Settings the
other Yoto doesn't have are skipped. The audio files themselves aren't included; copy those with
the file manager.

---

## Configuration notes

- **Bluetooth component** is pinned: `github://cociweb/a2dp-sink@691570c62c0a07f0bb7acee24fd4a7ffede6bd52`.
  It needs `include_builtin_idf_components: [esp_coex]` under `esp32 → framework → advanced`.
- **`advertise_web_ui: true`** (on `yoto_storage`) powers the "Visit" link. Don't also declare
  an `mdns: services:` entry for port 8080.
- **Charge limit** only switches charging off/on (5-point hysteresis); it never changes the
  charge voltage.
- **Sendspin artwork** is configured and will display once Music Assistant sends artwork.
- Fonts are downloaded from Google Fonts at build time; components, sounds, pictures and the
  amp files from GitHub. The first build needs internet; later builds use ESPHome's cache.

---

## Development and releases

### Repository layout

```
yoto-mini.yaml       the package – the whole device config
yoto.yaml            the short config users copy (ref: stable, the latest release)
dev.yaml             for working on the repo: same package, local components and files
secrets.example.yaml
components/          custom components (loaded from git at the release tag)
sounds/ images/      chimes, toothbrush cues and pictures (downloaded at the release tag)
storage/             example files for the Yoto's storage (stations.txt, toothbrush music)
wiki/                the wiki pages (published by a workflow on release)
CHANGELOG.md
release.sh
```

### Working on it

Clone the repo, add a `secrets.yaml` (it's git-ignored), and build **`dev.yaml`**. It uses the
same `yoto-mini.yaml` but takes the components, sounds and pictures from your clone, so changes
can be tested before they're pushed. Copy or link the clone into your ESPHome config folder (or
point the dashboard at it) and install `dev.yaml` as usual.

Every push and pull request is checked by GitHub Actions: the config is validated and the full
firmware compiled.

### Making a release

1. Add a `## vX.Y.Z` section at the top of `CHANGELOG.md` (what changed, and anything users
   must do) and commit it.
2. Run `./release.sh X.Y.Z` on `dev`. It pins the package to `vX.Y.Z`, commits, tags, moves
   the `stable` branch to the tag, then sets `dev` back to development.
3. Push: `git push origin dev vX.Y.Z stable`.

`stable` only ever points at the latest release tag; nothing else should be committed to it.

The tag triggers a workflow that checks the released config builds straight from GitHub (as
users will) and publishes the GitHub release with the changelog section as its notes.

---

## Troubleshooting

| Symptom | Fix |
| --- | --- |
| `esptool` can't talk to the flash (`ff`/`00`) | Hold **GPIO2** low as well as GPIO0 when entering download mode. |
| Music Assistant can't find the player | `avahi-browse -art \| grep -i yoto` should list `_sendspin._tcp`. Clean Build Files and reinstall. |
| No events / tag scans in Home Assistant | Enable "Allow the device to perform Home Assistant actions". |
| A file won't play | Check the format table; convert to MP3 44.1 kHz. |
| Cover art fails (`Error while decoding`) | Re-make the cover with the ImageMagick command above. |
| Opus stutters | Known limitation – convert to MP3. |
| Knob turns the wrong way | Add `invert: true` to that knob under `yoto_encoder`. |
| Strange behaviour after config changes | ESPHome dashboard → **Clean Build Files**, then Install. |
| Clock is hours off offline, or just after starting | Set `timezone:` in your `yoto.yaml` – see *Time zone* under [Set up the ESPHome config](#3-set-up-the-esphome-config). |
| Reboots every ~15 minutes when offline | Fixed: ESPHome restarts a device by default after 15 minutes without Wi-Fi or Home Assistant; both timeouts are now off (`reboot_timeout: 0s`). |
| Playback glitchy right after an update | Reboot once; check Wi-Fi signal (better than about -70 dBm). |
| A setting's new range doesn't show after an update | The device is still on the old build – Clean Build Files, reinstall, and check the compile time on the HA device page. |

---

## Restoring the stock firmware

Enter download mode and write your backup:

```bash
esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
  write-flash 0x0 yoto-stock.bin
```

The eMMC contents are not part of the flash backup.

---

## Credits

- **[Open Yoto](https://github.com/tensorfish/open-yoto)** – hardware research, pin maps,
  AW88194 amp, CR95HF and charger sequences
- **Adafruit** – Yoto Mini reverse engineering, ES8156 and display setup
- **[ESPHome](https://esphome.io)** – firmware framework, Sendspin, audio pipeline
- **[cociweb/a2dp-sink](https://github.com/cociweb/a2dp-sink)** – Bluetooth A2DP sink component
- **[Music Assistant](https://music-assistant.io)** – Sendspin streaming
- **Claude (Anthropic)** – co-developed the custom components, configuration and documentation

---

## Disclaimer

Not affiliated with or endorsed by Yoto. Opening the device and replacing its firmware voids
the warranty and is done at your own risk. The stock amp DSP files are Yoto's data and are
**not included** – each build downloads them from Open Yoto; don't redistribute them. Back up your stock
firmware before flashing.
