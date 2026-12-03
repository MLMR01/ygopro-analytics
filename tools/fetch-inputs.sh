#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
source upstream.lock
destination=${1:-build/inputs}
mkdir -p "$destination"
stage=$(mktemp -d "$destination/.stage.XXXXXX")
trap 'rm -rf -- "$stage"' EXIT
snapshot() {
  local name=$1 repository=$2 revision=$3
  if [[ ! -d "$destination/$name" ]]; then
    git init -q "$stage/$name"
    git -C "$stage/$name" fetch -q --depth=1 "$repository" "$revision"
    git -C "$stage/$name" checkout -q --detach FETCH_HEAD
    test "$(git -C "$stage/$name" rev-parse HEAD)" = "$revision"
    mv -T "$stage/$name" "$destination/$name"
  fi
  test "$(git -C "$destination/$name" rev-parse HEAD)" = "$revision"
  test -z "$(git -C "$destination/$name" status --porcelain --untracked-files=all)"
}
download() {
  local url=$1 checksum=$2 file=$3
  if [[ ! -f "$destination/$file" ]]; then
    curl --fail --silent --show-error --location --retry 3 "$url" -o "$stage/$file"
    printf '%s  %s\n' "$checksum" "$stage/$file" | sha256sum --check
    mv "$stage/$file" "$destination/$file"
  fi
  printf '%s  %s\n' "$checksum" "$destination/$file" | sha256sum --check
}
snapshot core https://github.com/Fluorohydride/ygopro-core.git "$CORE_COMMIT"
snapshot scripts https://github.com/Fluorohydride/ygopro-scripts.git "$SCRIPTS_COMMIT"
download "https://www.lua.org/ftp/lua-$LUA_VERSION.tar.gz" "$LUA_SHA256" "lua-$LUA_VERSION.tar.gz"
download "https://www.sqlite.org/2025/sqlite-amalgamation-$SQLITE_RELEASE.zip" "$SQLITE_SHA256" "sqlite-amalgamation-$SQLITE_RELEASE.zip"
download "https://raw.githubusercontent.com/mycard/ygopro-database/$CATALOG_COMMIT/locales/zh-CN/cards.cdb" "$CATALOG_SHA256" cards.cdb

# Compare reused trees against fresh extractions of the verified archives.
tar -xzf "$destination/lua-$LUA_VERSION.tar.gz" -C "$stage"
unzip -q "$destination/sqlite-amalgamation-$SQLITE_RELEASE.zip" -d "$stage"
for spec in "lua:lua-$LUA_VERSION" "sqlite:sqlite-amalgamation-$SQLITE_RELEASE"; do
  name=${spec%%:*}
  directory=${spec#*:}
  if [[ -d "$destination/$name" ]]; then
    diff -qr "$stage/$directory" "$destination/$name"
  else
    mv -T "$stage/$directory" "$destination/$name"
  fi
done
