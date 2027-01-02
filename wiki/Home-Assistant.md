# Home Assistant

Enable **"Allow the device to perform Home Assistant actions"** in the ESPHome integration,
or tag scans and events won't arrive.

## Playing things

Use `media_player.play_media` on the Yoto:

| `media_content_id` | Plays |
| --- | --- |
| `storage:///Books/The Hobbit` | A storage folder or file |
| `radio://Classic FM\|http://…` | A stream, with a name for the screen |
| `noise://brown` (`pink`, `white`) | Sleep sounds |
| `http(s)://…` | An MP3/FLAC/WAV URL |

TTS and announcements play over the current audio, ducked by 20 dB.

## Events

| Event | Data |
| --- | --- |
| `tag_scanned` | Card UID (not sent for cards handled from `cards.txt`) |
| `esphome.yoto_card_local` | `tag_id`, `name`, `media` – a `cards.txt` card played locally |
| `esphome.yoto_tag_removed` | `tag_id` |
| `esphome.yoto_button` | `button`: left, right, power, right_knob; `action`: press, long_press, next, previous |
| `esphome.yoto_power` | `action: power_off` |
| `esphome.yoto_toothbrush` | `result`: completed or stopped – when the toothbrush timer ends |

## Actions

| Action | Fields |
| --- | --- |
| `esphome.yoto_show_result` | `success` (bool), `message` – tick or cross on screen after a card |
| `esphome.yoto_play_file` | `path` – play a storage file or folder |

## Entities

| Entity | Type |
| --- | --- |
| Media player | Music Assistant, storage, Bluetooth, URLs |
| Battery, Battery voltage, Charging, USB power | Sensors |
| Charge limit, Auto power-off, Screen timeout | Numbers |
| Screen | Light (backlight) |
| Theme, Menu style, Clock style | Selects |
| Night mode (+ start, end, brightness) | Switch / numbers |
| Maximum volume, Night maximum volume | Numbers |
| Headphone boost, Headphone boost level | Switch / number |
| Wake clock, Wake sound, Bedtime, Wake time | Switches / selects |
| Bluetooth, Bluetooth when away, Bluetooth connected | Switches / binary sensor |
| Settings lock | Switch |
| Offline cards, Card removed | Selects |
| Headphones, Last tag | Binary sensor / text |
| IP, Wi-Fi signal, storage, heap, uptime | Diagnostics |
| Restart, Toothbrush timer | Buttons |

## Music Assistant

Enable the **Sendspin** provider (Music Assistant 2.10.7+); the Yoto appears as a player.
