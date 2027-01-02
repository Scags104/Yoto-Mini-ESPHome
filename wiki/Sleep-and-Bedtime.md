# Sleep and Bedtime

## Sleep sounds

Generated on the Yoto – no files, no Wi-Fi, no end.

| Colour | Sounds like |
| --- | --- |
| **Brown** | Deep, like a waterfall – usually the most restful |
| **Pink** | Steady rain |
| **White** | Bright, like a fan |

Start from the menu (**Bedtime → Sleep sounds**), a card (`noise: brown`) or Home Assistant (play
media `noise://brown`). Next/previous track changes the colour. They fade in over 2 s.

## Sleep timer

Menu → Bedtime → **Sleep timer** (15–60 min), or a `cmd: sleep 30` card. The last 45 seconds fade
out; then playback stops and the volume goes back to where it was.

## Wake clock ("OK to wake")

Turn on **Wake clock** (menu → Bedtime, admin page → Bedtime, or Home Assistant).

| Time | Screen |
| --- | --- |
| From **Bedtime** | 🌙 Moon – *Time to sleep* |
| From **Wake time**, for an hour | ☀️ Sun – *Good morning!* (chime if **Wake sound** is on) |
| Otherwise | Normal clock |

Bedtime 17:00–22:30 and wake time 5:00–9:00, in 15-minute steps. The screen stays on
during both, and sleep sounds can play over the moon. **Use USB power overnight** – on
battery, auto power-off still applies.

## Night mode

Between **Night mode start** and **end** (hours), the screen uses the dim Night Sky theme at
**Night mode brightness**, and **Night maximum volume** applies (see
[Volume and Headphones](Volume-and-Headphones)).

## A bedtime setup

- Wake clock on, bedtime 19:00, wake 7:00
- Night mode 19–7, night maximum volume 40 %
- A "Bedtime" card with `noise: brown`, and a story card followed by `cmd: sleep 30`
