# Norulab • Pebble Collection

Fifteen small, standalone Pebble watchfaces. Choose one PBW from the table below. Each has a separate identifier and works offline. The designs are native C interpretations with original geometric artwork and a custom pixel alphabet. There is no JavaScript, companion server, advertising, tracking or network access.

![Pebble Time previews](preview.png)

## Install

Download the PBW for your preferred face on your phone. Open the downloaded file with the Pebble app, confirm installation and choose it as your active face. If your companion app does not open PBW files, use its developer tools to install from file. This is a direct download release.

Each digital display follows the system 12/24-hour preference. The watch redraws once per minute. At launch and on an accelerometer tap, each face runs a short transition and then stops. Monochrome editions use a simplified palette.

| No. | PBW download | Design |
| --- | --- | --- |
| G1 | [Quai 08](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/quai-08.pbw) | Split station board with day of month |
| G2 | [Semaine](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/semaine.pbw) | Weekly timeline, Monday to Sunday |
| G3 | [En marge](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/en-marge.pbw) | Stacked hours and minutes, date on the left |
| G4 | [Balise](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/balise.pbw) | Radar sweep with battery gauge |
| G5 | [Plein jour](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/plein-jour.pbw) | Day and night ring, 24-hour rotation |
| G6 | [Magnetique](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/magnetique.pbw) | Flip-dot display |
| G7 | [Siq](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/siq.pbw) | Canyon, moving caravan and setting sun |
| G8 | [Palmette](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/palmette.pbw) | Fan dial with two hands |
| G9 | [Motel 59](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/motel-59.pbw) | Neon sign with stars |
| G10 | [Echappee](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/echappee.pbw) | Slanted racing numbers |
| G11 | [Eclisse](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/eclisse.pbw) | Bridge and balance wheel |
| G12 | [Impulsion](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/impulsion.pbw) | Minute pulse on a waveform |
| G13 | [Banquise](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/banquise.pbw) | Iceberg and diving orca |
| G14 | [Bauhaus](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/bauhaus.pbw) | Central hours, minutes in the satellite |
| G15 | [Ligne de fuite](https://github.com/Norulab/pebble-collection/releases/download/v1.0.0/ligne-de-fuite.pbw) | Sunset drive and tail lights |

## Build and verification

With Python 3.11, pebble-tool 5.3.0 and Pebble SDK 4.44 installed, run:

```sh
python3 build.py          # all editions
python3 build.py 1 6 14   # selected editions
```

The script generates separate SDK projects in `projects/` and writes the verified PBWs into `dist/`. It verifies ZIP integrity, application UUID, manifests and binaries for aplite, basalt, chalk, diorite, emery, flint and gabbro. Check the release files against SHA256SUMS with `shasum -a 256 -c SHA256SUMS`. All 15 editions were installed and captured on the Pebble Time (basalt) emulator. Physical hardware testing is still pending. Please include model, firmware, edition and a photo when reporting a display issue.

[More watchfaces by Norulab](https://norulab.com/en/watch-faces/) · [MIT license](LICENSE)
