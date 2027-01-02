# Cards

Every scan goes to Home Assistant as a `tag_scanned` event – unless the card is listed in
**`cards.txt`** (top level of the storage), in which case the Yoto handles it itself.

## `cards.txt`

One card per line: `UID | Name | what to play` (the name is optional). `#` starts a comment.

```
04-A1-B2-C3-D4-E5-F6 | Gruffalo   | /Stories/Gruffalo
04-11-22-33-44-55-66 | Lullaby    | /Music/Lullabies/01 Twinkle.mp3
04-99-88-77-66-55-44 | Classic FM | radio: Classic FM
04-12-34-56-78-9A-BC | My stream  | https://example.com/stream.mp3
04-55-44-33-22-11-00 | Bedtime    | noise: brown
```

| What to play | Example |
| --- | --- |
| A folder (playlist, resumes) | `/Stories/Gruffalo` |
| One file | `/Music/Lullabies/01 Twinkle.mp3` |
| A station from `stations.txt` | `radio: Classic FM` |
| A stream URL | `https://example.com/stream.mp3` |
| Sleep sounds | `noise: brown` / `pink` / `white` |

Paths are written as they are, spaces included – no quotes or `\` needed. Case doesn't
matter. UIDs match with or without dashes.

## Command cards

| Line | Does |
| --- | --- |
| `UID \| Teeth \| cmd: toothbrush` | Starts the toothbrush timer |
| `UID \| Bedtime \| cmd: sleep 30` | Sleep timer, 30 min (`sleep 0` cancels) |
| `UID \| cmd: noise brown` | Sleep sounds |
| `UID \| cmd: volume 40` | Volume 40 % (within the volume limit) |
| `UID \| cmd: stop` | Full stop |

An unknown command shows **Unknown card**.

## Adding cards

- **From the menu:** Storage → open the folder → **Link a card** → scan. Re-linking a card
  moves it.
- **From the admin page:** Offline cards → scan the card → **Add last scanned card** → fill in
  → Save.
- The UID of the last scan is **Last tag** in Home Assistant and on the admin Overview.

## Settings

| Setting | Options |
| --- | --- |
| **Offline cards** | *Always local* (default): listed cards always play from the Yoto. *Only without Wi-Fi*: on Wi-Fi every card goes to Home Assistant. |
| **Card removed** | *Keep playing* (default), *Pause* (same card back = resume), *Stop*. Only for the card that started what's playing; works for Home Assistant cards too. |

## Good to know

- A card played locally sends `esphome.yoto_card_local` instead of `tag_scanned`, so your
  automations can't start something over it.
- A listed card whose target is missing shows **Not found** and goes to Home Assistant instead.
- Cards are ignored while the toothbrush timer runs.
