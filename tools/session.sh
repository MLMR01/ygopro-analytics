#!/usr/bin/env bash
# Privileged Linux supervisor entry point. Run from the repository root.
set -euo pipefail
umask 077
mode=$1 dir=$2
inputs=${INPUTS:-build/inputs}
worker=${WORKER:-build/duel-worker}
source upstream.lock
identity() {
  for pair in "core:$CORE_COMMIT" "scripts:$SCRIPTS_COMMIT"; do
    tree="$inputs/${pair%%:*}"
    test "$(git -C "$tree" rev-parse HEAD)" = "${pair#*:}"
    test -z "$(git -C "$tree" status --porcelain --untracked-files=all)"
  done
  printf '%s  %s\n' "$CATALOG_SHA256" "$inputs/cards.cdb" | sha256sum -c --status
  for path in upstream.lock "$worker" "$(dirname "$worker")/libocgcore.so" "$dir/profile"; do
    sha256sum "$path" | cut -d' ' -f1
  done
}
case "$mode" in
record)
  mkdir -m 700 "$dir"
  cp -- "$3" "$dir/profile"
  cp upstream.lock "$dir/upstream.lock"
  identity > "$dir/identity.v1"
  "$worker" "$inputs/cards.cdb" "$inputs/scripts" "$dir/profile" "$4" "$5" "$dir/diagnostic"
  (cd "$dir" && sha256sum diagnostic/seat{0,1}.responses diagnostic/raw.hex > complete.sha256)
  ;;
replay)
  cmp upstream.lock "$dir/upstream.lock"
  identity | cmp - "$dir/identity.v1"
  (cd "$dir" && sha256sum --status -c complete.sha256)
  scratch=$(mktemp -d)
  trap 'rm -rf -- "$scratch"' EXIT
  "$worker" "$inputs/cards.cdb" "$inputs/scripts" "$dir/profile" \
    "$dir/diagnostic/seat1.responses" "$scratch/view1" "$scratch/replayed" \
    < "$dir/diagnostic/seat0.responses" > "$scratch/view0"
  for file in raw.hex seat0.responses seat1.responses; do
    cmp "$scratch/replayed/$file" "$dir/diagnostic/$file"
  done
  ;;
*) exit 2 ;;
esac
