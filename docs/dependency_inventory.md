# Dependency inventory

## Source-verified baseline

| Input | Pin | Role |
| --- | --- | --- |
| [Fluorohydride/ygopro](https://github.com/Fluorohydride/ygopro/tree/b3301c9d56a401dc5364649b0995df1b3d810d65) | `b3301c9d56a401dc5364649b0995df1b3d810d65` | Reference application and source of both gitlinks |
| [Fluorohydride/ygopro-core](https://github.com/Fluorohydride/ygopro-core/tree/e5ce3178a7d78d3d31de0ef40993cb83b34772ce) | `e5ce3178a7d78d3d31de0ef40993cb83b34772ce` | Exact engine revision |
| [Fluorohydride/ygopro-scripts](https://github.com/Fluorohydride/ygopro-scripts/tree/cfbb14cdbf7b2095db543f2620eb2e88b0fb9220) | `cfbb14cdbf7b2095db543f2620eb2e88b0fb9220` | Exact script revision |
| [Lua](https://www.lua.org/ftp/lua-5.4.8.tar.gz) | 5.4.8 | Runtime compiled as C++ per pinned core CI |

## Classification

| Class | Files and libraries |
| --- | --- |
| Mandatory for compilation | Core root translation units and headers, C++14-capable toolchain, Lua headers and runtime sources compiled as C++, platform C/C++ runtime |
| Mandatory for real-card execution | Native host, compatible card records, `script/constant.lua`, `utility.lua`, `procedure.lua`, and required `c<code>.lua` scripts |
| Optional for host features | SQLite for direct `.cdb` reads, `.ydk` import, `lflist.conf` for a format policy, `strings.conf` for display, and liblzma for compatible compressed `.yrp` replay support |
| Phase 1 fixture build | GNU Make and Bash orchestrate GCC, Git, curl, tar, unzip, and GNU coreutils. The fixture reads the pinned MyCard database with SQLite 3.50.4. The shared core target itself has no SQLite dependency. |
| Optional build tooling | Premake 5 beta 7 reproduces the upstream CI recipe. |
| Optional references | `gframe/data_manager.cpp`, `deck_manager.cpp`, `single_duel.cpp`, `single_mode.cpp`, `replay_mode.cpp`, `duelclient.cpp`, and `client_card.cpp` |
| Excluded from the offline target | Desktop executable, modified Irrlicht, FreeType, JPEG/PNG/zlib, OpenGL and OS window libraries, DirectX, libevent and thread support, miniaudio and Ogg/Opus/Vorbis, fonts, textures, card images, and sound |

OCGCore consumes `card_data` through a callback. A direct SQLite catalog loader is one host implementation. The desktop loader joins `datas` to `texts` on `id` and depends on Irrlicht filesystem types. Its conversion behavior is the reference for packed archetypes and scales, Link markers in `def`, signed stats, artwork aliases, and same-name-by-rule codes. [Database schema](https://github.com/Fluorohydride/ygopro/wiki/Card-Database) · [Reference loader](https://github.com/Fluorohydride/ygopro/blob/b3301c9d56a401dc5364649b0995df1b3d810d65/gframe/data_manager.cpp)

## Database selection

The parent has no database gitlink. Phase 0 verified the schema of one MyCard candidate and found a script coverage gap. Prefer a dated, provenance-checked Fluorohydride-compatible release or a verified subset of the candidate. Audit original-code resolution, tokens and other generated cards, and script execution before approving a pool. An engine fork or database with a matching schema still requires its own compatibility review. [Candidate evidence](build_log.md#card-database-assessment)
