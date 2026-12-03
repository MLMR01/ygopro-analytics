#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
dir=build/qualification
out=qualification/results
mkdir -p "$dir" "$out"
# Adapt only the test copy to allow supplying explicit seeds and ordered decks.
sed -e 's/^const std::array<std::vector<uint32_t>, 2> decks/std::array<std::vector<uint32_t>, 2> decks/' \
    -e 's/^constexpr std::array<uint32_t, SEED_COUNT> seeds/std::array<uint32_t, SEED_COUNT> seeds/' native/fixture.cpp > "$dir/fixture.cpp"
flags=(-std=c++17 -O2 -I"$dir" -Inative -Ibuild/inputs/core -Ibuild/inputs/sqlite)
g++ "${flags[@]}" -include random qualification/driver.cpp native/protocol.cpp build/sqlite.o -Lbuild -locgcore -Wl,-rpath,"$PWD/build" -o "$dir/worker"
g++ "${flags[@]}" -fsanitize=address,undefined -fno-sanitize-recover=all qualification/conformance.cpp native/protocol.cpp -o "$dir/conformance"
ASAN_OPTIONS=detect_leaks=1 "$dir/conformance"
for mode in cycles seeds; do
  "$dir/worker" build/inputs/cards.cdb build/inputs/scripts "$mode" > "$out/$mode.log"
done
python3 qualification/repeat.py
python3 qualification/inspect.py
python3 qualification/summary.py
