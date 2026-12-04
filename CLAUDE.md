# isohypse

Contour lines of real worlds, swept through by a line climbing from the lowest ground to
the highest, for Resolume Arena/Avenue, as two FFGL plugins from one core. C++/GLSL,
CMake MODULE → universal `.bundle` (macOS) + Windows `.dll`. MIT (the code); the maps
are NASA, USGS, NOAA and the Terrarium tiles' sources, credited in `data/SOURCES.md`.

| | id | display name | bundle | type |
| --- | --- | --- | --- | --- |
| a world's contours on black, paper or nothing | `IH01` | `SW Isohypse` | `Isohypse.bundle`, `com.stoatworks.ffgl.isohypse` | source |
| the same over the clip, or the clip as the map | `IH02` | `SW Isohypse Over` | `Isohypse Over.bundle`, `com.stoatworks.ffgl.isohypse.over` | effect |

Read `AGENTS.md` before touching the level arithmetic (`Datum`, `levelOf`), the line
distance (`|level − k| / |∇level|`), the sweep's ages (`SweepClock::AgeOf` and the
shader's `ageOf` are one function in two languages), or the World/Place dropdowns
(append-only).

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Build: `cmake --build build -j8`
- Install to Resolume: `cmake --install build` (both bundles into Arena's Extra Effects)
- Render offline: `./build/ihtest --out /tmp/frame.png` (the Moon, one second in). The
  summary line gives the mean, the peak, where the sweep is, the lines and the datum.
- Another world: `--set "World=Mars"`, `--set "World=Place" --set "Place=Everest"`,
  `--set "World=Generated" --set "Terrain=Craters"`; a look: `--set "Style=Plotter"`
- The Over on the harness's card: `./build/ihtest --over --out /tmp/over.png`
- List parameters (and every dropdown's elements): `./build/ihtest --list` (`--over`)
- Press something later: `--at 90 "Restart=1"`; render longer: `--frames 600`
- Film: `./build/ihtest --film 600 --size 1280x720 --script cues | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - out.mp4`
- A clip through it: `ffmpeg -i in.mov -vf scale=1280:720,fps=60 -f rawvideo -pix_fmt rgba - | ./build/ihtest --over --pipe --size 1280x720 | ffmpeg …`
- Remake the maps: `python3 tools/make-worlds.py` (downloads ~1 GB; writes `data/` and
  `source/WorldTable.inc` together, never one without the other), then
  `python3 demo/tools/make_worlds.py` for the browser demo's copies

## Browser demo
- `demo/` is <https://isohypse-demo.stoatworks-labs.com>; `.github/workflows/deploy.yml`
  deploys it on a push to main (a route, not a custom domain: `wrangler.toml`).
- After a shader edit: `python3 demo/tools/check_shaders.py --write` (verify.sh fails on drift).
- After a map or table change: `python3 demo/tools/make_worlds.py` (verify.sh runs `--check`).
- Locally: `python3 -m http.server -d demo`, or `npx wrangler dev` for the real `_headers`.
- Against the plugin: `python3 demo/tools/crosscheck/crosscheck.py --half` (needs `build/ihtest`,
  Chrome and node). AGENTS.md has the gaps and the last figures.

## Verify
- Everything: `tools/verify.sh` (set `TMPDIR` to a scratch directory in a sandboxed
  session or `glslc.sh` hangs on its heredoc; `OXBOW=` points at an oxbow binary if
  `~/Projects/resolume/oxbow/build/oxbow` isn't built). Order: shader hygiene, glslc, the
  demo checks, the SDK submodule, a universal build, both bundles and oxbow, the worlds'
  table, `--offline`, every GL check on the GPU (`--construct` first, `--millis` last), the
  repeat draws, the software renderer, the pipe, the negative controls, the mutants, the
  Arena presets, the bench.
- **No GL** (`--offline`): the sweep's ages and clock, the mappings, the gap filler, every
  world decoding at its table's size, dropdown names ≤ 20 characters.
- **The contours**: `--lines` (a ramp crosses Lines contours, each at ( k − ½ ) W / Lines),
  `--width` (one width on slopes 8:1 apart), `--flat` (a flat clip draws nothing).
- **The sweep**: `--sweep` (Manual's line at its level), `--trail` (every contour's
  strength from `AgeOf`, every mode), `--clock` (Sweep Time, Restart, Sweep Bars).
- **The worlds**: `--geo` (Everest, the Mariana Trench, Olympus Mons, Hellas, Maxwell
  Montes… at their heights, and where the globe and the map put them), `--worlds` (every
  globe and place loads and draws), `--generated`, `--async` (the plugin's own loading:
  the first world on the first frame, no blank frame while a new one decodes).
- **The rest**: `--globe` (the disc's radius and limb), `--resize`, `--controls` (no dead
  control).
- **The host's habits** (v0.1.1):
  - `--alpha` (9): the source on Background 0 transparent off the world, opaque on the
    disc, and every partly covered pixel (line edges, the glow) its own colour STRAIGHT,
    as Resolume reads a source (bound 0.002); the Over premultiplied in and out on a keyed
    clip (Mix 0 the clip exactly, Mix 0.5 nothing brighter than its alpha, Mix 1 opaque, a
    keyed clip contoured as the clip over black).
  - `--state` (29 on the GPU): a host state that is none of the defaults, set before every
    ProcessOpenGL in four passes (kept bindings; what changes a pass; pixel pack/unpack
    buffers with row lengths, the unpack one breaking `glTexImage2D( nullptr )`; all at
    once) on the Moon with Glow, Generated morphing and the Over on its clip, then InitGL
    and DeInitGL of both: every item back on every draw, the picture the clean state's bit
    for bit, no GL error. On the software renderer only the all-at-once pass, two frames
    (11 checks).
  - `--construct` (3): 50 constructors, the process's first under 1 ms, no log folder;
    the first InitGL makes it, with no shell, in a folder named `it's the log`. `main()`
    runs it before any other check; it and `--all` set `ISOHYPSE_LOG_DIR` to a fresh
    temporary folder of that name.
  - `--millis` (8): Resolume's clock, SetTime in milliseconds paced in real time, three
    draws an instant, the host 0.4 s ahead: the unit settles within ten frames, no step
    across the two clocks (under 1.5 frames' worth), then every frame the host's step to
    1e-9, and the three draws agree exactly.
  - `--repeat N` (any render, any check): every instant drawn N times at one SetTime.
    verify.sh's "Repeat draws" step films 90 frames once and with `--repeat 3` in three
    cases (Generated morphing, spinning, flowing, bouncing, restarted; the Over's clip as
    the map, rising and flowing; the Moon turning over the clip) and `cmp`s them.
- Comparisons on the software renderer allow half an 8-bit step of its own drift (it isn't
  bit-for-bit repeatable); on the GPU they're exact.
- The checks can fail: `./build/ihtest --negative` (5 wrong models), `tools/mutate.sh`
  (13 mutants; the `--alpha` one multiplies the source's straight colour by alpha again).
- The Arena presets are current: verify.sh's "Arena presets" step runs the kit's
  `arena_presets.py build . --check` (kit path overridable with `ARENA_PRESETS_KIT`;
  skipped loudly without the backend checkout).
- Render cost: `./build/ihtest --bench`.
- **CI** (`.github/workflows/ci.yml`): macOS builds arm64 and runs `--list`, `--offline`,
  the geometry checks on the software renderer if the runner has one, and `glslc`;
  Windows builds both DLLs and runs `tools/wincheck.ps1` on each (loads it, reads
  plugMain's info and parameters, reads every world back out of the DLL's RCDATA).
  `release.yml` builds the archives (each with ATTRIBUTIONS.md and SOURCES.md) and
  publishes on a `v*` tag.
- `IHTEST_RENDERER=software` runs any of it on Apple's software renderer.

## Arena presets
- Ten, all Arena-only (there is no Preset control). SW Isohypse
  (`presets/arena/Sources/SW Isohypse/`): Pen Plot, Atlas, Neon Scan, Tide, Living Map.
  SW Isohypse Over (`presets/arena/Video Effects/SW Isohypse Over/`): Contours Only, Neon
  Logo, Topo Overlay, Plotter Trace, Scanner. One ledger, `IH01`
  (`arena_presets_embed(isohypse_core … IH01)`): both bundles carry all ten.
- **`presets/arena.json` is hand-written.** Edit it, then
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`
  for `presets/arena/**.xml`, compiled in by `cmake/ArenaPresets.cmake`. Commit both: the
  build only embeds the XML. Choices are by option NAME, looked up in
  `presets/arena-schema.json`. A control a preset doesn't name goes to its default.
- `keep`: World, Place, View, Longitude, Latitude, Zoom, Rotation, Spin, Sweep Bars,
  Sweep Level, Terrain, Seed, Feature Size, Roughness, Sea, Morph, and Background (source)
  or Invert, Mix, Opacity (Over). Restart is an event, never stored; the About block is
  never carried.
- `presets/arena-schema.json` is `arena_presets.py harvest <worktree>` against a running
  Arena; redo it when a control changes. `check` and `shots` need Arena restarted on the
  new build.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored by the kit's
  `sync.sh`; edit the master. The constructor calls `installBundled`, which writes only
  inside Arena/Avenue, once per process, and never deletes: keep preset names stable once
  shipped.

## Notes
- **Three passes and a glow**: map (MRT: the picture premultiplied, the light for the
  glow), glow (quarter raster, 4×4 down, Gaussian twice), composite. The composite writes
  the source STRAIGHT (Resolume reads a source's output as straight colour) and the Over
  premultiplied (as Resolume hands an effect its clip and reads it back). Generated and Clip
  first draw their heightfield into an RG16 mipmapped target. No state survives a frame
  in GPU buffers but the loaded world.
- **`HostGLState` (`GLState.h`)** wraps InitGL, ProcessOpenGL and DeInitGL: the host's state
  saved on entry and put back on every return (viewport, clear colour, colour mask, blend
  function and enables, program, VAO, array buffer, pack/unpack buffers, draw and read
  framebuffers, pixel store, units 0-2, active unit), and blend, depth, scissor and cull
  off, all channels written, no pixel buffer bound, for the passes. The `ffglex::Scoped*`
  helpers reset to 0, not to the host's. **A host's bound pixel-unpack buffer makes
  `glTexImage2D( nullptr )` fail** (0x0502). `--state` dirties all of it first.
- **The log folder is made with mkdir(2) in InitGL, never a shell.** The constructor does
  not call `diag::init`, but inside Resolume it installs the bundled presets, which
  touches the disk, and `presetLog` calls `diag::init` itself. Don't write that the
  constructor touches no disk. (The About buttons still open a browser via `std::system`.)
- **A world is a file**: `data/<name>.png`, 16-bit grey, linear between the table's min
  and max metres. Globes equirectangular, column 0 at −180°, row 0 the north pole; places
  square Web Mercator tiles, north up. The first is decoded before the first frame; later
  ones off the GL thread, the old one on screen until the new one is up.
- All host parameters are 0..1 and mapped in `Controls.cpp`; options hold the element
  index; Restart acts on the rising edge.
- GLSL reserved words (`patch sample input output filter common active half layout flat
  packed smooth`, `noise1`–`noise4`) must not be identifiers; `verify.sh` greps for them.
  Every shader piece stays under 15 000 bytes (MSVC C2026).
- Override `SetTextParameter` to return `FF_SUCCESS` for the About block, or no host can
  instantiate the plugin.
- `isohypse_core` is an OBJECT library: each plugin registers itself from a file-scope
  constructor nothing references.
- The macOS build must be universal. Check with `lipo`, never the build log.
- **Generated, do not edit here:** `source/StoatworksAbout.h` (stoatworks-backend's
  `sync-about.py`, from the website's projects.json), `ATTRIBUTIONS.md` (the backend's
  `sync-attributions.py`; the map credits are its `data` entries in
  `attributions/derived.json`), `.github/FUNDING.yml` and `.github/ISSUE_TEMPLATE/` (the
  backend's sync scripts), `source/WorldTable.inc` with `data/*.png`
  (`tools/make-worlds.py`), `presets/arena/**.xml` (`arena_presets.py build`, from
  `presets/arena.json`), and `source/ArenaPresets.{h,cpp}` with `cmake/ArenaPresets.cmake`
  (the preset kit's `sync.sh`). A new map's credit goes in `data/SOURCES.md` and in
  derived.json's `data` list together.

## Status
- Public at https://github.com/stoatworks-labs/isohypse, released v0.1.0 (2026-10-28);
  v0.1.1 next (the Arena presets, straight colour from the source, `HostGLState`, no shell
  at load). In Resolume on macOS: an early build driven over REST in Arena 7.28.1, and
  v0.1.1's ten presets listed, recalled exactly and drawn as stills in Arena 7.29, never
  watched moving. On Windows a build of v0.1.0 passed the fleet Arena gate (Arena 7.27.1,
  software rendering). v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 10 presets exactly; the gate passed 15 checks and failed none (2 skipped).
