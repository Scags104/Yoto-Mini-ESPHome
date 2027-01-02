# Troubleshooting

| Symptom | Fix |
| --- | --- |
| `esptool` reads `ff`/`00` from the flash | Hold **GPIO2** low as well as GPIO0 for download mode |
| No serial port over USB-C | Expected – the USB-C port only charges; use the serial pads |
| Music Assistant can't find the player | `avahi-browse -art \| grep -i yoto` should list `_sendspin._tcp`; Clean Build Files and reinstall |
| No tag scans or events in Home Assistant | Enable "Allow the device to perform Home Assistant actions" |
| A file won't play | Check the format ([Storage and Radio](Storage-and-Radio)); convert to MP3 44.1 kHz |
| A card shows **Not found** | The path or station in `cards.txt` doesn't match – relink it from the menu |
| Cover art fails | Re-make it as a baseline JPEG ([Storage and Radio](Storage-and-Radio)) |
| Opus stutters | Known limit – convert to MP3 |
| Knob turns the wrong way | Add `invert: true` to that knob under `yoto_encoder` |
| Clock is hours off offline or after starting | Set `timezone:` in `yoto.yaml` ([Installing](Installing)) |
| Volume won't go above a level | Check **Maximum volume** / **Night maximum volume** |
| Headphone boost won't engage | Volume must reach 100 % – check the volume limit |
| Wake clock screen turns off overnight | The Yoto powered off on battery – use USB power |
| New setting range doesn't show after updating | Still on the old build: Clean Build Files, reinstall, check the compile time on the device page |
| Strange behaviour after config changes | ESPHome → **Clean Build Files**, then Install |
| Build error "has no member named …" after updating | An old copy of the components is cached – delete `.esphome/external_components` in the ESPHome config folder and install again |
| Build error about the amp files | The download failed – see *Amp files* in [Installing](Installing) |

For anything else, open an [issue](https://github.com/Scags104/Yoto-Mini-ESPHome/issues) with
the ESPHome log from when it happens.
