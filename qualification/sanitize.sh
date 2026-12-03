#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
export ASAN_OPTIONS=detect_leaks=1
export UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1
make -j2 BUILD=build/sanitize INPUTS=build/inputs \
  CXX='g++ -fsanitize=address,undefined -fno-omit-frame-pointer' \
  CC='gcc -fsanitize=address,undefined -fno-omit-frame-pointer' check
