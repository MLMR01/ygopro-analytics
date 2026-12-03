#!/usr/bin/env bash
set -euo pipefail
executable=$1
inputs=$2
output=$3
source upstream.lock

test "$(git -C "$inputs/core" rev-parse HEAD)" = "$CORE_COMMIT"
test "$(git -C "$inputs/scripts" rev-parse HEAD)" = "$SCRIPTS_COMMIT"
for source_tree in core scripts; do
  test -z "$(git -C "$inputs/$source_tree" status --porcelain --untracked-files=all)"
done
printf '%s  %s\n' "$CATALOG_SHA256" "$inputs/cards.cdb" | sha256sum --check
test_dir=$(mktemp -d "$output/fixture.XXXXXX")
cp upstream.lock "$test_dir/inputs.lock"
run() {
  local name=$1
  shift
  timeout 30 "$executable" "$inputs/cards.cdb" "$inputs/scripts" "$test_dir/$name.trace" \
    "$test_dir/$name.responses" "$test_dir/$name.compat" "$@"
}
run record
run replay "$test_dir/record.responses"
for suffix in trace responses compat; do
  cmp "$test_dir/record.$suffix" "$test_dir/replay.$suffix"
done
grep -qx 'winner=0 reason=1 opponent_lp=0' "$test_dir/record.trace"
grep -qx '15 0 bytes 0100' "$test_dir/record.responses"
test "$(wc -l < "$test_dir/record.compat")" -eq 7
sha256sum "$test_dir/record.trace" "$test_dir/record.responses" "$test_dir/record.compat"

expect_failure() {
  local case_name=$1 expected=$2
  shift 2
  if "$@" >"$test_dir/$case_name.log" 2>&1; then
    echo "unexpected success: $case_name" >&2
    exit 1
  fi
  grep -Fq "$expected" "$test_dir/$case_name.log"
}
sed '1s/ int .*/ int 7/' "$test_dir/record.responses" > "$test_dir/bad-int"
sed 's/^15 0 bytes 0100$/15 0 bytes 01ff/' "$test_dir/record.responses" > "$test_dir/bad-byte"
head -n -1 "$test_dir/record.responses" > "$test_dir/short"
cp "$test_dir/record.responses" "$test_dir/long"
printf '11 0 int 7\n' >> "$test_dir/long"
expect_failure invalid-int 'does not match the live fixture prompt' run invalid-int "$test_dir/bad-int"
expect_failure invalid-byte 'does not match the live fixture prompt' run invalid-byte "$test_dir/bad-byte"
expect_failure short 'history ended before the duel' run short "$test_dir/short"
expect_failure trailing 'history has trailing input' run trailing "$test_dir/long"
mkdir "$test_dir/incomplete-scripts"
for file in constant.lua utility.lua procedure.lua c40619825.lua c76103675.lua; do
  ln -s "$(realpath "$inputs/scripts/$file")" "$test_dir/incomplete-scripts/$file"
done
expect_failure missing-script c19523799.lua timeout 30 "$executable" "$inputs/cards.cdb" \
  "$test_dir/incomplete-scripts" "$test_dir/missing.trace" "$test_dir/missing.responses" "$test_dir/missing.compat"
expect_failure output-collision 'outputs must have distinct paths' "$executable" "$inputs/cards.cdb" \
  "$inputs/scripts" "$test_dir/same" "$test_dir/same" "$test_dir/unused"
printf 'fixture: replay, both seat views, protocol coverage, and negative checks passed (%s)\n' "$test_dir"
