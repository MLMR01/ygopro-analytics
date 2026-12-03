# Native compilation and validation plan

## Baseline

The first target is a Linux x86-64 shared library. The pinned core compiled with GCC 14.2 and Lua 5.4.8 in Phase 0. Phase 1 uses the project-owned [Makefile](../Makefile) and [input lock](../upstream.lock). The Phase 0 compilation method below remains available for comparison. The checked-in upstream CMake file relies on an external `AutoFiles` helper. The standalone Premake recipe and CI provide the build reference. [Standalone CI](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/.github/workflows/build.yml)

1. Verify parent, core, scripts, Lua checksum, compiler and target architecture against the [dependency inventory](dependency_inventory.md). Record card catalog, formats and banlists separately.
2. Compile all core root C++ translation units using C++14. Compile Lua sources as C++ and exclude `lua.c`, `luac.c`, `linit.c` and `onelua.c`. Use PIC and `LUA_USE_LINUX` for the Linux shared build. Export the functions marked by `OCGCORE_API`. Keep objects and generated files outside source trees.
3. Inspect the binary and symbols with `file`, `nm -D` and `ldd`. Confirm key exports and the absence of desktop dependencies. Capture command, pins, compiler version and output.
4. Run a native fixture with a verified real-card subset. Exercise helper and effect scripts, ordered deck setup, opening draws, integer and byte responses, at least one query cross-check, a decoded win, and teardown.
5. Replay the ordered inputs and response trace with the same pins and compare normalized output. Add cases for missing scripts/cards, invalid responses, hidden state redaction, and large query results before exposing a Python interface.

## Phase 0 compilation method

The prior assessment linked core and Lua directly with GCC. With staged sources at `ygopro/ocgcore` and `lua-5.4.8/src`, the Bash command is:

```bash
mkdir -p core-build
mapfile -t lua_sources < <(
  find lua-5.4.8/src -maxdepth 1 -name '*.c' \
    ! -name lua.c ! -name luac.c ! -name linit.c ! -name onelua.c | sort
)
g++ -std=c++14 -O2 -fPIC -shared -fvisibility=hidden -DLUA_USE_LINUX \
  -I lua-5.4.8/src -o core-build/libocgcore.so ygopro/ocgcore/*.cpp \
  -x c++ "${lua_sources[@]}" -x none -ldl -lm
nm -D --defined-only core-build/libocgcore.so
ldd core-build/libocgcore.so
```

Windows and macOS builds and cross-platform replay equivalence remain open. Use `make inputs` followed by `make -j2 check` for the Linux fixture. Set `INPUTS` and `BUILD` to use a separately verified input or output directory. [Build log](build_log.md)
