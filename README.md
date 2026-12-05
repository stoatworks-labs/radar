# radar

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. In Resolume on macOS it's only been
> driven through Arena's REST API: v0.3.1 loads in Arena 7.29, and its eleven presets are
> listed, recalled exactly and drawn there as stills on a test picture, never watched moving.
> The other host it's met on macOS is [oxbow](https://github.com/stoatworks-labs/oxbow), a real
> FFGL host that isn't Resolume. On Windows both plugins passed the fleet's Arena gate in
> Resolume Arena 7.27.1 on software rendering, sprites included, at v0.3.0;
> v0.3.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 11 presets exactly; the gate passed 13 checks and failed none (4 skipped), though the gate couldn't exercise the controls (nothing loaded into Sprite File). Everything else is measured by an offline
> harness that drives the real plugin classes in a headless GL context, on this Mac's GPU at
> two rasters and again on Apple's software renderer, and every check is also run against a
> wrong model to make sure it can fail. The numbers, and what I haven't tried yet, are under
> [Status](#status).

A plan-position radar scope for Resolume Arena and Avenue, the round, glowing kind every
war film cuts to when things get tense. It comes as two FFGL plugins: **SW Radar**, a
source that's a radar watching a synthetic sea, and **SW Radar Over**, an effect that
makes your clip the sea.

![A PPI scope: a bay open to the north, coasts bright where they face the radar, shadowed behind, clutter at the centre, contacts as short arcs, the sweep just past east](docs/hero.png)

<sub>The source's defaults after ten seconds: a bay open to the north on a 24 km
scope, the sweep just past east with the trail fading behind it. Rendered by the
plugin's offline harness (`ratest`) rather than captured from Resolume.</sub>

<!-- downloads:start -->

## Download

**[v0.3.1](https://github.com/stoatworks-labs/radar/releases/tag/v0.3.1)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`radar-0.3.1-macos-universal.dmg`](https://github.com/stoatworks-labs/radar/releases/download/v0.3.1/radar-0.3.1-macos-universal.dmg) | 868 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`radar-macos-universal.zip`](https://github.com/stoatworks-labs/radar/releases/latest/download/radar-macos-universal.zip) | 779 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`radar-0.3.1-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/radar/releases/download/v0.3.1/radar-0.3.1-windows-x86_64-setup.exe) | 343 KB |
| x64 · .zip archive | [`radar-windows-x86_64.zip`](https://github.com/stoatworks-labs/radar/releases/latest/download/radar-windows-x86_64.zip) | 419 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/radar/releases](https://github.com/stoatworks-labs/radar/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## Video

[![Radar: a plan-position radar scope, as a source and an effect for Resolume](docs/video-thumb.png)](https://www.youtube.com/watch?v=BIsz5fO5fNg)

## The one idea

**A radar scope shows the sea convolved with the radar.** A plan-position
indicator is a CRT whose trace runs out from the centre along the antenna's
bearing while the antenna turns, and every echo brightens a long-persistence
phosphor at its range and bearing. So none of this is a drawing of a radar. A
reflectivity field goes through a radar model, and the look falls out of it.

- **The beam smears in bearing.** A point target paints an arc as wide as the
  beam (the harness measures its half-power width against Beamwidth to 0.004
  degrees), so a distant ship is a wide arc and a near one a short one.
- **The pulse smears in range**: every echo is a radial streak c tau / 2 long,
  outward from its target.
- **The sweep leaves a trail.** The phosphor (P7: a blue-white flash, then a
  yellow-green afterglow) is brightest where the antenna has just been and
  dimmest where it's about to come back.
- **The radar equation** makes near returns huge (R⁻⁴), and **STC** turns the
  gain up with range until the scope is flat. **Clutter** crowds the centre,
  **rain** drifts as speckled cells, and **noise** is speckle everywhere.
- **Coasts are bright edges**: land facing the radar returns hard and the land
  behind it falls into shadow.
- **Moving contacts leave the plot of their track** in their fading paints.

In **SW Radar** the sea is synthetic: a coastline from noise (in km, so Range
zooms it), moving contacts, rain cells. In **SW Radar Over** the clip is the
reflectivity: its bright parts, laid under the scope in range and bearing,
become echoes painted by the sweep.

![The Over effect on the harness's harbour card: lit blocks, boats and a ring become echoes, smeared by the beam and the pulse](docs/over.png)

<sub>SW Radar Over on the harness's test card (a waterfront, boats, a ring),
covering the frame. Rendered by `ratest`.</sub>

## Controls

- **Antenna:** RPM (0 stops it; 1–120), Beamwidth (0.5–20 degrees: the width of
  the arc a point target paints), Sidelobes (0 a Gaussian beam, 1 a uniform
  aperture's, with its faint side arcs on strong targets), Direction
  (*Clockwise*/*Anticlockwise*).
- **Transmitter:** Pulse Length (0.05–20 µs; the streak is 150 m per µs), Range
  (the scope's radius, 0.5–200 km), Gain (−30 to +50 dB), STC (the gain rises as
  Rⁿ, n from 0 to 4; at 4 the radar equation is flat).
- **Returns:** Clutter (sea clutter round the centre), Noise; the source also
  has Contacts (0–16), Rain, Land and Seed; the Over has Threshold (how bright a
  part of the clip must be to echo).
- **Audio:** Audio (Resolume's FFT buffer), Audio Strobe (each onset is a burst
  of interference along the sweep, a radial spoke), and in the source Audio
  Contacts (each onset puts a strong echo just ahead of the sweep).
- **Scope:** Persistence (the afterglow's time constant, 0.1–30 s), Flash (the
  blue-white flash's strength), Phosphor (*P7*, *P19*, *Green*), Rings, Bearing
  Marks, Heading Line, Scope Size (from inscribed in the frame to covering it);
  the Over also has Mix.
- **Sprites** (both plugins; new in v0.2.0, from
  [radar#5](https://github.com/stoatworks-labs/radar/issues/5)): your own picture
  as contacts that come in from the rim to the centre, painted by the beam and
  fading on the phosphor like any other echo. Sprite File (a PNG or JPG; empty
  is a built-in blip), Sprite Threshold (the alpha, or with no transparency the
  brightest channel, over which the picture is the target), Sprite Count (0–32,
  0 is off and the default), Sprite Size (0.02–0.5 of the scope's radius), Sprite
  Speed (0 holds still, then 0.004–0.5 radii a second), Speed Spread (all at one
  speed to each at its own, 1/3x–3x), Stability (steady to surging and weaving),
  Orientation (*Upright*/*Face Centre*), Hue and Saturation (the phosphor's
  colours turned and scaled for the sprites), Grow On Approach (up to 4x at the
  centre). The user guide says how to make a sprite that reads.
- **New in v0.3.0** (Steve's follow-ups on
  [radar#5](https://github.com/stoatworks-labs/radar/issues/5)): **Path**
  (*Closing*, the rim-to-centre of v0.2.0, or *Transit*: the radar is heading
  north through things that aren't moving, so each sprite comes in at the top,
  slides straight down and leaves at the bottom), **Start With** (0–32: how many
  are on the scope when the sprites start, near the rim; the rest come in at the
  rim one at a time and are all on before the first one leaves; 32, the default,
  is all of them at once, spread along the way in, as before), a third
  Orientation, *Head In* (the top towards the
  centre), and **Sprite Colour** (*Phosphor*, as before, or *Picture*: the
  picture's average colour). Every default does exactly what v0.2.0 did.

![Ten alien sprites closing on the centre of SW Radar, each leaving fading copies of itself along its track](docs/sprites.png)

<sub>SW Radar with ten sprites of the repository's test alien (`tools/fixtures/alien.png`),
rendered by `ratest` rather than captured from Resolume.</sub>

![Ten alien sprites on Transit: each comes down the scope with a column of fading copies above it, where it has been](docs/transit.png)

<sub>The same ten aliens on Path *Transit* (new in v0.3.0), fifteen
seconds in: each one is sliding south with its old paints stacked above it. Rendered by
`ratest`.</sub>

## Presets in Resolume's preset menu

From v0.3.1, Resolume's own preset menu (the dropdown at the top of the panel) has six
presets for SW Radar and five for SW Radar Over. Neither plugin has a Preset control, so
all eleven are Arena-only.

SW Radar, among the sources:

- **Long-Range Search**: a slow 6 rpm on a 120 km scope, a 12 µs pulse and a 15 s
  afterglow, on P7.
- **Green Harbour**: close in, about 12.7 km, with a 0.25 µs pulse and a 1-degree beam at
  30 rpm, on the green phosphor.
- **Storm Cells**: Land 0, Rain at full and +10 dB of gain, which brings out the rain
  cells, on P19.
- **Busy Strait**: 60 rpm, 16 contacts and a 0.6 s afterglow, so the trail fades within
  a turn.
- **Ghost Trails**: a 20 s afterglow, so each contact leaves a dotted track, with the
  heading line off.
- **Old Wide Beam**: a 10-degree beam with full sidelobes and an 8 µs pulse, clutter and
  noise up, on the green phosphor.

SW Radar Over, among the effects:

- **Clean Echo**: a narrow beam (0.7 degrees) and a short pulse (0.1 µs) with no clutter,
  so the clip's shapes come back nearly as they are.
- **Green Tube**: the green phosphor, with the rings, bearing marks and heading line.
- **Amber Ghost**: P19 with a long afterglow (15 s) and a slow antenna (8 rpm).
- **Smeared Return**: a wide beam (10 degrees), full sidelobes and a long pulse (8 µs).
- **Fast Scan**: a fast antenna (90 rpm) and a short afterglow (0.3 s).

`presets/arena.json` has the exact names and values; the
[user guide](docs/USER-GUIDE.md) says what each control does.

There's nothing to install: the first time Arena or Avenue loads Radar, it writes them
into `Documents/Resolume Arena/Presets/Sources/SW Radar/` and
`Documents/Resolume Arena/Presets/Video Effects/SW Radar Over/` (Avenue's own folders in
Avenue) before Resolume reads those folders. Loaded anywhere but Resolume, it writes
nothing. No preset touches Direction, Audio (the FFT source picker), Audio Strobe, Scope
Size or the Sprites group, which is tied to your own picture file. SW Radar's also leave
Seed (which coastline) and Audio Contacts alone, and SW Radar Over's leave Mix and Arena's
Opacity. Radar only replaces a preset it wrote and you haven't changed: edit one and yours
stays, delete one and it stays gone. Delete the `SW Radar` or `SW Radar Over` folder to get
them back, or set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Status

**v0.3.1, and still early days.** v0.3.0 came out on 16 October 2026. There's a
[user guide](https://stoatworks-labs.com/software/radar/guide/)
([PDF](docs/USER-GUIDE.pdf)) and a [project page](https://stoatworks-labs.com/software/radar/).
v0.3.1 adds the presets above, and:

- Audio Strobe and Audio Contacts no longer fire on nearly every small change in the
  music. Resolume draws each frame more than once (for its output, its preview and
  thumbnails), and every draw with no time in it reset the onset detector, so almost any
  small rise counted as a beat. Now no time passed means nothing moves, and the preview and
  the output show the same.
- In SW Radar Over, soft edges and half-transparent parts of a clip echo at their proper
  strength instead of much too faintly. Resolume hands an effect its clip with the colour
  already multiplied by the alpha, and the plugin multiplied by it again.
- In SW Radar, the thin dark edge round the scope's circle when it's layered over other
  content is gone. Resolume reads a source's colour as straight, and the plugin wrote it
  already multiplied by its own transparency, so the soft edge was darkened twice.
- Both plugins give Resolume's drawing state back exactly as they found it, when they load,
  every frame and when they unload. Before, a host that left a pixel-upload buffer bound
  made every frame fail.
- Unloading no longer leaks a texture and a framebuffer per instance.
- The log works whatever your home folder's name contains (an apostrophe used to stop it).

**macOS, v0.3.1 in Resolume Arena 7.29**: Resolume has only driven it through its REST
API. Both plugins load, and every one of the eleven presets is listed under SW Radar or SW
Radar Over and recalls exactly the values `presets/arena.json` asks for, read back through
the API. Each was drawn there as a still on a test picture; none was watched moving, so the
sweep, the trails and the fixes above are proven by the harness, not in Resolume.

**v0.2.0 adds the sprites ([radar#5](https://github.com/stoatworks-labs/radar/issues/5)).**
They've been in Resolume Arena on Windows (below), never driven in Resolume on macOS.

**v0.3.0 adds Path, Start With, Head In and Sprite Colour,** from Steve's replies on radar#5.
They're measured by the harness (below), run in the browser demo, and have been in Resolume
Arena on Windows (below), never driven on macOS.
With every new control at its default the plugins render v0.2.0's picture to the bit:
the same 8-bit frames through `--pipe`, 600 frames at a time, sprites on and off, both
plugins, Sprite Count rising and falling mid-run.

Apart from Arena's REST API, the only host it's met on macOS is oxbow. `oxbow probe` reads the
bundles as a host does (`SW Radar` / `RA01` / source, `SW Radar Over` / `RA02` /
effect) and `oxbow selftest` renders 120 frames through each. There's no OpenFX
port, but there is a [browser demo](https://radar-demo.stoatworks-labs.com/)
(below). I built and measured it on macOS (Apple Silicon, M4 Max).

### In Resolume Arena, on Windows

v0.3.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 11 presets exactly; the gate passed 13 checks and failed none (4 skipped), though the gate couldn't exercise the controls (nothing loaded into Sprite File).

A build of the v0.3.0 code (CI's MSVC DLLs from 3943847, the same but for the version number)
loads, registers and renders in Resolume Arena 7.27.1 on software rendering (win-lab, Mesa
llvmpipe, no GPU, no sound device), with every control matching what the plugins declare (43 and
41 host controls) and Arena's log clean, in the fleet's Arena gate: 17 of 17 checks, with the
audio rows skipped, and the test alien loaded as the Sprite File in both. The sweep turns, so no
two grabs of the picture are alike, which puts the gate's noise floor high, and it could only
confirm some controls one at a time: 11 of the source's 35 valued controls and 8 of the effect's
34, with the rest inconclusive (none dead). The v0.3.0 controls are among the inconclusive ones,
as they would be: Path and Start With only act as sprites start. The harness's own sweep (every
one of the 71 parameters moves the picture) covers the rest. v0.2.0 passed the same gate with 40
and 38 controls, v0.1.0 with 29 and 27.

The sprites were also tried by hand in SW Radar, ten of them. At v0.2.0: the built-in blip, the
test alien as a PNG, the same PNG from a folder named with accents, emoji and katakana, a file
that isn't a picture (the blip, and a warning in the plugin's log naming the file and why), the
alien as a JPG (read by its brightest channel), then Hue, Saturation and Face Centre. At v0.3.0:
Transit with Start With 0 (they trickled in at the top and slid down), the picture's own colour
(the alien glowed green), Head In and Face Centre on Transit, then Closing with Start With 3 (three
near the rim, the rest arriving) and back to Phosphor. Each one looked as the harness says it
should. Software rendering says nothing about a GPU or about speed.

### What filming the release video found

The video is rendered through `ratest --pipe` (the source) and `ratest --over --pipe`
(Resolume's demo clips). Filming didn't turn up any defects, but it did find three things that
are now in the guide: at the
defaults the rain hides behind the land and under the gain (Land 0 and +10 dB show the cells);
a Range change under a long afterglow leaves the old map's ghost under the new one for
seconds; and a regular beat every half second at 24 rpm is a fifth of a turn, so Audio
Strobe's spokes stand still at five bearings.

What's measured, on this Mac, at 1280x720 and 320x180 on the GPU and at
320x180 on Apple's software renderer:

| | |
| --- | --- |
| beamwidth | a point target's arc has a half-power width of Beamwidth: 2.0025–2.0037 degrees at 2, 6.0008–6.0014 at 6, at R = 0.3 and 0.8, Sidelobes 0 and 1, each inside its derived bound; on the screen its linear width grows with R to half a pixel (11.70 and 29.65 px against 11.64 and 29.55 at 720p) |
| pulse | the streak's extent is c tau / 2 to **8×10⁻⁵ bins** at 1 and 4 µs, starting at the target's range and running outward; 17.25 px on the screen against 17.09 |
| sweep | every bin's paint count equals the crossings the clock predicts, exactly, at 25 rpm/60 fps (144 frames a rotation), 23 rpm (156.52), 59.94 fps, frames jittered 8–30 ms, anticlockwise, and 0.43 bins a frame |
| persistence | a target decays as A_f e^(−t/τ_f) + A_a e^(−t/τ_a) to **9×10⁻⁸** (flash) and **2×10⁻⁷** (afterglow) over 1.6 rotations, and the flash returns to its first level when the beam comes back 60/RPM later |
| radar equation | equal targets at R = 0.1–0.8 fall with slope −3.9998 (STC off), −2.0000 (n = 2) and 0.0000 (n = 4) |
| Over | bright squares in the clip become echoes at their bearing to 10⁻⁵ degrees and their range edges + c tau / 4 to half a clip pixel; Mix 1 is opaque; Mix 0 returns the clip, alpha and all, bit-exact |
| clock | from a host clock at 499,000,000 ms (a float resolves 32 ms there) the antenna turns to **7×10⁻¹¹ bins** of rate × elapsed over 600 frames, and every crossing is a paint |
| resize | the phosphor survives a resize mid-run bit-identical, both plugins, both ways |
| audio | the first frame after a clip trigger, loud, fires nothing; the next beat does; from v0.3.1 a repeat draw of the same instant moves nothing (see repeat draws) |
| repeat draws (v0.3.1) | every frame drawn three times at one host time, as Resolume draws for its output, preview and thumbnails, is the frame drawn once: 2 s of a beat under a busy mix, Audio Strobe and Audio Contacts on, three sprites, gives the same 8 onsets (v0.3.0's analyser fired 22) and the same phosphor and picture to the bit, both plugins, both rasters, on the GPU only (the software renderer isn't repeatable to the bit between two instances) (v0.3.0: 826,339 of the source's phosphor floats differed); 5 s of each plugin's 8-bit stream drawn three times is all 17,280,000 bytes of it drawn once (v0.3.0: 1,090,811 and 2,483,346 differed) |
| GL state | from v0.3.1 a host that keeps its own program, vertex array, array buffer, ten textures, read framebuffer, pixel pack and unpack buffers and layouts, blending, scissor, culling and depth test gets every one back from InitGL, each draw and DeInitGL, both plugins; 30 frames under that host draw what a clean host gets, to the bit on the GPU (within 10⁻⁵ on the software renderer), where v0.3.0 failed all 30; DeInitGL leaves no GL object of the plugin's alive (v0.3.0 left the beam table's texture and framebuffer) |
| alpha (v0.3.1) | SW Radar writes straight alpha, as Resolume reads a source: every one of the rim's 2,196 part-covered pixels at 1280x720 has the tube's own colour, and no transparent pixel has any (v0.3.0 darkened the rim); in SW Radar Over a white clip at alpha 0.5 lights the phosphor exactly as an opaque grey 0.5 does (v0.3.0: 598,106 of 8,388,608 floats off), a transparent clip lights nothing, and the output at Mix 0.5 is a valid premultiplied picture |
| log (v0.3.1) | 40 constructions of both plugins: the first takes 23–61 µs and none makes the log folder; the first InitGL makes it, through a path with a quote and a space in it, and the log says the plugin loaded |
| Arena presets (v0.3.1) | the preset XML compiled into both plugins is what `presets/arena.json` says (the preset kit's `build . --check`) |
| sprite file | a PNG's alpha is the mask texel for texel; a 300x200 one is box-filtered to 128x85 keeping its coverage to 10⁻⁵; a JPG is read by its brightest channel; a missing file, a text file named .png and a truncated PNG each give the built-in blip with the reason logged, and a bad file draws bit-for-bit what no file does; a path with accents, katakana and an emoji loads; the UTF-8 to UTF-16 widening Windows needs is exact on three paths and refuses six malformed ones |
| sprite threshold | the built-in blip is a disc Size x (1 − Threshold) across to 0.16–0.32 range bins at Threshold 0.2, 0.5, 0.8 |
| sprites | Sprite Count 1, 5 and 12 are 1, 5 and 12 blobs on the phosphor and on the screen; a square of Size 0.2 is 68.3–68.7 px against 68.4 (720p) and 204.5–205.0 bins against 204.8; a half-filled sprite's light sits a quarter of its size (93–107%) above its centre within 1.4 degrees of screen up (Upright) and of outward (Face Centre); Grow On Approach to 0.1 bins of Size x (1 + 3 (1 − R)) |
| sprite speed | read off the phosphor at every paint, at 60 and 24 fps, a sprite closes at 0.15000–0.15003 radii/s against 0.15, within 0.14 range bins of the law, reaches the centre within a frame of when it should and starts again at the rim; on the CPU, the law holds to 10⁻¹⁴ at 60, 24, 59.94 fps and jittered frames, and a wandering sprite is in the same place to 10⁻¹⁵ at 24, 60 and 240 fps |
| sprite beam | a sprite is 0 on the phosphor until the sweep first reaches it, then its share decays by the two-term law to 2×10⁻⁷ and its flash returns when the sweep does |
| sprite repeat | two instances, twelve wandering, growing, tinted alien sprites over clutter and noise: the same frame to the bit |
| sprite colour | Hue 1/3 is the untinted light turned 120 degrees, Saturation 0.75 its chroma x1.5, Saturation 0 grey, each to 10⁻⁶ |
| transit (v0.3.0) | read off the phosphor column by column at 60 and 24 fps, a sprite runs straight down its chord: every painted column within 0.25 range bins of the track, the fitted speed 0.24999–0.25000 radii/s against 0.25, its x within 0.04 bins of the entry point; it leaves at the bottom rim on the frame the law says and the next comes in at the top rim; on the CPU the law holds to 10⁻¹⁴ at 60, 24, 59.94 fps and jittered frames; 2,273 entry points are uniform over the middle 85% (Kolmogorov-Smirnov 0.013 against 0.034); the weave at Stability 0 is across the track only and never leaves the scope; Grow On Approach on Transit follows the range law to under 0.6 range bins |
| start with (v0.3.0) | Start With 2 of 8: the count painted each rotation is the schedule's in all 16 rotations with no arrival or exit in them, rising 2, 4, 5, 6, 8; in 108 cases (both paths, every Spread and Stability, Start With 0, 3 and 7, Sprite Count jumped up or dragged up a step a frame) no sprite leaves before the last latecomer is in (closest call 0.25 s); dragged up, the latecomers still each arrive in their own share of the window; a latecomer comes in at the rim on its exact moment at any frame rate (to 10⁻¹⁴); Sprite Speed 0 holds them back; two instances paint the same phosphor |
| stability (v0.3.0) | a jump of Stability from 1 to 0 and back moves no sprite at all in the frame it lands on, on either path (it moved them up to 0.31 radii before review); the next sprite takes the new weave |
| head in (v0.3.0) | the top-half sprite's light sits within 0.6 degrees of inward on both paths, and the asymmetric alien's within 0.9 degrees, at 98–102% of its silhouette's offset |
| picture colour (v0.3.0) | the alien's sprites glow its own green, (115, 242, 89) / 255, to 3×10⁻⁷ in chromaticity, and Hue turns that; on Phosphor every sprite pixel is the phosphor's flash and afterglow to 4×10⁻⁷; the blip and the grey panda on Picture draw exactly what Phosphor does |
| negative controls | **33** deliberately wrong models, **all 33** detected (from v0.3.1, an analyser that snaps on a draw with no time in it is one) |
| mutants | **13** one-character changes (five GLSL, eight C++), **all 13** caught |
| dead controls | **71** parameters over both plugins, all live |

Render cost (`ratest --bench`, the defaults, the median frame, on a machine
shared with other builds): **SW Radar 0.34 ms at 720p, 0.39 at 1080p, 0.74 at
4K; SW Radar Over 0.28, 0.43 and 1.17 ms**, which is 2–7% of a 60 fps frame. The
GPU paints only the wedge the antenna swept; the decay is timed per bearing on
the CPU. Sixteen sprites add nothing measurable to those numbers on this GPU; on
Apple's software renderer twelve big ones cost about an eighth of a second a frame at 320x180.
At 1080p with sixteen aliens, Transit costs what Closing does: 0.41 against 0.43 ms on
SW Radar and 0.47 against 0.50 on SW Radar Over, inside the bench's noise.

What **isn't** verified yet:

- **In Resolume on macOS, only driven through Arena's REST API** (v0.3.1 loads, and its
  presets list, recall and draw as stills), and on Windows only on software rendering with
  no sound device: its FFT bins and real audio are untested in a host. Nobody has watched
  the sweep turn in Arena's own window, and the v0.3.1 fixes are proven by the harness, not
  in Resolume.
- **The sprites have been in Resolume only on Windows**, in Arena on software rendering (above),
  never driven on macOS (the presets leave them alone); the file dialog there is untested in a host.
- **A real P7's afterglow is a power law.** Jankowiak's compilation of the EIA/JEDEC
  phosphor tables (checked for this release) lists P7's long component as an inverse
  power law; here it's an exponential with the time constant you set.
- **The phosphor is stretched to video rates.** Real P7 flashes for microseconds;
  here the flash lasts a few frames so the sweep's leading edge shows, and the
  colours are chosen by eye, not computed from spectra.
- **Distributed returns are normalised.** A wider beam or a longer pulse blurs a
  coast but doesn't brighten it, as it physically would. Point targets follow
  the radar equation exactly.
- **Beamwidth is the two-way width** (what a target paints); a datasheet's
  one-way beamwidth is √2 wider for the same antenna.
- **The synthetic sea is made to look right**, not measured: the land's fBm, its
  shadow, the clutter law, the rain, the contacts' speeds (in scope units, so
  Range zooms the land and leaves the traffic).
- The textbook physics (the radar equation, STC, c tau / 2) was checked against
  published summaries for this release, not against the textbook itself.

No OpenFX port yet.

## Browser demo

**<https://radar-demo.stoatworks-labs.com/>**: both plugins, with their own
controls and defaults. The five render passes are the plugin's own GLSL,
spliced unedited into `demo/shaders.js` (`demo/tools/check_shaders.py`, run by
`tools/verify.sh`, fails on a changed character). The CPU half (the antenna
and its crossed-bin rule, the per-column crossing timing, the clock, the
contacts and the rain's drift, the sprites' motion and mask, and every
conversion) is a JavaScript port in `demo/plugin.js` that **nothing checks but a
reader**. There's no audio in a browser, so Audio, Audio Strobe and Audio
Contacts are missing, and Contacts, Seed, Sprite Count and Start With are
dropdowns (Seed 0–99). Sprite File is a choice of the blip and the two test sprites, plus a
button to use a picture of your own, which never leaves the page. The Over runs
on the page's generated clips. From v0.3.1 the page puts the source's straight-alpha
picture onto its premultiplied canvas the way Resolume does; the presets are Resolume's
menu, not a control, so the page doesn't have them.
It's a demo rather than the plugin, and the page says what it doesn't reproduce.

## Build

C++17 + GLSL 4.10, CMake, FFGL 2.1 (SDK vendored as a submodule). macOS builds
are universal (arm64 + x86_64); Windows needs GLEW via vcpkg.

    git clone --recursive https://github.com/stoatworks-labs/radar
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build
    cmake --install build          # both bundles into Resolume's Extra Effects

## Building and testing

The offline harness renders the real plugin classes headlessly:

    ./build/ratest --out /tmp/scope.png --frames 600      the source
    ./build/ratest --over --out /tmp/over.png             the effect, on a harbour card
    ./build/ratest --arc          a point target's arc is Beamwidth wide, at two ranges
    ./build/ratest --pulse        its streak is c tau / 2, outward
    ./build/ratest --sweep        every bearing painted once a rotation, at any frame rate
    ./build/ratest --persist      the two-term decay, and the repaint
    ./build/ratest --r4           R^-4 with STC off, flat at n = 4
    ./build/ratest --over-check   the clip's squares where the polar mapping puts them
    ./build/ratest --prime        no audio event on the trigger frame
    ./build/ratest --resize       the phosphor survives a resize
    ./build/ratest --clock        Resolume's 499 million ms clock, in double; a repeat draw takes no time
    ./build/ratest --state        a busy host's GL state handed back by InitGL, each draw and DeInitGL; nothing leaked
    ./build/ratest --redraw       every frame drawn three times at one host time is the frame drawn once (GPU)
    ./build/ratest --alpha        the source writes straight alpha; the Over reads and writes premultiplied
    ./build/ratest --diag         a constructor in microseconds, the log through a path with a quote (run it on its own)
    ./build/ratest --sprite-file  a PNG's alpha or a JPG's brightest channel; the blip for a bad file
    ./build/ratest --sprite-threshold   the blip is Size x (1 - Threshold) across
    ./build/ratest --sprites      count, size, orientation and growth off the painted picture
    ./build/ratest --sprite-speed a sprite closes at Sprite Speed, read off the phosphor
    ./build/ratest --sprite-beam  dark until the sweep, then the phosphor's decay
    ./build/ratest --sprite-repeat      the same settings and clock, the same frame
    ./build/ratest --sprite-colour      Hue turns the phosphor's colours, Saturation scales them; Picture's colour
    ./build/ratest --sprite-transit     Transit's straight southward track, read off the phosphor
    ./build/ratest --sprite-arrivals    Start With: the painted count follows the arrival schedule
    ./build/ratest --sprite-utf16 --sprite-motion --sprite-path   (no GL) the Windows path, the motion laws
    ./build/ratest --sweep-law --cues --names   (no GL)
    ./build/ratest --negative     every check above, against a wrong model
    ./build/ratest --offline      the no-GL subset and its negative controls (what CI runs)
    tools/mutate.sh               one character changed, a check must fail
    python3 tools/sweep.py        no control is silently dead
    ./build/ratest --bench        720p through 4K, both plugins
    ./build/ratest --repeat 3 ... any mode or check with each frame drawn three times, as Resolume does
    ./build/ratest --music ...    the beat under a busy mix, every FFT bin moving every frame
    tools/verify.sh               all of it, the software renderer too, in about seven minutes

CI runs only `--offline` and the shaders through glslc. None of v0.3.1's new checks
(`--redraw`, `--alpha`, `--diag`, the rewritten `--state`, verify.sh's Repeat draws and
Arena presets steps) runs there: they need a GL context, or the preset kit, and run in
`tools/verify.sh` on this Mac.

The presets in Resolume's menu are written by hand in `presets/arena.json`.
`arena_presets.py build .`, from the fleet's preset kit
(stoatworks-backend/resolume-presets), turns that into the XML under
`presets/arena/`, which is committed and compiled into both plugins, and
`tools/verify.sh` checks it is current.

Filming uses the fleet's frame format and cue sheets:

    ./build/ratest --pipe --frames 1800 --size 1280x720 --script cues.txt \
      | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - radar.mp4
    ffmpeg -i clip.mov -f rawvideo -pix_fmt rgba -s 1280x720 - \
      | ./build/ratest --over --pipe --size 1280x720 \
      | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - over.mp4

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->

## Licence

MIT.

The physics is the textbook radar: the range equation, sensitivity time
control, range resolution c tau / 2, the Gaussian and uniform-aperture antenna
patterns, and the P7 phosphor's two-component persistence. None of it's copied
from anyone's source.
