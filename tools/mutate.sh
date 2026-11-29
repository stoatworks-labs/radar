#!/usr/bin/env bash
#
# Mutation testing: change ONE character of the shipped code and require that a
# check fails. A check that still passes against a mutant was not looking at
# the code it claims to cover -- and a harness that compiled its own copy of
# the shaders would pass every GLSL mutant here.
#
# Each mutant is a copy of the tree in a temporary directory (the FFGL SDK and
# stb_image are symlinked, not copied), built arm64-only, with only the named check run.
#
#     tools/mutate.sh
#
set -euo pipefail

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

# file | the exact text | its one-character mutant | the check that must fail | what it is
MUTANTS=(
	"source/Shaders.cpp|float g  = exp( -LN2 * q * q );|float g  = exp( -LN2 * q / q );|--arc|GLSL: the Gaussian beam's q * q -> q / q"
	"source/Shaders.cpp|min( hi, tg.y + PulseExtent )|min( hi, tg.y - PulseExtent )|--pulse|GLSL: the pulse runs inward, + -> -"
	"source/Shaders.cpp|return texelFetch( Phosphor, ivec2( c, r ), 0 ) * fade;|return texelFetch( Phosphor, ivec2( c, r ), 0 ) / fade;|--persist|GLSL: the composite divides by the fade, * -> /"
	"source/Sweep.h|first = floorToInt( b0 ) + 1;|first = floorToInt( b0 ) + 2;|--sweep|C++: the wedge starts a bin late, 1 -> 2"
	"source/Shaders.cpp|/ ( 2.0 * box.zw ) + 0.5|/ ( 4.0 * box.zw ) + 0.5|--sprites|GLSL: every sprite drawn twice its size, 2.0 -> 4.0"
	"source/Swarm.cpp|p.range      = std::max( 0.0, 1.0 - s.travelled );|p.range      = std::max( 0.0, 1.5 - s.travelled );|--sprite-motion|C++: sprites start half a radius out, 1.0 -> 1.5"
	"source/Swarm.cpp|: half - along;|: half + along;|--sprite-path|C++: Transit runs north from the top rim, - -> +"
	"source/Swarm.h|constexpr double kArrivalShare = 0.85;|constexpr double kArrivalShare = 1.85;|--sprite-arrivals|C++: the latecomers' window more than a crossing, 0.85 -> 1.85"
	"source/Radar.cpp|headIn ? -std::sin( placed.bearing )|headIn ? +std::sin( placed.bearing )|--sprites|C++: Head In mirrored east for west, - -> +"
	"source/SpriteImage.cpp|sum[ c ] += m * ( p[ c ] / 255.0 );|sum[ c ] += m * ( p[ 2 ] / 255.0 );|--sprite-file|C++: the picture's colour all blue channel, c -> 2"
	"source/Swarm.cpp|length - kArrivalShare * shortestTrack|length + kArrivalShare * shortestTrack|--sprite-path|C++: the ones on at once past the first stretch of their track, - -> +"
	"source/Audio.cpp|return snap ? 1.0f : 0.0f;|return snap ? 1.0f : 1.0f;|--redraw|C++: a draw with no time in it snaps the analyser (a whole release per repeat), 0 -> 1"
	"source/Shaders.cpp|FragColor = vec4( inside > 0.0 ? tube : vec3( 0.0 ), inside );|FragColor = vec4( inside > 1.0 ? tube : vec3( 0.0 ), inside );|--alpha|GLSL: the source's rim loses its colour, 0.0 -> 1.0"
)

caught=0
for entry in "${MUTANTS[@]}"; do
	IFS='|' read -r file original mutant check what <<<"$entry"
	tree="$WORK/tree"
	rm -rf "$tree"
	mkdir -p "$tree/external"
	cp -R "$REPO/source" "$REPO/tools" "$REPO/cmake" "$REPO/CMakeLists.txt" "$tree/"
	ln -s "$REPO/external/ffgl" "$tree/external/ffgl"
	ln -s "$REPO/external/stb" "$tree/external/stb"

	python3 - "$tree/$file" "$original" "$mutant" <<'PY'
import sys, pathlib
path, original, mutant = pathlib.Path(sys.argv[1]), sys.argv[2], sys.argv[3]
text = path.read_text()
if text.count(original) != 1:
    sys.exit(f"mutation target found {text.count(original)} times in {path}: '{original}'")
if sum(a != b for a, b in zip(original, mutant)) != 1 or len(original) != len(mutant):
    sys.exit("a mutant must differ by exactly one character")
path.write_text(text.replace(original, mutant))
PY

	printf '\n== mutant: %s\n' "$what"
	cmake -S "$tree" -B "$tree/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 >/dev/null
	cmake --build "$tree/build" --target ratest -j"$(sysctl -n hw.ncpu)" >/dev/null 2>&1
	if "$tree/build/ratest" "$check" >"$WORK/log" 2>&1; then
		printf '   FAIL  %s still PASSES -- the check does not cover this code\n' "$check"
	else
		printf '   ok    %s fails against the mutant:\n' "$check"
		{ grep -E '^  FAIL' "$WORK/log" || true; } | head -2 | cut -c1-160 | sed 's/^/        /'
		caught=$(( caught + 1 ))
	fi
done

printf '\nmutants: %d, caught: %d\n' "${#MUTANTS[@]}" "$caught"
[[ "$caught" -eq "${#MUTANTS[@]}" ]]
