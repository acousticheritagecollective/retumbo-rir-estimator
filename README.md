<picture><source media="(prefers-color-scheme: dark)" srcset="docs/brand/retumbo-logo-white.svg"><img src="docs/brand/retumbo-logo-black.svg" alt="Retumbo, acoustics for the masses" width="460"></picture>

# Retumbo

**Acoustics for the masses.** 3D room impulse response estimator, v.2.2.

Estimate the acoustic impulse response of a virtual space from a 3D model, a sound source and one or more receivers. It runs entirely in the browser, from a single HTML file.

*Retumbo* is Spanish for the deep, rolling echo of a large space.

It is made for spaces with a sound of their own: domes, tunnels, mines, churches, prison cells, reverberation chambers, industrial halls, acoustic mirrors and installations. The aim is an impulse response that keeps what makes each place particular, such as flutter, focusing and resonances. Standard parameters are included as a check.

By the Acoustic Heritage Collective.

![A room with an open door: ray paths, impulse response and room parameters](docs/room.png)

## What it does

- Imports a 3D model, or turns a point cloud into a closed surface.
- Finds the enclosed volumes, including spaces with an open door or no roof.
- Assigns absorption and scattering to each surface.
- Treats domes, vaults, tunnels and mirrors as true curves instead of flat facets.
- Solves low frequencies with the wave equation, for resonances and diffraction.
- Traces direct and reflected sound, with the speed of sound set by the air temperature.
- Draws the rays and reflections in the 3D viewer.
- Exports mono, binaural and Ambisonic impulse responses, for one receiver or a whole listening grid.
- Plays your own audio in the space.
- Maps the sound level on any surface, in total and by third octave.

![An amphitheatre with a listening grid on the seats, coloured by sound level](docs/grid.png)

![An acoustic mirror focusing sound on a receiver](docs/mirror.png)

## Install

There is nothing to build or install.

- **On your computer:** open `index.html` in a recent desktop browser with WebGL 2.
- **On a web host:** upload `index.html` to any folder, for example `/retumbo/`.
- **On GitHub Pages:** publish the branch that contains `index.html`.

The logo, icon, font, 3D library and sample models are embedded in the file. Models and results stay in your browser and are never uploaded.

For when to use each option, tips and five worked cases, see the [user guide (PDF)](docs/User_Guide.pdf).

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

Scanners often miss patches of floor and ceiling. **Fill gaps in the scanned floor and ceiling** closes the ones that are fully surrounded, because sound would otherwise vanish through them and weaken flutter and reverberation. Doors stay open. Turn it off if the space has a real skylight, oculus or pit.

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

### Curved surfaces

Flat facets break up focusing and echoes. The app can make curved surfaces reflect as true curves:

| Tool | Where | Use it for |
|---|---|---|
| Find curves | Model | Clean models. Finds every sphere, cylinder and free-form curve |
| Smooth scanned dome | Model | The ceiling of a scan |
| Smooth selection | Materials | Any selected surface, in any orientation, including scans |

Spheres and cylinders use the exact shape. Free forms, such as elliptical vaults, use interpolated normals. **Best fit** chooses between them and reports the radius and the deviation.

### Scanned domes

Scan noise tilts the small facets of a dome, which breaks up its focusing. **Smooth scanned dome** fits a sphere to the ceiling, moves the scan onto it and reflects sound as from a smooth curve. It reports how far the original was from a sphere, and changes nothing if the ceiling is not close to one.

To reproduce the flutter echo between a dome and a floor:

1. Apply **Flat floor…**, then **Smooth scanned dome**.
2. Give both hard materials with low scattering, about 0.01 for large smooth surfaces. Scattering quickly weakens flutter.
3. Flutter is strongest when the listener is the one who claps: place the receiver about 0.5 m from the source. It remains audible elsewhere, but weaker.
4. In **Settings**, set **Repeating echoes** to **Fine**.

### Repair and simplify

| Tool | What it does |
|---|---|
| Fill holes | Closes open edges with the material around them, to make the mesh watertight |
| Rebuild shell | Wraps the volume in a new sealed surface, for meshes too broken to repair |
| Merge flat walls | Joins coplanar triangles, so a flat wall can become two triangles |
| Reduce triangles | Simplifies the whole model to a target triangle count |

## Materials

Presets include concrete, brick, stone, marble, plaster, wood, glass, grass, soil, sand, water, carpet, seated audience, rock, polished concrete and steel plate, plus absorbers at 0.95 and 1.00. Each has absorption in nine octave bands, from 63 Hz to 16 kHz, and one scattering value.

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
| IR length | Automatic | Up to 20 s automatically, or up to 60 s if you set it |
| Wave calculation | Automatic | Highest frequency solved as waves. See below |
| Rays | Automatic | 15,000 to 400,000, depending on the space |
| Exact reflections up to order | 3 | Lowered automatically when the mesh has many surfaces |
| Repeating echoes (flutter) | Normal | Keeps strong late echoes distinct. Works with up to 50 receivers |
| Receiver radius | Automatic | Size of the sphere that collects rays |

### Wave calculation

Below a limit, the app solves the sound field itself instead of tracing rays. That brings in resonances, diffraction around edges and realistic focusing. The results panel shows the limit that was used.

The cost grows roughly with the fourth power of frequency and with the size of the space, so **Automatic** chooses the limit for you. As a guide, it reaches about 700 Hz in a small room, 250 to 350 Hz in a medium one and 125 to 180 Hz in a chapel or a 45 m tunnel. Very large spaces use rays only unless you choose the finer setting. All receivers of a grid are solved in a single run.

**Estimate time** gives a forecast before you commit to a long calculation. **Calculate** becomes **Cancel** while it runs.

## SPL map

![Level map of a room at 50 Hz, with the pattern of its resonances](docs/spl-map.png)

The **SPL map** tab colours a surface by sound level. It is calculated only when you press **SPL map** above the viewer or **Calculate SPL map** in the tab, and does not need an impulse response.

- **Surface:** a horizontal plane, a vertical section, a plane that follows the floor or seating, or the surfaces you select. Up to 8,000 cells, 0.5 m by default.
- **Level:** by default 0 dB is the direct sound 1 m from the source, for the band shown. In a reverberant space the level can stay above 0 dB, because reflections add up. You can switch to absolute SPL.
- **Bands:** total, total A-weighted, or any third octave from 20 Hz to 20 kHz. Totals are weighted by the source spectrum. Changing the band or the source levels needs no new calculation.
- **View:** automatic or fixed colour range, level lines and the value under the pointer.
- **Export:** image, or CSV with every cell and band.

Low bands use the wave calculation when the space allows it, which shows resonance patterns. Higher bands add energy without interference. Material absorption is given by octave and interpolated to third octaves.

## Results and export

The results panel shows level, G, EDT, T20, T30, C50, C80, D50 and Ts by octave band. Grids are coloured by the parameter you choose.

| Export | Contents |
|---|---|
| Export WAV | One impulse response, 44.1 kHz, 16-bit, in the chosen format |
| Export grid (ZIP) | One WAV per receiver, with its coordinates in the file name, plus a CSV |
| Export CSV | Parameters for every receiver and band |
| Screenshot | PNG of the viewer |
| Save session | Model, materials, positions, settings and results in a `.ahc.json` file |

| Format | Channels | Notes |
|---|---|---|
| Mono | 1 | Omnidirectional |
| Binaural | 2 | For headphones. Uses a rigid sphere as the head, without ears |
| Ambisonics 1st order | 4 | AmbiX (ACN, SN3D). X points where the listener faces |
| Ambisonics 3rd order | 16 | AmbiX. Below the wave limit only the first four channels carry signal |

**Listen** plays the impulse response, or your own audio in the space after **Use my audio…**. For the best result, load a dry recording.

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

1. **Low frequencies** are solved with a finite-difference model of the wave equation, compiled to WebAssembly. Wall absorption varies with frequency, and slanted walls are corrected for the stepped grid.
2. **Direct sound and early mirror reflections** above that limit are exact image sources, including visibility checks.
3. **Repeating echoes** of any order are traced with mirror-only rays. Arrivals that many rays agree on keep their exact time, which preserves flutter. At a sharp focus, their level follows the diffraction limit of each band.
4. **The remaining late and scattered energy** is traced with rays in nine octave bands, together with its direction of arrival.
5. **Air** follows `c = 331.3 · √(1 + T/273.15)` for the speed of sound and ISO 9613-1 for absorption.
6. **The impulse response** joins both parts with a crossover half an octave wide, just below the wave limit.

### Checks so far

| Check | Result | Reference |
|---|---|---|
| T30 of a 10 × 8 × 5 m room, absorption 0.10, scattering 0.3 | 1.83 s | 1.80 s (Eyring) |
| T30 at 1 kHz measured from an exported WAV | 2.20 s | 2.19 s (app table) |
| T30 of a barrel-vaulted hall treated as a true curve, absorption 0.05 | 5.4 to 5.6 s | 5.4 s (Eyring) |
| Wave solver, sound level in free field | within 0.6 dB up to 400 Hz | 1/r law |
| Wave solver, decay of a room mode, aligned and rotated grids | within 2% | modal theory |
| Acoustic mirror, pressure at the focus at 250 Hz | 0.17 to 0.19 | 0.19 (diffraction theory) |
| SPL map against the impulse response at the same point, 500 Hz to 16 kHz | within 0.2 dB | app table |
| Flutter between two parallel planes, detected echoes | within 0.011 ms, 0.05 dB on average | exact image sources |

It has not yet been compared with measurements or with other acoustic software.

## Limitations

- Above the wave limit there is no diffraction, so sound behind obstacles is too weak at mid and high frequencies.
- The source is omnidirectional.
- The SPL map does not apply the diffraction limit at a sharp focus above the wave limit.
- Binaural output has no ears or torso, so front, back and height are hard to tell apart. For personal or measured heads, decode the Ambisonic files with other software.
- Free-form curves are approximate. Scanned walls that are not smoothed still reflect as facets.
- Sound does not pass through walls.
- Results depend on the absorption and scattering you assign. Do not use them as the only basis for a design or safety decision.

## Repository contents

```
index.html                 the complete app
docs/                      screenshots
wave.c                     source of the wave kernel
LICENSE                    MIT licence
THIRD_PARTY_LICENSES.txt   licences of the embedded library and font
```

The acoustic engine, mesh tools, wave solver and interface are readable JavaScript near the end of `index.html`. Only the 3D library is minified, and `wave.c` holds the source of the small WebAssembly kernel.

## Credits

The app opens sessions saved with v.1. Version 1 cannot open every session saved with v.2.

Built with [three.js](https://threejs.org) (MIT) and set in IBM Plex Sans Condensed (SIL Open Font License).

## License

Released under the [MIT License](LICENSE). You may use, change and share it, including commercially, as long as you keep the copyright and licence notice.

The Retumbo and Acoustic Heritage Collective names, logos and icons are not covered by the MIT License. Please replace them if you publish a modified version. The embedded library and font keep their own licences, listed in [THIRD_PARTY_LICENSES.txt](THIRD_PARTY_LICENSES.txt).
