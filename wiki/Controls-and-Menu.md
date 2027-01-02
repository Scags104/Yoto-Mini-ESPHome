# Controls and Menu

## Knobs and buttons

| Control | Action |
| --- | --- |
| Left knob – turn | Volume (past 100 % with headphone boost on) |
| Right knob – turn | Next / previous track (or sleep sound colour) |
| Either knob – click | Play / pause |
| Left knob – hold 0.8 s | **Full stop** – any source, also stops a phone over Bluetooth |
| Right knob – hold 3 s | Bluetooth pairing (3 minutes) |
| Both knob buttons together | Open / close the menu |
| Power button – press | Screen on/off |
| Power button – hold 2 s | Power off (on battery) |

When stopped, a click resumes the last storage book.

## Menu

Open with **both knob buttons together**. Turn to move, **left click = select**, **right
click = back**. Closes after 30 s.

| Item | What's there |
| --- | --- |
| Bluetooth | On/off, pair a phone, Bluetooth when away |
| Storage | Browse folders; Resume / Play from start / Play this folder / **Link a card** |
| Radio | Stations from `stations.txt`, by genre |
| Toothbrush timer | 2 min 15 s with spoken cues |
| Sleep sounds | Brown, pink or white noise |
| Sleep timer | Off, 15, 30, 45, 60 min (fades out at the end) |
| Settings | Screen timeout, auto power-off, brightness, max volume, headphone boost, Wi-Fi, wake clock, offline cards, card removed, theme, clock style, night mode |
| Info | Firmware version, IP, Wi-Fi signal, battery, charging, storage free, uptime, ESPHome version |
| Power | Restart, power off |

**Settings → Wi-Fi → Off** is for testing offline behaviour. Wi-Fi comes back from the same
item or on any restart.

## Screen

| State | Shown |
| --- | --- |
| Starting | Splash until Home Assistant has sent the time (15 s max offline) |
| Idle | Clock (digital, analog or minimal) |
| Playing | Cover art, title, artist or "Track N of M", "Paused" |
| Volume | Percentage and bar (amber = headphone boost) |
| Card | Green tick and name; your automation's tick/cross |
| Wake clock | Moon (time to sleep) or sun (OK to wake) |
| Status bar | Headphones · Wi-Fi · Bluetooth · battery |

Themes: Dark, Light, Night (dim, sleep-friendly), Colourful. **Night mode** switches to the
Night theme and dims the screen between set hours.
