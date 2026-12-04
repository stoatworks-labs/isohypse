# isohypse

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. It has been loaded into
> **Resolume Arena 7.28.1 on macOS** and driven there over Arena's REST API: both plugins
> register, every one of the source's controls changes Arena's output, Sweep Bars follows
> Arena's own tempo, and the Over at Mix 0 hands back its clip bit for bit. **Arena 7.29 on
> the Mac** has since listed and recalled all ten of v0.1.1's presets over REST, and drawn
> each one there for a contact sheet. On Windows the fleet's Arena gate ran a build of v0.1.0
> in **Resolume Arena 7.27.1**, on software rendering: 15 checks passed, none failed, and
> every testable control but Spin changed the picture. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 10 presets exactly; the gate passed 15 checks and failed none (2 skipped).
> Everything else below is measured by an offline harness that drives the real plugin
> classes in a headless GL context on this Mac's GPU: a ramp crosses **exactly** the number
> of contours it should, each **within 0.013 px** of where the arithmetic puts it; a contour is the same width,
> **within 3%**, on slopes eight times apart; every contour's strength behind the sweep
> matches the CPU's own model of the sweep **within 0.0005**, in all five modes; and
> Everest, the Mariana Trench, Olympus Mons, Hellas, Maxwell Montes and the Moon's far-side
> highlands are at their heights, and where the globe and the map put them. `ihtest
> --negative` re-runs the checks against five deliberately wrong models and
> `tools/mutate.sh` changes one character of the shipped shaders and code thirteen times;
> every one is caught. A control sweep fails if any parameter does nothing.

Contour lines of real worlds, for Resolume Arena/Avenue, swept through by a line climbing
from the lowest ground to the highest: the Moon, Mars, Earth and the rest of the rocky
solar system from their missions' own height maps, twenty-two places on Earth, a world it
makes up, or your clip. Two FFGL plugins: **SW Isohypse**, a source, and **SW Isohypse
Over**, an effect that draws the same over the clip or reads the clip itself as the map.

An isohypse is a line of equal height. It is the proper word for a contour, and it was
free.

The [project page](https://stoatworks-labs.com/software/isohypse/) has the downloads, the [user guide](https://stoatworks-labs.com/software/isohypse/guide/) and the video.

![Four frames: the Moon as a globe in white contours on black with an orange sweep line climbing through its basins; Earth as a survey map with green land, blue sea, brown contours and hill-shading; the Everest massif as a pen plot on cream paper, the sweep outlining the summit ridge in red; and a video clip of a circuit board turned into white contour lines over the dimmed picture](docs/hero.png)

<sub>Rendered by the plugin's offline harness (`ihtest`), not captured from Resolume. The
Moon at the defaults; Earth in Survey with tints and shade; Everest in Plotter with a
little Wobble; the Over on Resolume's own *Beat 003* clip.</sub>

<!-- downloads:start -->

## Download

**[v0.1.0](https://github.com/stoatworks-labs/isohypse/releases/tag/v0.1.0)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`isohypse-0.1.0-macos-universal.dmg`](https://github.com/stoatworks-labs/isohypse/releases/download/v0.1.0/isohypse-0.1.0-macos-universal.dmg) | 82 MB |
| Universal (Apple Silicon + Intel) · .zip archive | [`isohypse-macos-universal.zip`](https://github.com/stoatworks-labs/isohypse/releases/latest/download/isohypse-macos-universal.zip) | 82 MB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`isohypse-0.1.0-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/isohypse/releases/download/v0.1.0/isohypse-0.1.0-windows-x86_64-setup.exe) | 82 MB |
| x64 · .zip archive | [`isohypse-windows-x86_64.zip`](https://github.com/stoatworks-labs/isohypse/releases/latest/download/isohypse-windows-x86_64.zip) | 81 MB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/isohypse/releases](https://github.com/stoatworks-labs/isohypse/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## Video

[![Isohypse: contour sweeps over the Moon, Mars and Earth, for Resolume](docs/video-thumb.png)](https://www.youtube.com/watch?v=8brna6mUpxE)

## The one idea

A contour is where the height is a whole number of intervals. The plugin counts height in
intervals — call it the level — so **Lines** is how many contours there are from the
world's lowest point to its highest, and a pixel is on contour k when its level is within
half a line of k. Half a line in *pixels*: the distance is the level's distance from k over
how fast the level changes across the screen. That is what keeps a line the same width on
a cliff as on a plain, which a pen does without thinking about it and a threshold does
not.

The **sweep** is one more contour whose level moves: up through the world (Rise), down
(Fall), both (Bounce), or where you put it (Manual). Every other contour is drawn as bright
as how recently the sweep crossed it, so with **Floor** at 0 a Rise draws the map from the
bottom up, one level at a time, the way Sebastian Lague's
[pen plotter](https://youtu.be/qyNWDzO6kKQ) draws the Moon. Turn **Flood** up and it is
the sea rising instead.

## Worlds

- **Earth** (NOAA ETOPO 2022, land and sea floor, 4096 × 2048), **Moon** (LRO LOLA),
  **Mars** (MGS MOLA), **Mercury** (MESSENGER), **Venus** (Magellan), **Ceres** and
  **Vesta** (Dawn), **Pluto** and **Charon** (New Horizons), each 2048 × 1024 but Earth.
  Venus has Magellan's wider gaps (the slivers are filled from their edges); Pluto and
  Charon only the side New Horizons saw (Pluto's is round Longitude 180°). The unmeasured
  ground is left blank rather than made up. Ceres and Vesta are squashed, so their heights
  are measured from their ellipsoids, or every contour would be a line of latitude.
- **Place**: twenty-two tiles of Earth from the Terrarium elevation tiles, each 512 × 512 —
  London, Edinburgh, Snowdon, New York, San Francisco, Los Angeles, Vancouver, Mount
  Rainier, the Grand Canyon, Crater Lake, Rio de Janeiro, Cape Town, Lisbon, Naples &
  Vesuvius, the Matterhorn, Everest, Kilimanjaro, Mount Fuji, Hong Kong, Wellington,
  Sydney and Hawaii's Big Island.
- **Generated**: a world of its own, from noise on a sphere — *Continents* (with a sea),
  *Ridges* (mountain chains) or *Craters* (a battered moon), with a Seed, a Feature Size, a
  Roughness and a **Morph** that keeps it changing.
- **Clip** (the Over): the clip's brightness as height. Live video becomes terrain; a still
  of any greyscale heightmap becomes a map. That is also the way to Middle-earth, which is
  not bundled: every heightmap of it is drawn from Tolkien's maps, and those are the
  Tolkien Estate's to share, not mine.

Gas giants have no ground to contour. Jupiter was asked.

## Controls

- **World:** World, Place, View (*Map*, *Globe*), Longitude, Latitude, Zoom (1 to 64),
  Spin (±60° a second: a globe turns, a map scrolls, a place rotates), Rotation.
- **Contours:** Lines (4 to 300 across the world), Index Every (a heavier contour every
  n-th; 0 for none), Line Width (0.4 to 10 px at 1080 lines, scaled with the raster),
  Smooth (blurs the heights before they are contoured), Sea Fill and Depths (Earth's sea
  and its contours).
- **Sweep:** Sweep (*Off*, *Rise*, *Fall*, *Bounce*, *Manual*), Sweep Time (0.5 to 120 s a
  pass), Sweep Bars (*Free*, or a pass locked to 1 to 64 of the host's bars), Sweep Level
  (Manual), Sweep Glow, Trail (how long a line stays lit after the sweep, in passes), Floor
  (how bright a line is when it hasn't been swept lately), Flood, Flow (every contour
  drifting up or down, ±4 levels a second), Restart.
- **Look:** Style (*Ink*, *Plotter*, *Neon*, *Survey*), Hue (the sweep's colour, and the
  lines' in Neon), Height Colour, Glow, Shade (hill-shading), Tints (each band between two
  contours in its height's colour), Wobble (a hand on the pen), Background (the source
  only: 0 leaves the world on transparency, to layer, in straight colour as Resolume reads
  a source; the Over's ground is its clip).
- **Generated:** Terrain, Seed, Feature Size, Roughness, Sea, Morph.
- **Clip** (the Over only): Clip Show (how much of the picture stays under the lines),
  Invert, Mix.

The first world is decoded before the first frame (a moment's wait as the plugin is
added); after that a new world is decoded in the background and the old one stays on
screen until it is ready, so changing World mid-show doesn't drop to black. Earth takes a moment longer than the
others; it has a sea floor.

## Presets in Resolume's preset menu

From v0.1.1, Resolume's own preset menu (the dropdown at the top of the panel) has five
presets for each plugin, ten in all. Isohypse has no Preset control, so all ten are
Arena-only. They set the look and the sweep and leave the world alone, so each works on
whatever World you have chosen.

**SW Isohypse**, under Sources:

- **Pen Plot**: the guide's pen plotter's finished sheet. Plotter, Sweep Off, Glow 0,
  Wobble 0.5: every contour in ink on cream paper, from a slightly unsteady hand.
- **Atlas**: the guide's atlas. Survey with Tints 1 and Shade 0.6, Sweep Off: each band
  coloured by its height, with hill-shading.
- **Neon Scan**: Neon with Hue 0.55, pale blue lines, and a warm white sweep on a Bounce,
  up and down every eight seconds, with a longer Trail (0.5) and a lower Floor (0.15).
- **Tide**: the guide's "the sea comes in", on a Bounce instead of Manual. Survey, Flood 1,
  Floor 1, a 30-second Sweep Time and a softer Sweep Glow (0.3): the blue flood rises
  through the world for 30 seconds and falls back for 30, every contour drawn throughout.
- **Living Map**: Ink with Height Colour 1, Sweep Off and Flow 0.68: every line in its
  height's colour, creeping uphill half an interval a second while the world stays put.

**SW Isohypse Over**, under Video Effects:

- **Contours Only**: the guide's footage as terrain, lines alone. Clip Show 0, Floor 1,
  Sweep Off: every contour drawn all the time, on black.
- **Neon Logo**: the guide's logo in neon contours. Clip Show 0, Neon, Smooth 0.75, Sweep
  Bounce: a white logo on black becomes neon rings that the sweep runs up and down.
- **Topo Overlay**: the whole clip (Clip Show 1) under contours in their height's colour
  (Height Colour 1), 30 Lines 2 px wide, a little Glow (0.15), Sweep Off.
- **Plotter Trace**: the clip as a pen plot. Clip Show 0, Plotter, Glow 0, Wobble 0.5,
  Sweep Off: ink on cream paper.
- **Scanner**: Neon with Hue 0.55 over a dimmed clip (Clip Show 0.3), a bright sweep
  (Sweep Glow 0.9) climbing every four seconds, a long Trail (0.6) and a low Floor (0.1).

`presets/arena.json` has the exact names and values; the [user guide](docs/USER-GUIDE.md)
says what each control does. A control a preset doesn't name goes to its default: the
Over's presets don't name Sea Fill or Depths, so they put both at 0.5.

What the presets leave alone: the framing and the world (World, Place, View, Longitude,
Latitude, Zoom, Rotation, Spin) and the Generated world's identity (Terrain, Seed, Feature
Size, Roughness, Sea, Morph); Sweep Bars, which is tempo routing, so while it isn't Free a
preset's Sweep Time is ignored; Sweep Level, Manual's fader, which no preset uses;
Background on the source; and Invert, Mix and Arena's own Opacity on the Over. Restart is
an event, not a setting, so no preset stores it.

There's nothing to install: the first time Arena or Avenue loads Isohypse, it writes them
into `Documents/Resolume Arena/Presets/Sources/SW Isohypse/` and
`Documents/Resolume Arena/Presets/Video Effects/SW Isohypse Over/` (Avenue's own folders in
Avenue) before Resolume reads those folders. Loaded anywhere but Resolume, it writes
nothing. Isohypse only replaces a preset it wrote and you haven't changed: edit one and
yours stays, delete one and it stays gone. Delete a plugin's folder to get its presets
back, or set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Status

**v0.1.1, and still early days.** v0.1.0 came out on 28 October 2026. v0.1.1 adds the
presets above, and:

- **SW Isohypse on a transparent background now layers correctly.** Resolume reads a
  source's output as straight colour, and Isohypse was writing premultiplied, so with
  Background below 1 the soft edges of the lines and the glow came out dark. At
  Background 1 it looks exactly as before (byte for byte, in nine looks). The Over is
  unchanged: premultiplied in and out, as Resolume hands an effect its clip.
- **Both plugins hand Resolume's drawing state back exactly as they found it**, when they
  load as well as on every frame, and keep drawing when Resolume has a pixel-upload buffer
  bound. Before, they left textures, the program and the framebuffer read from changed,
  let a colour mask Resolume had set reach their picture, and with a pixel-upload buffer
  bound failed with a GL error and drew nothing.
- **On macOS the log is written even when your home folder or the log path has an
  apostrophe in it**, and loading no longer starts a shell: the log folder is made
  directly.

**macOS, v0.1.1 in Resolume Arena 7.29**, 29 November 2026, over Arena's REST API: all ten
presets are listed under their plugins and each recalls exactly the values
`presets/arena.json` asks for, read back through the API (`arena_presets.py check`). Each
was drawn there as a still for a contact sheet (`arena_presets.py shots`), the source's on
its default world, the Moon, and the Over's on a test picture. None was watched moving, and
the fixes above are proven by the harness, not in Resolume.

### Measured offline, on macOS

`tools/verify.sh` passes on this machine (Apple M4 Max, macOS 26.4.1) against a fresh
universal Release build of v0.1.1 (29 November 2026; v0.1.0's on 27 October). What it
establishes:

| check | result |
| --- | --- |
| `--lines` | a ramp 0..1 at Lines 8, 20 and 50: exactly 8, 20 and 50 contours, each within **0.013 px** of ( k − ½ ) W / Lines |
| `--width` | slope rising 8:1 across the frame, Line Width 1 to 6: every contour within **3%** of its width |
| `--flat` | seven flat clips, black and white included: no contour drawn |
| `--sweep` | Manual at four levels: the sweep's line within **0.013 px** of Level × W |
| `--trail` | Rise, Fall, Bounce both ways, Manual: every contour's strength within **0.0005** of ( 1 − age / Trail )², the age from `SweepClock::AgeOf` |
| `--geo` | eleven features of Earth, Mars, the Moon and Venus at their heights from the data, and flooded or dry as their height says at the centre of a globe, of a map, and at their own pixel of the whole map |
| `--worlds` | all 9 globes and 22 places load, match their table and draw |
| `--generated` | each terrain draws; a seed is a different world; Morph moves it, no Morph holds it still |
| `--async` | the plugin's own loading: the Moon on the very first frame; switched to Earth, every frame until Earth is up (~110 ms) still draws the Moon |
| `--globe` | the disc's radius within **0.001 px** of 0.92 × Zoom × half the height; its limb antialiased |
| `--clock` | a pass in Sweep Time to **1e-9**; Restart; a pass on 1 and 4 bars follows a synthetic host's bar phase to **3e-8** of a pass |
| `--alpha` | the source at Background 0 transparent off the world and opaque on a globe's disc; from v0.1.1, every partly covered pixel (a line's soft edge, the glow off the lines) carries its own colour **straight**, as Resolume reads a source, within 0.002 (v0.1.0 was 0.98 off); the Over premultiplied in and out on a keyed clip: at Mix 0 the clip back exactly, alpha and all, at Mix 0.5 no pixel brighter than its alpha, at Mix 1 opaque, and a keyed clip contoured as the clip over black |
| `--state` | from v0.1.1: before every draw, a host state that is none of the defaults (textures on four units, a program, a vertex array, buffers and a read framebuffer of its own; additive blending, a depth test, a scissor, culling, only red written; pixel pack and unpack buffers with row lengths; then all of it at once), on the Moon with Glow, Generated morphing and the Over on its clip: every item comes back on every draw and the picture is the clean state's **bit for bit**; InitGL and DeInitGL of both plugins with all of it dirty hand it all back; no GL error. v0.1.0 failed 21 of the 29 |
| `--resize` | a new raster under a running instance |
| `--construct` | from v0.1.1: 50 instances of both plugins, the first under 1 ms, and none makes the log folder; the first InitGL makes it, without a shell, at a path with an apostrophe in it (`it's the log`), and the log says the plugin loaded. v0.1.0's shell never made that folder |
| `--millis` | from v0.1.1: Resolume's clock, SetTime in milliseconds paced in real time, each instant drawn three times, the host 0.4 s ahead: both plugins settle on milliseconds within ten frames, the switch onto the host's clock moves the sweep by under 1.5 frames' worth, every frame after it is the host's step to 1e-9 of a pass, and the three draws of an instant agree exactly |
| repeat draws | from v0.1.1: 90 frames drawn once and three times an instant (`--repeat 3`), on Generated morphing, spinning, flowing, bouncing and restarted, on the Over's clip as the map, and on the Moon turning over the clip: **byte for byte** the same |
| `--controls` | all **41** controls change the picture where they should, and each of the **37** the Over shares with the source changes the Over's picture too |
| `--negative` | **5** deliberately wrong models, **5** caught |
| mutation | **13** one-character mutants of the shipped GLSL and C++, **13** caught |
| shaders | all 7 compile through `glslc`, not merely through Apple's driver |
| software renderer | `--lines`, `--width`, `--flat`, `--sweep`, `--trail`, `--globe`, `--alpha`, `--state` and `--clock` pass again on Apple's software renderer. There `--state` runs only its all-at-once pass, over two frames (Generated's map takes about 20 s a frame on it), and a picture may differ from another by up to half an 8-bit step, the renderer's own drift; on the GPU every comparison is bit for bit |
| Arena presets | from v0.1.1: the preset XML compiled into both plugins is what `presets/arena.json` says (the preset kit's `build . --check`) |
| the bundles | both universal (`x86_64 arm64`), export `plugMain`, ad-hoc sign, carry all 31 maps; `oxbow` reports `SW Isohypse` / `IH01` / `source` and `SW Isohypse Over` / `IH02` / `effect` and renders 120 frames through both, reading the maps from the bundle |

### In Resolume Arena, on macOS

Arena 7.28.1 (revision 26535) on this Mac, 27 October 2026, the universal bundles from
`tools/verify.sh` installed into Extra Effects, driven over Arena's REST API and read back
from its own snapshots of the composition and of each layer:

| check | result |
| --- | --- |
| load | both bundles load; Arena registers `SW Isohypse` / `IH01` as a source and `SW Isohypse Over` / `IH02` as an effect; nothing in Arena's log or the plugin's |
| params | the source's 42 controls as Arena lists them match the plugin's, name for name, in order, with their defaults; Index Every and Seed arrive with their real ranges (0..10, 0..999); the Over adds Arena's own Opacity to its 45 |
| controls | all **38** of the source's controls change Arena's output (static controls against a still frame, whose floor is 0.000; Spin, Flow, Sweep, Sweep Time, Sweep Bars and Morph by motion; Restart by its jump) |
| bars | Sweep Bars at 1 bar and 120 BPM moves; with Arena's tempo paused it stops dead (0.000) while Free carries on; at 30 BPM frames a whole bar apart match (0.21) where half a bar apart differ (5.95) |
| Over | on Resolume's own *Beat 003*: World defaults to Clip; the clip contoured, the Moon over it, Neon with a Rise; at Mix 0 the output is the bare clip to the bit |
| raster | the source clip's own resolution changed under the running instance: the globe 664 px across at 720 lines (0.92 × 720 = 662, the limb's antialiasing either side) and 994 at 1080 (994) |

Two things that are Arena's and not the plugin's: a source clip keeps the resolution it was
made at when the composition changes size (its resize is *Original*, so it shows at that
size), and a clip smaller than the composition reaches an effect as the composition's
frame with the clip inset in it, so the Over's worlds draw past the clip's edges.

Those runs were of the build before registration. Since then the About block has gained
its *User guide* button, and the Over no longer lists Background, which it never read (its
ground is the clip, mixed in by Clip Show): the source has 43 parameters and the Over 45,
and Arena 7.28.1 hasn't seen that build. Arena 7.29 has loaded v0.1.1, but only to list,
recall and draw its presets (see Status); the checks in this table haven't been run on it.

**Cost** on this Mac's GPU (`ihtest --bench`, ms a frame, `glFinish` timed):

| plugin | what | 1080p | 4K |
| --- | --- | --- | --- |
| SW Isohypse | the Moon, defaults | 0.44 | 1.35 |
| SW Isohypse | Earth, map, Glow 1 | 0.46 | 1.76 |
| SW Isohypse | Generated, morphing | 1.87 | 2.91 |
| SW Isohypse | Generated craters, morphing | 3.31 | 4.28 |
| SW Isohypse Over | the clip as the map | 0.49 | 1.88 |

### On Windows, in CI

`ci.yml` builds both DLLs on GitHub's `windows-2022` (MSVC, GLEW static from vcpkg) on every
push to main and every pull request, and `tools/wincheck.ps1` loads each one as a host would:
`SW Isohypse` / `IH01` / source with 43 parameters and `SW Isohypse Over` / `IH02` / effect
with 45 (42 and 45 before the changes above), the
names read back as the sixteen characters a host reads, and all 31 maps read out of each
DLL's own resources, byte for byte the files in `data/`. First green 27 October 2026. A
Windows runner has no GL, so nothing there draws a frame. `release.yml` runs the same check
on `windows-latest`, whose build left the count's high half non-zero and showed the check
was reading it whole; it reads the low 32 bits now, as a host does.

### In Resolume Arena, on Windows

The fleet's Arena gate (`plugin-bench`) ran CI's release build of main 9665a6a in Resolume
Arena 7.27.1 on win-lab, 28 October 2026: software rendering (Mesa llvmpipe), no GPU. Both
DLLs load; `SW Isohypse` registers as `IH01`, a source, and `SW Isohypse Over` as `IH02`, an
effect, each in Arena's own list; all 43 and 46 controls (the Over's counting Arena's
Opacity) match their names, order, types, ranges and defaults; the two 16-character names
arrive whole; both render; Arena's log stayed clean and Arena stayed up. **15 passed, 0
failed, 2 skipped.** Against still pictures, 34 of the source's 35 testable controls and all
38 of the Over's changed the picture; Spin was inconclusive, as a turning globe never holds
still, and Sweep Time and Sweep Bars set the pace of a moving sweep, which two stills can't
show (Arena on macOS followed them by motion). Software rendering says nothing about a GPU or
about speed. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 10 presets exactly; the gate passed 15 checks and failed none (2 skipped).

**Not tested anywhere else.** No GPU but this Mac's has run it. The user guide is
[docs/USER-GUIDE.md](docs/USER-GUIDE.md). There's no Preset control: the presets are only in
Resolume's own menu (above). Each bundle carries every map, 40 MB of them.

## Browser demo

**<https://isohypse-demo.stoatworks-labs.com/>**: both plugins, every control with its own
name, group and default. The shaders are the plugin's own GLSL, spliced unedited
(`demo/tools/check_shaders.py`, run by `tools/verify.sh`); the CPU half is a JavaScript port,
and `demo/tools/crosscheck/` renders it and `ihtest` at the same settings: in twelve cases at least
99.979% of pixels are within one level of the plugin's. The places are the plugin's own maps; the
globes are at half its resolution. It is a demo, not the plugin, and says what it leaves out.

## Build

Needs CMake 3.15+, a C++17 compiler and the FFGL SDK submodule:

```bash
git submodule update --init --recursive
```

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
```

```bash
cmake --build build -j8
```

```bash
cmake --install build
```

The last one puts both bundles into `~/Documents/Resolume Arena/Extra Effects`. The macOS
build is universal (Apple Silicon and Intel). On Windows, GLEW comes from vcpkg
(`vcpkg.json`).

The maps are in `data/`, made by `tools/make-worlds.py` (about a gigabyte of downloads,
mostly Earth and Mars); `data/SOURCES.md` has every source, its checksum and what was
done to it.

## Building and testing

The harness is `build/ihtest`:

```bash
./build/ihtest --out /tmp/frame.png --set "World=Mars" --set "Style=Neon"
```

```bash
./build/ihtest --over --out /tmp/over.png
```

```bash
./build/ihtest --construct --alpha --state --millis
```

```bash
tools/verify.sh
```

`tools/verify.sh` is everything: shader hygiene, `glslc`, a fresh universal build with no
warnings, both bundles through `lipo` and their plists, every map inside each, every check
on this GPU and most of them again on Apple's software renderer, the repeat draws, the
pipe, the negative controls, the mutants, the Arena presets and the bench. `CLAUDE.md`
lists what each check measures; `AGENTS.md` says why the plugin is built the way it is.

The presets in Resolume's menu are written by hand in `presets/arena.json`.
`arena_presets.py build .`, from the fleet's preset kit
(stoatworks-backend/resolume-presets), turns that into the XML under `presets/arena/`,
which is committed and compiled into both plugins, and `tools/verify.sh` checks it is
current.

## License

MIT for the code. See [LICENSE](LICENSE) and [ATTRIBUTIONS.md](ATTRIBUTIONS.md). The maps
are public-domain NASA, USGS and NOAA products, and the Terrarium tiles' sources, some
under CC BY and Open Government Licences: their credits are in
[data/SOURCES.md](data/SOURCES.md) and ATTRIBUTIONS.md, and travel with the plugin.

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->
