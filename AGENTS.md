# AGENTS.md — isohypse

The why. `CLAUDE.md` has the commands.

Built 2026-10-27 at Allan's request, from a showmode session: "a new resolume plugin that
emulates the countour sweeps as shown in https://youtu.be/qyNWDzO6kKQ using the eath (or a
spesific city/map), the moon, Middle Earth, the rest of the solar system etc... as maps,
posssibly also with a self-height-map generating mode too to allow arbitrary
maps/applying to live video under". The video is Sebastian Lague's *I Made a Pen Plotter
to Draw Maps of the Moon*: marching-squares contours of the Moon, Mars and Earth, drawn
level by level. Nothing of his is used here but the idea; the code and the look are new.

An isohypse is a line of equal height: the cartographer's word for a contour.

Public at github.com/stoatworks-labs/isohypse, released at **v0.1.0** on 2026-10-28.
**v0.1.1** adds Arena-native presets (ten, below) and the fixes under "Resolume's habits,
found for v0.1.1". On macOS Arena 7.29 has listed, recalled and drawn the presets over REST,
and nothing more; v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 10 presets exactly; the gate passed 15 checks and failed none (2 skipped).

## The one idea

A contour is where the height is a whole number of intervals. Call the height in
intervals the LEVEL, `level( h ) = ( h − Datum ) · Lines`, with h normalised to the
world's own range (0 its lowest point, 1 its highest), so Lines is the number of
contours from the bottom of the world to the top. A pixel is on contour k when its level
is within half a line width of k — measured in PIXELS: the distance is
`|level − k| / |∇level|`, the gradient in levels per pixel by central differences one
pixel either side, taken through the projection (so it holds on a globe's limb and a
turned map alike). That makes a contour the same width on a cliff and on a plain, which
is what a pen does and what a threshold of the level alone does not (`--width`, and the
negative control that measures in levels instead).

The SWEEP is one more contour, at a level that moves: up through the world's range (Rise),
down (Fall), both (Bounce), or where Sweep Level says (Manual). Every other contour is
drawn at the strength of how recently the sweep crossed it: `( 1 − age / Trail )²` over a
Floor. `SweepClock::AgeOf` (C++) and `ageOf` (GLSL) are the same function; `--trail`
holds every contour on a ramp to the CPU's copy, in every mode and both ways through a
bounce. A Rise with Floor 0 draws the map from the bottom up, Lague's plotter in reverse
order of pen; with Flood up, it is the sea rising.

## Decisions, and why

- **Datum.** A world with a sea puts a contour on sea level (the coast, always drawn at
  index weight). A world without one puts its contours half an interval off the bottom:
  otherwise the lowest point, a black clip, or a flat floor lies exactly on a contour and
  a plateau draws a solid sheet. A second guard refuses a line where the five samples are
  all one height. `--flat`; the negative control drops both.
- **Cubic B-spline heights, mipmapped.** A contour through bilinear heights kinks at every
  texel edge, which is what an enlarged map shows first. The B-spline is C2 (GPU Gems 2,
  ch. 20, four bilinear taps), and the level of detail is the pixel's footprint plus
  Smooth, so a whole world at 1080p reads a pre-averaged map rather than aliasing.
- **Lines fade when they crowd.** Closer than 2.5 px (or 1.5 widths) a contour fades out;
  index contours (every Index Every-th) survive five times closer. A steep limb or a
  zoomed-out mountain range keeps its index contours and loses the rest, as a printed map
  does.
- **Bars.** Sweep Bars locks a pass to the host's bars, counted from the bar phase
  wrapping (FFGL's `SetBeatInfo`); two layers on the same setting agree, and Restart moves
  the start to the bar it is pressed in. A host that sends no tempo runs 120 BPM on the
  plugin's own clock. `--clock` drives a synthetic host a third of a bar out.
- **Worlds load off the GL thread** — all but the first. Earth is 4096 × 2048 and takes a
  moment to decode; the last world stays on screen until the new one is uploaded, so a
  change of World mid-show never goes black. The first world is decoded before the first
  frame: async from the start, oxbow's 120-frame selftest finished before the Moon had
  decoded and drew nothing, which in a host is a black layer and a black thumbnail. The
  harness loads synchronously; `--async` runs the plugin's own way.
- **The dropdowns are append-only.** A composition stores the element's index.
- **Places cover the frame at Zoom 1**, and a tile's edge fades over 2% of it, so a city
  turned by Spin reads as a sheet laid down. Spin turns a place; it turns a globe or scrolls
  a map.
- **Over, Clip.** The clip's luma (of the sRGB values: the height is what the eye reads as
  bright) into an RG16 heightfield at the clip's size, mipmapped every frame, so Smooth
  takes the video's noise out before it is contoured. The default Smooth is higher on the
  Over for that reason.
- **Middle-earth is not bundled.** Every Middle-earth heightmap there is is derived from
  Tolkien's maps, which are the Tolkien Estate's, and the name is Middle-earth
  Enterprises' mark. The Over's Clip takes any greyscale heightmap — a fan map of Arda, a
  D&D campaign's, a photograph — as a still clip, and Generated makes worlds of its own.
- **Generated** is noise on the unit sphere drawn into an equirectangular map (2048 × 1024,
  every frame only while Morph moves it), so it is a globe or a map like the real ones,
  with no seam and no pinched pole. Continents has a sea, at Sea; Ridges and Craters don't.
- **The data**: see `data/SOURCES.md` for every product, its URL, its checksum, its
  processing and its credit. Globes are area-averaged (never decimated), which lowers the
  peaks: Earth at 4096 × 2048 is ~10 km a pixel and Everest's pixel is 6,364 m. Judgement
  calls in `tools/make-worlds.py`, each a constant there:
  - Ceres and Vesta heights are above their reference ELLIPSOIDS (482 × 446 km, DLR;
    285 × 229 km, Jaumann 2012), not spheres: the files store radius, and on a squashed
    body a radius's contours are lines of latitude.
  - Vesta is in the IAU Claudia Double Prime system (150° east of the older Dawn
    "Claudia" maps); Ceres in the Kait system.
  - Venus's altimetry slivers up to ~9 output pixels wide are filled from their edges;
    wider swaths and the poles stay unmeasured.
  - The Terrarium tiles carry bad-value clusters along coasts (New York −1,665 m, Sydney
    +3,173 m): replaced by their local 7 × 7 median. Mountain tiles come through untouched.
  - A place has a sea where at least 2% of the tile is at or below 0.5 m and reaches the
    tile's edge. Most coastal tiles' sea is exactly 0 m and flat, so **the coast is drawn at
    +0.5 m** (`WorldInfo::kCoastMetres`), between the sea and the land.
- **pds-geosciences.wustl.edu is blocked from this machine** (its firewall answers
  "Gateway BOTNET Filter Alert"): the Moon came from imbrium.mit.edu (the LOLA team's copy
  of the same PDS volume), Mars from the USGS MOLA mosaic, range-read row pairs only.

## Resolume's habits, found for v0.1.1

The straight colour, the GL state and the shell were real defects, each with a check that
fails on v0.1.0's code: run against it, `--alpha`, `--state` and `--construct` failed 24 of
their 41 checks, 21 of them `--state`'s 29. The rest are traps met on the way.

- **Resolume reads a SOURCE's output as straight colour**, and hands an effect
  premultiplied colour and reads its output the same way (measured across the fleet in
  Arena 7.29). The composite wrote the source premultiplied (`s * o.a`), so wherever
  Background below 1 left it see-through Resolume multiplied by alpha a second time and
  the lines' soft edges and the glow went dark: partly covered pixels up to 0.98 off in
  `--alpha`, 0 now (bound 0.002). The source writes `vec4( s, o.a )`; the Over stays
  premultiplied in and out. Opaque output is byte-identical in 9 looks. The demo's canvas
  is premultiplied, so the page multiplies the source's straight colour by its alpha on
  the way in (see *The browser demo*), and `ihtest`'s PNG and `--pipe` writers do the same
  for the source, over black. mutate.sh's `--alpha` mutant now multiplies the straight
  colour by alpha again (still 13 mutants).
- **The `ffglex::Scoped*` helpers reset bindings to 0, not to the host's.**
  `ScopedShaderBinding`, the passes' own unbinding and `FFGLScreenQuad::Initialise` left
  the host with no program, units 0-2 unbound and, from InitGL, no vertex array or array
  buffer; the composite binding `GL_FRAMEBUFFER` moved the host's READ framebuffer to its
  draw one. radar's `SavedGLState`/`ScopedGLState` covered only ProcessOpenGL, and never
  set the colour mask, so a host's mask reached the passes. **`HostGLState`
  (`source/GLState.h`) wraps InitGL, ProcessOpenGL and DeInitGL**: it saves the viewport,
  clear colour, colour mask, blend function and enables, program, vertex array, array,
  pack and unpack buffers, draw and read framebuffers, pixel-store alignments and row
  lengths, units 0-2's textures and the active unit; sets blend, depth, scissor and cull
  off, every colour channel on, no pixel buffer bound and row lengths 0 for the passes; and
  puts it all back in its destructor, so every early return does too. The composite binds
  units 0-2 (`kUnits`); bind a fourth and widen it.
- **A host-bound `GL_PIXEL_UNPACK_BUFFER` breaks `glTexImage2D( …, nullptr )`**: the null
  pointer becomes an offset into the host's buffer, a target's empty upload read from it,
  GL error 0x0502, and ProcessOpenGL failed (a world's upload would read from an offset
  into it too). `HostGLState` unbinds it for the passes.
- **`--state` dirties all of it first**, before every ProcessOpenGL, in four passes (what a
  host keeps bound; what would change a pass; pixel buffers and row lengths; all at once)
  on three cases (the Moon with Glow, Generated morphing, the Over on its clip), then
  InitGL and DeInitGL of both plugins: every item must come back on every draw and the
  picture must be the clean state's. 29 checks on the GPU.
- **Apple's software renderer is not bit-for-bit repeatable.** The same draws run again
  differ by a half-float step (3.6e-5) in thousands of values (19,652 on the Moon over two
  frames), and now and then one 8-bit pixel tips a step. That made the first two verify
  runs fail intermittently. `Sameness` allows half an 8-bit step there and only there; the
  GPU stays bit for bit. A real fault (a leaked blend or mask, the wrong texture, a bad
  upload) moves whole steps.
- **Generated's map takes about 20 s a frame on the software renderer**, so there `--state`
  runs only its all-at-once pass, over two frames: 11 checks.
- **No shell at load.** `diag::createDirectories` ran `std::system( "mkdir -p '…'" )` from
  InitGL: a fork and a shell on the GL thread, and a quote in `$HOME` or `ISOHYPSE_LOG_DIR`
  ended the quoting, so no folder and no log. Now mkdir(2), one component at a time. The
  constructor was already quick (about 0.1 ms for the first, on v0.1.0's code) and does not
  call `diag::init`, but **inside Resolume the first constructor installs the bundled
  presets** (`installBundled`), which touches the disk, and its logger (`presetLog`) calls
  `diag::init` itself so the line is not lost. Never write that the constructor touches no
  disk. The About buttons still open a browser through `std::system`; leave them.
- **`--construct` must time the process's first `IsohypsePlugin`**, so `main()` runs it
  before every other check, and for `--construct` and `--all` points `ISOHYPSE_LOG_DIR` at
  a fresh temporary folder named `it's the log`, removed afterwards.
- **`--millis` passed on v0.1.0's code too, and v0.1.1 changed nothing in the clock.** It
  and the repeat-draws step are guards, not fixes: Resolume draws each instant two or more
  times at one SetTime and sends milliseconds, and nothing may move per call.

## Open questions

- In Resolume on macOS: Arena 7.28.1 (27 October 2026, a build before v0.1.0, over REST:
  see the README's Status), and Arena 7.29 (29 November 2026, v0.1.1): the ten presets
  listed, recalled exactly and drawn as stills, nothing else re-run. On Windows, a build of
  v0.1.0 met Arena 7.27.1 in the fleet gate on win-lab (software rendering, 15 passed, 0
  failed; see the README); v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 10 presets exactly; the gate passed 15 checks and failed none (2 skipped). CI builds and loads the DLLs
  (`tools/wincheck.ps1`: info, parameters, every RCDATA world byte for byte), but a runner
  has no GL, so nothing there draws a frame. In Arena a source clip keeps the resolution it was made at when the
  composition is resized, and a clip smaller than the composition reaches an effect inset
  in a composition-sized frame: both Arena's, both look like plugin bugs at first sight.
- The data is 40.5 MB (Earth alone 11.9 MB) and each bundle carries all of it. Earth at
  2048 × 1024 would make it about 31 MB, the other globes at 1024 × 512 about 25 MB; or one
  shared data folder.
- Pluto and Charon are only half seen: their unmeasured ground is left blank. Pluto's
  side to look at is Longitude 180° (Sputnik Planitia straddles the map's seam; the globe
  doesn't mind).
- The sweep covers the world's whole range; zoomed into a region, most of a pass is spent
  out of view. A "Sweep Range: view" would need the visible range, a reduction per frame.
- No Preset control: the ten presets are Arena-only (see *Arena-native presets*).

## The browser demo (2026-10-28)

`demo/` is <https://isohypse-demo.stoatworks-labs.com>, built to the fleet's `resolume-demo`
kit rules (`~/Projects/resolume/specs/DEMO-BRIEF.md`) in the demo sweep of 28 October 2026,
from slipstream's. Both plugins (`kind: ['source', 'effect']`, a Plugin dropdown). What a
reader of it must know:

- **The shaders are the plugin's**, all nine pieces plus kVersion, spliced by
  `demo/tools/check_shaders.py --write` into `demo/shaders.js` and compared character for
  character, with the JOIN on both sides (`Assemble()` over an initializer list, the map pass
  as kMapLibrary + kMapFragment, InitGL's six stages, plugin.js's copy). All six programs
  compile and link in WebGL2 as spliced: nothing needed `port()` beyond its usual version and
  precision lines. `tools/verify.sh` runs the check.
- **The maps are the plugin's, the globes halved.** `demo/tools/make_worlds.py` writes
  `demo/worlds/`: the places byte for byte (git stores them once), the globes as the exact
  2 × 2 mean (Earth 2048 × 1024, the rest 1024 × 512; on Venus, Pluto and Charon a pixel is
  measured where two of its four were, the rule make-worlds.py used), and `table.js` from
  `source/WorldTable.inc`. 16 MB in all, 3.1 MB the largest file. `--check` (in verify.sh)
  fails when `data/` or the table changes and `demo/worlds/` does not. Remake both together.
- **The PNGs are decoded in plugin.js**, a 16-bit greyscale decoder over
  `DecompressionStream('deflate')`: the browser's own decoder hands back 8 bits, which would
  terrace every map. It refuses anything make-worlds.py does not write.
- **The heights are RG16 where the browser has `EXT_texture_norm16`** (desktop Chrome does),
  else RG32F (exact, needs `OES_texture_float_linear`), else RG16F (half float: on a Grand
  Canyon test 99.4% of pixels within a level of RG16, where RG32F was 99.999%). The note
  under the picture says which.
- **The CPU half is a port**: Controls.cpp, SweepClock.cpp, Worlds.cpp's dropdowns, gap filler
  and texels, Isohypse.cpp's styles, orientation and the CPU half of ProcessOpenGL (between
  the PORT and FRAME markers in `demo/plugin.js`). Change those and you change the port too.
  The plugin's table size is the texture's size there; here the texture is the served file,
  so HeightSize is the served size (half for a globe) -- the one deliberate departure.
- **No first-frame load.** Every world is fetched, the first included, so the page draws its
  ground alone until the Moon arrives; a new world leaves the old one up, as the plugin does.
- **No host tempo**: Sweep Bars runs on the plugin's own 120 BPM fallback. Restart is a toggle
  the page releases after one frame; Index Every and Seed are dropdowns of every value.
- **Alpha (v0.1.1).** The source writes straight colour, as Resolume reads a source, and the
  page's canvas is composited premultiplied, so `plugin.js` wraps the composite draw of the
  source in a blend (`blendFuncSeparate( SRC_ALPHA, ZERO, ONE, ZERO )`) that multiplies its
  colour by its alpha on the way in: the page's, not the plugin's, and the same at alpha 1.
  The Over writes premultiplied already. `shaders.js` was regenerated for the composite's
  change, and the differences list has an "Alpha:" entry. The Arena presets are not on the
  page (they are Resolume's menu, not a control).
- **The page's own `differences` list says all of this on the page.** Keep it true.

How it was verified, and how to again (it needs this Mac's GPU, Chrome and node, so verify.sh
does not run it):

- `demo/tools/crosscheck/crosscheck.py --half` (after `cmake --build build --target ihtest`):
  twelve cases at 1280 × 720, frame 60 -- the Moon at the defaults, Mars Neon map, Earth
  Survey map with Tints and Shade, Earth globe flooding on a Bounce, Pluto's far side, Venus
  Manual in Height Colour, Everest in Plotter with Wobble, Sydney zoomed and turned, Generated
  Craters morphing and Continents in Survey, the Over on the harness's card as Clip and with
  the Moon in Neon over it -- rendered by `ihtest` and by the page (served with the plugin's
  full-size globes for the comparison) and compared pixel by pixel. 28 October 2026, on the
  M4 Max through Chrome's ANGLE/Metal: every case had at least 99.979% of pixels within one
  level of 255 of the plugin's (nine of the twelve 99.99% or more, five 100.000% to three
  places), at most 56
  pixels in a case off by more than four (the Earth globe, on contour edges), mean difference
  under 0.003. The negative control, the page one frame late, came out 88.5% within one level
  and fails. The page as it ships, on its half-size globes, was 99.68% (Venus) to 99.98% (the
  Moon) within one level of the plugin at full size, at 1280 × 720.
- Headless by hand, through `wrangler dev` (so `_headers`' CSP applied) on this machine: no
  console messages at all; Style, Zoom, World, Place, Terrain and Restart each moved the
  picture or the sweep; the Plugin dropdown gave the Over its own defaults (World Clip, Lines
  24), its World list with Clip, its Clip group and no Background; `?embed=1` drew the Moon
  bare at 1280 × 720 and `?embed=1&plugin=over&world=0&clip=ramp&style=2` Earth in Neon over
  the ramps; a 390 px wide window had no sideways scroll; `tools/` was not served.

## Arena-native presets (v0.1.1)

Ten presets in Resolume's own preset menu, written by the fleet kit
(`~/Projects/infrastructure/stoatworks-backend/resolume-presets/`), five for each plugin.
SW Isohypse, in `presets/arena/Sources/SW Isohypse/`: Pen Plot and Atlas (the guide's
recipes), Neon Scan, Tide (the guide's "the sea comes in" on a Bounce: Survey, Flood 1,
Floor 1, 30 s a pass) and Living Map. SW Isohypse Over, in
`presets/arena/Video Effects/SW Isohypse Over/`: Contours Only and Neon Logo (the guide's
recipes), Topo Overlay, Plotter Trace and Scanner. The source's were drawn for the contact
sheet on its default world, the Moon.

- **There is no Preset control, so every preset is Arena-only and
  `presets/arena.json` is written by hand.** Edit it, then run
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`,
  which writes `presets/arena/**.xml`. `cmake/ArenaPresets.cmake`
  (`arena_presets_embed(isohypse_core … IH01)`) compiles that in, so commit both: the
  build needs nothing but CMake. It is embedded in the core, so both bundles carry all ten
  and the first instance of either plugin writes both folders, under one ledger keyed
  `IH01`. verify.sh's "Arena presets" step runs the kit's `build . --check` and fails if
  the XML is stale; it is skipped loudly when the kit is missing (`ARENA_PRESETS_KIT`
  overrides the path to `arena_presets.py`).
- **Choices are written by option NAME** ("Plotter", "Bounce"), looked up in
  `presets/arena-schema.json`'s stored values, never by position.
- **`keep` (no preset touches them):** the framing and the world (World, Place, View,
  Longitude, Latitude, Zoom, Rotation, Spin); Sweep Bars, which is tempo routing (a
  preset's Sweep Time is ignored while it isn't Free); Sweep Level, Manual's fader (no
  preset uses Manual); the Generated world's identity (Terrain, Seed, Feature Size,
  Roughness, Sea, Morph); Background on the source; Invert, Mix and Arena's Opacity on the
  Over. Restart is an event and is never stored; the About block is text and buttons and is
  never carried.
- **A control a preset doesn't name goes to its default**: `build` writes every non-kept
  control. The source's presets name all twenty; the Over's leave out Sea Fill and Depths,
  which therefore go to 0.5.
- **Against a running Arena:** `arena_presets.py harvest <worktree>` re-reads the control
  list into `presets/arena-schema.json` (redo it when a control changes); `check` and
  `shots` need Arena restarted on the new build, because it reads the preset folder once,
  at startup.
- **The install:** the constructor calls `installBundled` once per process, only inside
  Arena or Avenue (so the constructor does touch the disk there). It replaces only a preset
  it wrote and the user hasn't edited, and never deletes one, so a renamed or dropped
  preset stays on users' disks: keep the names stable. `STOATWORKS_ARENA_PRESETS=off`
  stops it. `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored by
  the kit's `sync.sh`: fix the master, never here.
- Names are file names: Arena drops commas from a listed name, and the kit's `build`
  refuses one.
- In Arena 7.29 on macOS (29 November 2026) all ten were listed, recalled exactly
  (`check`) and drawn as stills for a contact sheet (`shots`), the source's on the Moon,
  never watched moving.
