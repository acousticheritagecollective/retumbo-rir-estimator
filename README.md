# 3D Room Impulse Response Estimator

Estimate the acoustic impulse response of a virtual space from a 3D model, a sound source and one or more receivers. It runs entirely in the browser, from a single HTML file.

By the Acoustic Heritage Collective.

![A room with an open door: ray paths, impulse response and room parameters](docs/room.png)

## What it does

- Imports a 3D model, or turns a point cloud into a closed surface.
- Finds the enclosed volumes, including spaces with an open door or no roof.
- Assigns absorption and scattering to each surface.
- Traces direct and reflected sound, with the speed of sound set by the air temperature.
- Draws the rays and reflections in the 3D viewer.
- Exports impulse responses as WAV, for one receiver or a whole listening grid.

![An amphitheatre with a listening grid on the seats, coloured by sound level](docs/grid.png)

## Install

There is nothing to build or install.

- **On your computer:** open `index.html` in a recent desktop browser with WebGL 2.
- **On a web host:** upload `index.html` to any folder, for example `/estimator/`.
- **On GitHub Pages:** publish the branch that contains `index.html`.

The logo, icon, font, 3D library and sample models are embedded in the file. Models and results stay in your browser and are never uploaded.

## Quick start

1. In **Model**, choose **Import 3D model** or pick a sample. Check that the size in metres is right.
2. Choose a volume from the list. If the space is open, close it with the tools described below.
3. In **Materials**, click a surface and choose its material.
4. In **Positions**, place the source and the receiver.
5. In **Settings**, set the temperature and the stop conditions.
6. Press **Calculate**, then **Export WAV**.

## Preparing the model

### File formats

OBJ, STL, PLY, GLB, DAE, 3MF, 3DS, FBX and USDZ. 3DS and FBX import has not been tested yet.

- The app works in metres with Z up. Use **File units** and **Swap Y and Z** if the model arrives at the wrong size or on its side.
- Textures are ignored. Layer and material names are kept, and common names such as "brick" or "glass" get a matching material.
- The limit is 600,000 triangles. A few thousand is a better target: extra detail slows the calculation and rarely improves it.

### Point clouds

A PLY with points and no faces, such as a phone scan, is wrapped in a closed surface automatically. Doors and other gaps become fully absorbing. Adjust the cell size, minimum points per cell and triangle count, then press **Build surface** again.

### Open and semi-open spaces

**Openness allowed** controls what counts as an enclosed volume. At 0% only sealed rooms are found. The default of 35% suits rooms with open doors and roofless spaces.

A ray that leaves the model is lost, just as if it had met a fully absorbing surface. You can also close a space explicitly:

| Tool | Use it for |
|---|---|
| Close volume | Covering every opening of the selected volume with an absorbing surface |
| Draw a lid | Closing one opening by clicking its corners, then pressing Enter |
| Flat floor, Flat ceiling | Adding a missing floor or ceiling, or levelling an uneven one |
| Add box | Enclosing the model in a box with absorption 1.00 or 0.95 |

### Uneven floors and ceilings in scans

Scanned floors that are flat in reality often come out bumpy. **Flat floor…** and **Flat ceiling…** replace them with one flat surface:

1. The app suggests a height from the most common level of the scan. A yellow plane shows it in the viewer.
2. Adjust it by dragging the arrow, moving the slider or typing Z. The panel shows how much of the existing floor will be flattened.
3. Set **Flatten bumps up to** so that small bumps above the plane are levelled too. The default is 0.10 m.
4. Press **Apply**. The new floor is a single surface, ready for one material.

Everything beyond the plane is removed, so do not use this on domes, slopes or stepped floors that you want to keep.

### Scanned domes

Scan noise tilts the small facets of a dome, which breaks up its focusing. **Smooth dome** fits a sphere to the ceiling, moves the scan onto it and reflects sound as from a smooth curve. It reports how far the original was from a sphere, and changes nothing if the ceiling is not close to one.

To reproduce the flutter echo between a dome and a floor:

1. Apply **Flat floor…**, then **Smooth dome**.
2. Give both hard materials with low scattering, about 0.01 for large smooth surfaces. Scattering quickly weakens flutter.
3. Place the source and the receiver near the centre of the dome.
4. In **Settings**, set **Repeating echoes** to **Fine**.

### Repair and simplify

| Tool | What it does |
|---|---|
| Fill holes | Closes open edges with the material around them, to make the mesh watertight |
| Rebuild shell | Wraps the volume in a new sealed surface, for meshes too broken to repair |
| Merge flat walls | Joins coplanar triangles, so a flat wall can become two triangles |
| Reduce triangles | Simplifies the whole model to a target triangle count |

## Materials

Presets include concrete, brick, stone, marble, plaster, wood, glass, grass, soil, sand, water, carpet and seated audience, plus absorbers at 0.95 and 1.00. Each has absorption in nine octave bands, from 63 Hz to 16 kHz, and one scattering value.

The absorption presets are typical textbook figures and the scattering values are estimates. Replace both with measured data when you have it. Unassigned surfaces use an absorption of 0.10.

## Source and receivers

**Source signals:** Dirac impulse, white noise, loud voice, medium voice and custom. Each has a level per third octave from 20 Hz to 20 kHz, and you can edit every band. The voices follow the ANSI S3.5 speech spectra from 160 Hz to 8 kHz, and are extrapolated outside that range. Dirac and white noise are both spectrally flat, so they give the same impulse response.

**Receiver types:**

- **Single point.**
- **Listening grid:** a rectangle with points every 0.5 to 10 m. It can follow the floor or seating below.
- **Grid on selected surfaces:** points at ear height above the surfaces you choose, such as the seats of a theatre.

Positions can be typed as X, Y and Z, dragged in the viewer or placed by clicking on a surface. A calculation accepts up to 1,500 receivers.

## Settings

| Setting | Default | Notes |
|---|---|---|
| Temperature | 20 °C | Sets the speed of sound |
| Humidity | 50% | Used for air absorption |
| Max. bounces per ray | 1000 | A ray stops here |
| Energy drop | 70 dB | A ray stops after losing this much energy |
| IR length | Automatic | Up to 12 s automatically, or up to 20 s if you set it |
| Rays | Automatic | 15,000 to 400,000, depending on the space |
| Exact reflections up to order | 3 | Lowered automatically when the mesh has many surfaces |
| Repeating echoes (flutter) | Normal | Keeps strong late echoes distinct. Works with up to 50 receivers |
| Receiver radius | Automatic | Size of the sphere that collects rays |

**Estimate time** gives a forecast before you commit to a long calculation. **Calculate** becomes **Cancel** while it runs.

## Results and export

The results panel shows level, G, EDT, T20, T30, C50, C80, D50 and Ts by octave band. Grids are coloured by the parameter you choose.

| Export | Contents |
|---|---|
| Export WAV | One impulse response, 44.1 kHz, 16-bit, mono |
| Export grid (ZIP) | One WAV per receiver, with its coordinates in the file name, plus a CSV |
| Export CSV | Parameters for every receiver and band |
| Screenshot | PNG of the viewer |
| Save session | Model, materials, positions, settings and results in a `.ahc.json` file |

- By default each WAV peaks at −1 dBFS, so levels cannot be compared between files. To keep the differences across a grid, choose **Same gain for the whole grid**.
- With a voice or custom source, the WAV includes the source spectrum. Turn that off in **Settings** for a neutral response.
- The last session is restored when you reopen the app in the same browser. Save a file to keep it safely. Original point clouds are not saved, only the surface built from them.

## Shortcuts

| Key | Action |
|---|---|
| Shift + click | Add to the selection |
| Ctrl/Cmd + Z | Undo |
| Ctrl/Cmd + Shift + Z | Redo |
| H | Hide the selected surfaces |
| Delete | Delete the selected surfaces |
| F | Fit the model in the view |
| Enter, Escape | Finish or cancel a lid |

## How it is calculated

1. **Direct sound and early mirror reflections** are solved exactly with the image source method, including visibility checks.
2. **Repeating echoes** of any order are traced with mirror-only rays. Arrivals that many rays agree on keep their exact time, which preserves flutter.
3. **The remaining late and scattered energy** is estimated by tracing rays in nine octave bands. At each bounce a ray loses the energy the material absorbs, and then reflects or scatters.
4. **Air** follows `c = 331.3 · √(1 + T/273.15)` for the speed of sound and ISO 9613-1 for absorption.
5. **The impulse response** combines the exact arrivals with noise shaped by the traced energy in each band.

### Checks so far

| Check | Result | Reference |
|---|---|---|
| T30 of a 10 × 8 × 5 m room, absorption 0.10, scattering 0.3 | 1.83 s | 1.80 s (Eyring) |
| T30 at 1 kHz measured from an exported WAV | 2.20 s | 2.19 s (app table) |
| Flutter between two parallel planes, detected echoes | within 0.011 ms, 0.05 dB on average | exact image sources |

It has not yet been compared with measurements or with other acoustic software.

## Limitations

- Diffraction and room modes are not modelled. In small rooms, treat results below about 125 Hz as indicative.
- The source and receivers are omnidirectional. There is no binaural or ambisonic output.
- Curved surfaces are treated as flat facets, which can distort focusing. Domes processed with **Smooth dome** are the exception.
- Focusing is geometric, so its strength is overestimated at low frequencies.
- Results depend on the absorption and scattering you assign. Do not use them as the only basis for a design or safety decision.

## Repository contents

```
index.html                 the complete app
docs/                      screenshots
LICENSE                    MIT licence
THIRD_PARTY_LICENSES.txt   licences of the embedded library and font
```

The acoustic engine, mesh tools and interface are readable JavaScript near the end of `index.html`. Only the 3D library is minified.

## Credits

Built with [three.js](https://threejs.org) (MIT) and set in IBM Plex Sans Condensed (SIL Open Font License).

## License

Released under the [MIT License](LICENSE). You may use, change and share it, including commercially, as long as you keep the copyright and licence notice.

The Acoustic Heritage Collective name, logo and icon are not covered by the MIT License. Please replace them if you publish a modified version. The embedded library and font keep their own licences, listed in [THIRD_PARTY_LICENSES.txt](THIRD_PARTY_LICENSES.txt).
