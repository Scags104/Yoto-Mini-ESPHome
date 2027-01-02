# Controls and Menu

## Knobs and buttons

| Control | Action |
| --- | --- |
| Left knob – turn | Volume (past 100 % with headphone boost on) |
| Right knob – turn | Next / previous track (or sleep sound colour) |
| Either knob – click | Play / pause |
| Left knob – hold 0.8 s | **Full stop** – any source, also stops a phone over Bluetooth |
| Right knob – hold 3 s | Bluetooth pairing (3 minutes) |
| Right knob – hold 1 s, menu open | Open a locked Settings |
| Both knob buttons together | Open / close the menu |
| Power button – press | Screen on/off |
| Power button – hold 2 s | Power off (on battery) |

When stopped, a click resumes the last storage book.

## Menu

Open with **both knob buttons together**. Turn to move, **left click = select**, **right
click = back**. Closes after 30 s.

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

**Settings → Connections → Wi-Fi → Off** is for testing offline behaviour. Wi-Fi comes back from the same
item or on any restart.

## Screen

| State | Shown |
| --- | --- |
| Starting | Splash until Home Assistant has sent the time (15 s max offline) |
| Idle | Clock (digital, analog or minimal) |
| Playing | Cover art, title, artist or "Track N of M", "Paused" |
| Volume | Ring gauge with the maximum volume marked (amber = headphone boost) |
| Card | Green tick and name; your automation's tick/cross |
| Wake clock | Moon (time to sleep) or sun (OK to wake) |
| Status bar | Headphones · Wi-Fi · Bluetooth · battery |

## Themes and menu styles

| Theme | Look |
| --- | --- |
| Bubble (default) | Soft pastels, rounded cards, friendly type |
| Night Sky | Calm dark navy with glowing accents |
| Color Blocks | Bold colour blocks and big shapes |
| Classic | The original black screen |

| Menu style | Look |
| --- | --- |
| Auto (default) | Follows the theme: Bubble → Tiles, Night Sky → Carousel, Color Blocks → List, Classic → Compact |
| Tiles | Two-by-two grid of big tiles |
| Carousel | One big card at a time, neighbours peeking in |
| List | Full-width coloured rows; the selected one grows |
| Compact | Six plain rows |

The pages inside Settings (Sound, Screen, Connections, Cards, Power, Info) always use Compact. Change both under **Settings → Screen**, on the admin page or
in Home Assistant. To choose what a freshly flashed device starts with, set these in your
`yoto.yaml`:

```yaml
substitutions:
  default_theme: Night Sky
  default_menu_style: Carousel
```

They only set the starting value. After that, the choice made on the device is kept.

**Night mode** switches to the Night Sky theme and dims the screen between set hours.
