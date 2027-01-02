# Storage and Radio

Manage files on the admin page (`http://yoto.local:8080`, or **Visit** on the Home Assistant
device page) – see [Admin Page](Admin-Page).

## Audio formats

| Format | Status |
| --- | --- |
| MP3 | ✅ Recommended (44.1 kHz; resumes mid-file) |
| FLAC, WAV | ✅ Supported (resume at the start of the track) |
| Opus | ⚠️ May stutter |
| Ogg Vorbis, AAC (`.m4a`, `.m4b`) | ❌ Convert to MP3 |

```bash
# audiobooks: mono 64 kbps (~28 MB per hour)
ffmpeg -i input.m4b -ac 1 -ar 44100 -c:a libmp3lame -b:a 64k output.mp3
# music
ffmpeg -i input.m4a -ac 2 -ar 44100 -c:a libmp3lame -b:a 128k output.mp3
```

## Folders

- A folder plays as a playlist in file-name order – number chapters `01 …`, `02 …`.
- **Resume:** saved every 30 s and on pause/stop/power-off; finishing a book clears it.
- **Cover art:** `cover.jpg` (or `folder.jpg`, `cover.png`) in the folder. Must be baseline
  JPEG:
  ```bash
  convert input.png -resize 240x -sampling-factor 4:2:0 -strip -interlace none -quality 85 cover.jpg
  ```
- Listings show 300 items; playlists take up to 500 tracks. Hidden files (`.name`) aren't listed.

## Special files (top level)

| File | For |
| --- | --- |
| `cards.txt` | Offline and command cards – see [Cards](Cards) |
| `stations.txt` | Radio stations |
| `/toothbrush/tb_music.mp3` | Toothbrush timer background music |

## Radio

`stations.txt`, one station per line – `Genre | Name | stream URL` (genres become submenus)
or `Name | stream URL`. Edit it on the admin page's **Radio stations** page.

MP3 streams work best; `.m3u` and `.pls` links are resolved. AAC and HLS (`.m3u8`) aren't
supported.
