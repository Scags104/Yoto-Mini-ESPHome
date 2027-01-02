# Changelog

## v1.2.0

**New**

- **Themes:** Bubble, Night Sky and Color Blocks, drawn across every screen (clock, now playing,
  menu, volume, cards, Bluetooth, toothbrush timer, wake clock, splash). Classic keeps the
  original look.
- **Menu styles:** Tiles, Carousel, List and Compact, or Auto to follow the theme. Settings and
  Info always use Compact.
- Rounded, anti-aliased fonts (Fredoka and Nunito) and Material Design icons.
- **Tidier menu:** Library, Radio, Bedtime, Toothbrush and Settings. Bedtime holds sleep sounds,
  the sleep timer, the wake clock and night mode; Settings is split into Sound, Screen,
  Connections (Wi-Fi and Bluetooth), Cards, Power and Info. The admin page uses the same groups.
- **Settings lock** (on by default): Settings opens with a 1 s hold of the right knob button; a
  click shows "Hold right button to open". Turn it off under Settings → Screen.
- `default_theme` and `default_menu_style` substitutions set what a freshly flashed device
  starts with.

New Home Assistant entities: Menu style, Settings lock.

**Check after updating:** the Theme select has new options, so the saved theme maps across
(Dark → Bubble, Light → Night Sky, Night → Color Blocks, Colourful → Classic). Pick the one you
want under **Settings → Theme**. Night mode now uses Night Sky instead of the red Night theme.

## v1.1.0

**New**

- **Volume limit:** *Maximum volume*, plus a lower *Night maximum volume* while night mode is on.
  Applies to the knob, Home Assistant, Music Assistant and Bluetooth.
- **Sleep sounds:** brown, pink and white noise generated on the device – from the menu, a card
  (`noise: brown`) or Home Assistant (`noise://brown`).
- **Sleep timer fade:** the last 45 seconds fade out, and the volume is put back afterwards.
- **Wake clock:** a moon from bedtime, a sun at the wake time (with an optional chime).
- **Command cards:** `cmd: toothbrush`, `cmd: sleep 30`, `cmd: noise brown`, `cmd: volume 40`,
  `cmd: stop` in `cards.txt`.
- **Backup and restore** on the admin page: all settings plus `cards.txt` and `stations.txt`.
- **Wiki:** quick-reference pages at
  [github.com/Scags104/Yoto-Mini-ESPHome/wiki](https://github.com/Scags104/Yoto-Mini-ESPHome/wiki).

New Home Assistant entities: Maximum volume, Night maximum volume, Wake clock, Wake sound,
Bedtime, Wake time.

**Check after updating:** nothing changes until you turn the new features on – the volume
limits start at 100 % and the wake clock is off.

## v1.0.5

- The example `yoto.yaml` now sets the time zone (`timezone:` under `time:`), so the clock is
  right offline and straight after starting.

**Do after updating:** add the `time:` block from the README (*Set up the ESPHome config*) to
your `yoto.yaml`, with your own time zone. Without it the Yoto uses the time zone of the machine
that builds it, which is UTC in a default Docker setup.

## v1.0.4

- The start-up screen is back. It was being skipped because its timer started before the
  backlight came on; it now starts when the screen is actually lit, and stays up until Home
  Assistant has sent the time (or 15 seconds offline), so the clock no longer flashes UTC first.
- README: how to set the time zone, so the clock is right when offline too.

**Check after updating:** if your ESPHome runs in Docker without a `TZ` setting, set your time
zone (README → *Set up the ESPHome config* → *Time zone*).

## v1.0.3

- The menu's **Info** page shows the installed firmware version (e.g. *Firmware 1.0.3*).
- Release publishing retries if GitHub's API has a hiccup.

## v1.0.2

- New `stable` branch that always points at the latest release. The example `yoto.yaml` now
  uses `ref: stable`, so installs get the newest release automatically. To stay on a fixed
  version instead, set `ref:` to a release tag such as `v1.0.2`.
- GitHub Actions updated to their Node 24 versions (build checks only).

No firmware changes. If you're on `ref: v1.0.1`, there's no need to update – but switching to
`ref: stable` means future releases arrive without editing your `yoto.yaml`.

## v1.0.1

- Fixes the `get_name() is deprecated` build warnings from the admin page code (the old call
  is removed in ESPHome 2027.5.0, so later ESPHome versions would have failed to build).
- Build checks now use ESPHome 2026.12.3.

Nothing to do when updating: change `ref:` to `v1.0.1` and install.

## v1.0.0

First packaged release. Your `yoto.yaml` is now a short file that loads everything from this
repository at a release tag – see *Set up the ESPHome config* in the README.

**Moving an existing install to the package**

1. Replace your `yoto.yaml` with the short one from the README (keep your `secrets.yaml`).
2. Delete the local `components/`, `sounds/` and `images/` folders and the two amp `.bin`
   files – the build now downloads them.
3. Install once over Wi-Fi as usual. The device keeps its name, entities and settings.

**New since the last unpackaged version**

- Amp files are downloaded from Open Yoto at build time (pinned and checked), so there are no
  files to source by hand. Local files still work as an override.
- Home Assistant shows the installed firmware version.
- No more 15-minute reboots when offline (Wi-Fi and API reboot timeouts off).

**Included**

Offline cards (`cards.txt`, linking from the menu, pause/stop on removal, Always local / Only
without Wi-Fi), Wi-Fi on/off in the menu, headphone boost up to 200 %, toothbrush timer,
built-in storage with admin page, radio, Music Assistant (Sendspin), Bluetooth, on-device
menu, and battery/charge limit.
