# radar

A plan-position radar scope for Resolume Arena/Avenue, as two FFGL plugins from
one core: `SW Radar` (`RA01`, source: a synthetic sea) and `SW Radar Over`
(`RA02`, effect: the clip is the sea). C++/GLSL, CMake MODULE → two universal
`.bundle`s (macOS) + Windows `.dll`s. MIT. Bundle ids `com.stoatworks.ffgl.radar`
and `com.stoatworks.ffgl.radar.over`.

Read `AGENTS.md` before touching the sweep (`Sweep.h`), the per-column timing in
`Radar.cpp`, the beam pattern or the parameter tables.

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Build: `cmake --build build`
- Install to Resolume: `cmake --install build` (never from `~/Projects`)
- Render the source: `./build/ratest --out /tmp/scope.png --frames 600`
- Render the Over effect on the harness's card: `./build/ratest --over --out /tmp/o.png`
- A frame of a real clip through it: `ffmpeg -i clip.mov -frames:v 1 -s 1280x720 -f rawvideo -pix_fmt rgba /tmp/c.rgba && ./build/ratest --over --clip /tmp/c.rgba --out /tmp/o.png`
- List parameters: `./build/ratest --list` (`--over` for the effect's)
- Set anything by name: `./build/ratest --set "Phosphor=1" --set "Range=0.8"`
- Sprites (radar#5): `./build/ratest --set "Sprite Count=10" --set "Sprite File=$PWD/tools/fixtures/alien.png"`
  (a file parameter takes its path as text; empty is the built-in blip). Since v0.2.0:
  `--set "Path=1"` (Transit), `--set "Start With=3"`, `--set "Orientation=2"` (Head In),
  `--set "Sprite Colour=1"` (Picture). `docs/transit.png` is the first with Path 1, Sprite Size
  0.6045 (0.14 radii) and `--frames 940`.
- The source as video: `./build/ratest --pipe --frames 1800 --size 1280x720 --script cues.txt | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - out.mp4`
- A clip through the effect: `ffmpeg -i in.mov -f rawvideo -pix_fmt rgba -s WxH - | ./build/ratest --over --pipe --size WxH | ffmpeg …`
  A cue line is `frame  Parameter Name  value` (`#` starts a comment), in the same
  units as `--set`. Held before the first key and after the last; a standard
  control is linear between keys, and an option, boolean, event or integer
  STEPS (holds each key until the next key's frame), so a press is three keys
  (0, 1, 0). Frame *n* is clocked at n / `--fps` (60). An unknown name exits 2
  before any frame; a partial frame at EOF ends the stream with exit 0; a reader
  that hangs up ends `--pipe`/`--film` with exit 1 (SIGPIPE is ignored), never a
  silent 141. The source's `--pipe` with no `--frames` runs until the reader
  hangs up, so it only ever ends with exit 1.
- A draft of the fleet gate's expectation from what the plugins declare:
  `./build/ratest --expect` (a draft only: its `note` fields are not the gate's).
  `docs/arena-expect.json` is a COPY of the gate's real expectation,
  `plugin-bench/arena/expect/radar.json` (seeded from the running Arena).

## Verify
- Everything: `tools/verify.sh` (~7 min: reserved words, no unbounded trig in the
  GLSL, glslc, fresh universal build, both bundles through
  lipo/plist/codesign/oxbow probe+selftest, every check at 1280x720 and 320x180,
  the same checks on Apple's software renderer at 320x180 (not `--redraw` or
  `--diag`), the Repeat draws step (each plugin's 8-bit stream drawn once and
  three times an instant, byte for byte), the offline set, the `--pipe` contract,
  the negative controls, the mutants, the sweep, the Arena presets, the bench)
- **The radar**: `--arc` (beamwidth), `--pulse` (c tau / 2), `--r4` (R^-4 and
  STC), `--over-check` (the clip's polar mapping).
- **The sweep and the phosphor**: `--sweep` (every bin once a rotation, any
  frame rate), `--persist` (the two-term decay, the repaint), `--resize`,
  `--clock` (Resolume's 499 million ms).
- **The plugin**: `--prime`, `--state`; no GL: `--sweep-law`, `--cues`, `--names`.
  `--state` (rewritten for v0.3.1) dirties the host before InitGL, three
  ProcessOpenGL and DeInitGL (program, VAO, array buffer, ten texture units, read
  framebuffer, pixel pack/unpack buffers and layouts, blend, scissor, cull, depth)
  and requires every item back; 30 frames under that host = a clean host's
  picture (exact on the GPU, 1e-5 on the software renderer); and a GL-name scan
  finds nothing alive after DeInitGL.
- **Resolume's habits (v0.3.1)**: `--redraw` (every frame drawn three times at one
  host time = drawn once, to the bit: onsets, contacts, phosphor, output; both
  plugins, both rasters; GPU only), `--alpha` (the source writes straight alpha, the
  Over reads and writes premultiplied; GPU and software), `--diag` (40 constructions
  in microseconds and no log folder; the first InitGL makes it through a path with a
  quote; GPU; **must be the first log opened in its process**, so run it on its own).
- `--repeat N` (any mode or check) draws every frame N times at one SetTime, as
  Resolume does; `--music` is the beat under a busy mix (every bin moving every
  frame). Under `--repeat`, read per-draw state off the frame's FIRST draw
  (`rig.frameDt`): `--clock` does, and requires every repeat's dt to be exactly 0.
- **The sprites** (radar#5): `--sprite-file` (alpha / brightest channel, the blip
  for a bad, missing or truncated file, a non-ASCII path), `--sprite-threshold`,
  `--sprites` (count, size, orientation, growth off the painted picture),
  `--sprite-speed` (off the phosphor at 60 and 24 fps), `--sprite-beam` (dark until
  the sweep, then the phosphor's decay), `--sprite-repeat` (same frame twice),
  `--sprite-colour` (and Picture's); no GL: `--sprite-utf16` (the Windows path), `--sprite-motion`.
  Since v0.2.0: `--sprite-transit` (Transit's track read off the phosphor column by column, the
  weave, Grow on Transit), `--sprite-arrivals` (Start With: the painted count rotation by
  rotation against the schedule, all in before the first leaves, the same twice); no GL:
  `--sprite-path` (Transit's law, the entry distribution, the weave, the latecomers' law).
  Fixtures in `tools/fixtures/` (`make_fixtures.py` draws them).
- One raster only: add `--size WxH`. The software renderer:
  `RATEST_RENDERER=software ./build/ratest --arc --size 320x180`.
- **The checks can fail**: `--negative` (33 wrong models; v0.3.1's is the analyser
  snapping on dt 0, `SetSnapWithoutTimeForTest`), `tools/mutate.sh` (one character
  of GLSL, of Sweep.h, Swarm, Radar.cpp, SpriteImage and Audio.cpp: 13 mutants,
  five GLSL and eight C++).
- What CI runs: `--offline` and `tools/glslc.sh`. None of v0.3.1's checks
  (`--redraw`, `--alpha`, `--diag`, the rewritten `--state`, Repeat draws, Arena
  presets) runs in CI; only verify.sh runs them.
- No dead controls: `python3 tools/sweep.py` (71 parameters over both plugins; the
  sprite controls are swept with ten sprites on, Orientation, Sprite File and Sprite Colour
  with `tools/fixtures/alien.png`; Path and Start With from the first frame).
- Cost: `--bench` (720p/1080p/4K, both plugins).

## Notes
- **The picture lives in a fixed polar grid**, 2048 bearings × 1024 ranges, never
  the host's raster: a resize cannot touch it.
- **A texel is its value at its column's last paint.** Decay is analytic: the
  CPU times every crossing in double and hands the composite a per-column
  fade and the paint a per-column carry. The GPU touches only the wedge.
- **Four components per texel** since the sprites: (flash, afterglow) of
  everything, then of the sprites' share (RGBA32F phosphor and scratch; the
  reflect band is RG32F: surface, sprites). The share only recolours the sprites
  (Hue, Saturation); at Hue 0 / Saturation 0.5 the composite skips it.
- **Sprites are targets, not overlays**: the reflect pass samples their mask
  like the coast, the paint convolves it with the beam, the sweep paints it.
  Their motion is `Swarm.cpp` (closed-form in host time); the file is
  `SpriteImage.cpp` (stb_image, `_wfopen_s` + `Utf8ToUtf16` on Windows), loaded
  lazily on the render thread. Sprite Count defaults to 0: off.
- **v0.3.0: Path, Start With, Sprite Colour** appended after Grow On
  Approach (only the About buttons moved), and Head In appended to Orientation. Every default
  is v0.2.0's picture bit for bit (AGENTS.md says how that was shown). Path and the weave's
  share of Stability are latched per generation; Start With is one window per fill, its
  latecomers waiting a distance counted at Sprite Speed, and below 32 the ones on at once keep
  to the first stretch of their track so nobody leaves before the last is in; the picture's
  colour is a mask-weighted mean computed at load. No shader changed.
- **Host indices are not ParamIds.** Each plugin declares its own dense list
  (`HostOrder()`), About block LAST in both, so the "User guide" button moved no
  control (it sits second inside the About block), and neither plugin declares a
  control it ignores.
- Range is normalised in the shaders (1 = the scope's edge); km, µs and degrees
  live in `Controls.cpp`. Every host parameter is 0..1 except Contacts, Seed and
  Sprite Count (real integers) and Sprite File (a file parameter: a path).
- **No sin/cos/atan in the GLSL**: `sine`, `cosine`, `bearingOf` (verify.sh
  greps). GLSL 4.10 bounds none of them and the software renderer's sin was 3%
  off.
- **No `1 - exp( -p )` for small p** in float: the video uses the series.
- GLSL reserved words must not be identifiers (including `packed`); verify.sh
  greps for the 4.10 list.
- Randomness is PCG integer hashing on both sides, never `fract(sin(...))`.
- `radar_core` is an OBJECT library: the registrations are file-scope
  constructors nothing references.
- **Repeat draws (v0.3.1):** Resolume draws every instant 2+ times at one SetTime.
  Everything runs on elapsed host time, so a dt-0 draw must move nothing; **an audio
  follower must not snap when no time has passed** (`coefficient()` in `Audio.cpp`
  is 0 at dt 0, 1 only on the first frame after a reset). The copied analyser
  snapped, so Audio Strobe and Audio Contacts fired on nearly every small rise.
- **Alpha (v0.3.1):** Resolume reads a SOURCE's output as straight alpha (the
  composite writes the tube's colour wherever `inside > 0`, (0,0,0,0) outside) and
  hands an EFFECT premultiplied input (`surfaceAt()` takes the brightest channel,
  which already carries alpha: never `* c.a` again). The Over writes premultiplied.
- **`HostGLState` (`GLState.h`)** wraps InitGL, ProcessOpenGL and DeInitGL in both
  plugins: the host's state saved on entry and put back on every return; blend,
  depth, scissor, cull off and no pixel buffer bound for the passes. **A host's bound
  pixel-unpack buffer made every frame fail** under the old `ScopedGLState`.
- **DeInitGL destroys everything**, the beam `kernel` included (v0.3.0 leaked its
  texture and framebuffer per instance) and resets the kernel cache.
- **Apple's software renderer isn't bit-repeatable between two instances under
  load** (once 1,706 phosphor floats differed, later 0): compare across instances
  on the GPU, or allow 1e-5 there.
- Public at `github.com/stoatworks-labs/radar`, released v0.1.0 on 2026-09-25, v0.2.0
  (the sprites, radar#5) on 2026-10-15 and v0.3.0 (Path, Start With, Head In, Sprite
  Colour) on 2026-10-16, registered on the website. v0.3.1 next (the Arena presets
  and the host fixes).

## Arena presets
- Six for SW Radar (`presets/arena/Sources/SW Radar/`): Long-Range Search, Green
  Harbour, Storm Cells, Busy Strait, Ghost Trails, Old Wide Beam. Five for SW Radar
  Over (`presets/arena/Video Effects/SW Radar Over/`): Clean Echo, Green Tube, Amber
  Ghost, Smeared Return, Fast Scan. All Arena-only (no Preset control). One ledger,
  `RA01` (`arena_presets_embed(radar_core … RA01)`).
- **`presets/arena.json` is hand-written.** Edit it, then
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`
  for `presets/arena/**.xml`, compiled in by `cmake/ArenaPresets.cmake`. Commit both:
  the build only embeds the XML. Choices are by option NAME, looked up in
  `presets/arena-schema.json`. verify.sh's "Arena presets" step runs the kit's
  `build . --check` (`ARENA_PRESETS_KIT` overrides the path; skipped loudly without
  the backend checkout).
- `keep`, both: Direction, Audio, Audio Strobe, Scope Size and the Sprites group
  (Sprite File … Sprite Colour); the source also Seed and Audio Contacts, the Over
  also Mix and Opacity. The About block is never carried.
- `presets/arena-schema.json` is `arena_presets.py harvest <worktree>` against a
  running Arena; redo it when a control changes. `check` and `shots` need Arena
  restarted on the new build.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored by the
  kit's `sync.sh`; edit the master. The constructor calls `installBundled`, which
  writes only inside Arena/Avenue, once per process, and never deletes: keep preset
  names stable once shipped.

## Browser demo
- `demo/` is the page at https://radar-demo.stoatworks-labs.com (Cloudflare
  Worker `radar-demo`, a ROUTE on a proxied AAAA 100:: record -- the zone's
  custom domains are full; deleting the record takes the page dark with a green
  deploy). `deploy.yml` redeploys it on a push to main; by hand:
  `cf-run npx wrangler deploy`.
- `demo/shaders.js` is GENERATED: after changing `source/Shaders.cpp` run
  `python3 demo/tools/check_shaders.py --write`; verify.sh fails on drift.
- The CPU half in `demo/plugin.js` (Controls, Sweep, the per-column timing,
  World, Swarm, the sprite mask) is a hand port nobody checks but a reader:
  change it with the C++. `demo/sprites/` holds copies of the two fixtures.
- The page blends the source's straight output onto its premultiplied canvas
  (`blendFuncSeparate( SRC_ALPHA, ZERO, ONE, ZERO )` round the source's composite
  draw), as the host does; the Over goes in as it is.
- `demo/vendor/` is the shared kit: never edit it, re-vendor with
  `stoatworks-backend/resolume-demo/sync.sh`.

## Not done yet
- **In Resolume on macOS, only driven through REST**: v0.3.1 loaded in Arena 7.29, all
  eleven presets listed and recalled exactly (`arena_presets.py check`) and drawn as
  stills (`shots`), never checked moving; otherwise oxbow selftest only. On Windows:
  the fleet's Arena gate (see AGENTS.md), at v0.3.0, sprites and Transit included;
  v0.3.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 11 presets exactly; the gate passed 13 checks and failed none (4 skipped), though the gate couldn't exercise the controls (nothing loaded into Sprite File). No OpenFX port.
- **Path, Start With, Head In and Sprite Colour (v0.3.0)** have been driven in Arena on Windows only
  (the gate, 17/17 on 3943847, and by hand), never on macOS (the presets leave the Sprites group alone).
- plugin-bench's `arena/expect/radar.json` carries the v0.3.0 rows (034d808); the gate can't see
  Path or Start With change on a running layer (they act only as sprites start), so they read
  inconclusive, as noted in their rows.
- Sprites: one picture for all of them; two paths (no sector, no other heading); Picture colour is
  one mean colour, not per-pixel. Still open from radar#5: several files (Steve: no), a flash or
  pass-through at the centre (Transit is his pass-through), more than 32.
- `StoatworksAbout.h`, `ATTRIBUTIONS.md`, `.github/FUNDING.yml` and `.github/ISSUE_TEMPLATE/`
  are GENERATED by the backend's sync scripts; the user guide is `docs/USER-GUIDE.md` (PDF
  generated).

## Diagnostics

`source/Diag.{h,cpp}` is a log file only, with no crash handler (this runs
inside Resolume). It records which shader failed to compile and the GL
vendor/renderer. InitGL opens it (`diag::init`); the folder is made by mkdir(2),
never a shell (v0.3.1: `std::system( "mkdir -p" )` broke on a quote in the path).
Inside Arena/Avenue the first constructor's preset installer may open it first
(`presetLog` calls `diag::init`). `RADAR_LOG_DIR` overrides the folder (`--diag`
uses it).

    ~/Library/Logs/radar/radar.YYYY-MM-DD.log
