# Updating

1. Read the [release notes](https://github.com/Scags104/Yoto-Mini-ESPHome/releases) for
   anything to do before or after.
2. On `ref: stable` there's nothing to change. If you pinned a version, change `ref:`.
3. ESPHome dashboard → **Install → Wirelessly**. A bad update rolls back automatically.

Settings, saved positions and the storage are kept. The installed version shows on Home
Assistant's device page and in the menu under **Info → Firmware**.

## Which version (`ref:`)

| `ref:` | You get |
| --- | --- |
| `stable` (default) | The newest release, every time you install |
| `v1.1.0` (a release tag) | That version, until you change it |
| `main` | The development version – untested, shown as `dev` |

ESPHome checks GitHub at most once a day (`refresh: 1d`). To get a release straight away,
install once with `refresh: always`.

## Customising

Anything in your `yoto.yaml` is merged over the package – no fork needed:

```yaml
logger:
  level: INFO
```

## Installing away from home

The Yoto only knows your home Wi-Fi. To update elsewhere, make a phone hotspot with the
**same name and password** (2.4 GHz), join it with your laptop, and upload the OTA file:

```bash
esphome upload yoto.yaml --device <yoto-ip> --file yoto.ota.bin
```
