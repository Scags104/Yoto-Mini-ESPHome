# Admin Page

`http://yoto.local:8080` (or the Yoto's IP), also the **Visit** link on Home Assistant's
device page. Log in with `yoto_admin_user` / `yoto_admin_password` from `secrets.yaml`.

| Page | What's there |
| --- | --- |
| Overview | Player, volume, battery, charging, Wi-Fi, storage, all sensors |
| Backup | Download or restore all settings plus `cards.txt` and `stations.txt` |
| Display | Theme, menu style, clock, screen, night mode |
| Sound | Volume, volume limits, headphone boost |
| Power & Battery | Charge limit, auto power-off |
| Wake clock | Wake clock, bedtime, wake time, wake sound |
| Cards | Offline cards mode, card removed |
| Bluetooth | Bluetooth, away mode |
| Other | Every other setting |
| Files | Browse, upload, download, delete, new folder, play |
| Radio stations | Edit `stations.txt` |
| Offline cards | Edit `cards.txt`, with **Add last scanned card** |

## Backup and restore

- **Download** saves one `.json` file: every setting plus `cards.txt` and `stations.txt`.
- **Restore** loads it back – onto the same Yoto, or onto a second one to set it up the same.
  Settings the other Yoto doesn't have are skipped.
- Audio files aren't included – copy those with the file manager.
