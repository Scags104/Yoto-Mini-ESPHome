# Installing

The first install needs the Yoto opened and flashed over serial. After that, every update
is over Wi-Fi. Step-by-step detail: [README → Installation](https://github.com/Scags104/Yoto-Mini-ESPHome#installation).

## You need

- A Yoto Mini (board config #04), opened to the main board
- A **3.3 V** USB-to-serial adapter, fine wire or pogo pin, soldering iron, multimeter
- ESPHome **2026.11.0** or newer, and `esptool` v5 (`pipx install esptool`)
- Music Assistant **2.10.7** or newer, if you use it
- Internet access for the build (it downloads the components, sounds, fonts and amp files)

The USB-C port only charges – it can't be used for flashing.

## Steps

1. **Serial:** the 5-pad header at the top of the board is GND, EN, TX, RX, GND. Power the
   Yoto from its own USB-C port. GPIO0 isn't on the header – use a wire or pogo pin on the
   module's GPIO0. **GPIO2 must be held low too.**
2. **Download mode** (before *every* esptool command): hold GPIO0 and GPIO2 to GND, tap EN to
   GND, release. The serial monitor shows `boot:0x27 (DOWNLOAD_BOOT…)`.
3. **Back up the stock firmware** – your only way back:
   ```bash
   esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
     read-flash 0x0 0x800000 yoto-stock.bin
   ```
   It must be exactly 8 388 608 bytes.
4. **Config:** in your ESPHome config folder, add `yoto.yaml` (below) and `secrets.yaml`
   (from [`secrets.example.yaml`](https://github.com/Scags104/Yoto-Mini-ESPHome/blob/stable/secrets.example.yaml)).
5. **First flash:** ESPHome dashboard → Install → Manual download → **Factory format**, then
   (download mode before each):
   ```bash
   esptool --chip esp32 --port /dev/ttyUSB0 --before no-reset --after no-reset erase-flash
   esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
     write-flash 0x0 firmware.factory.bin
   ```
   Release GPIO0/GPIO2 and tap EN to boot.
6. **Home Assistant:** adopt the device in the ESPHome integration and enable **"Allow the
   device to perform Home Assistant actions"**. For Music Assistant, enable the **Sendspin**
   provider.

## `yoto.yaml`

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

- **Time zone:** change both `timezone:` lines to yours
  ([tz database name](https://en.wikipedia.org/wiki/List_of_tz_database_time_zones), e.g.
  `Europe/London`). It's what the clock uses offline.
- **API key:** `openssl rand -base64 32`.
- **More than one Yoto:** a file per Yoto, each with its own `name`.
- **Amp files** are downloaded automatically from Open Yoto. To use local copies instead:
  ```yaml
  yoto_aw88194:
    firmware: factory_aw88194_fw.bin
    dsp_config: factory_aw88194_cfg_rev04.bin
  ```

## Going back to stock

Download mode, then:
```bash
esptool --chip esp32 --port /dev/ttyUSB0 --baud 115200 --before no-reset --after no-reset \
  write-flash 0x0 yoto-stock.bin
```
The storage (eMMC) contents aren't part of the backup.
