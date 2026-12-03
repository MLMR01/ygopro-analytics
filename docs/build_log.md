# Phase 0 build log

## Current project status

The source assessment and native smoke test were performed in a separate assessment workspace. This repository records the evidence and plan. The documentation initialization did not download engine dependencies or rerun the build. There is no checked-in build target, native host, or Python implementation.

## Native build evidence

| Item | Previously verified result |
| --- | --- |
| Source | Parent, core, and script pins match the [dependency inventory](dependency_inventory.md). Upstream checkouts were clean after the assessment. |
| Environment | Linux x86-64, GCC `14.2.0` (Debian `14.2.0-19`) |
| Lua archive | `lua-5.4.8.tar.gz`, SHA-256 `4f18ddae154e793e46eeab727c59ef1c0c0c2b744e7b94219710d76f530629ae` |
| Build | Direct GCC C++14 build of a 64-bit ELF `libocgcore.so` with Lua compiled as C++ and linked into the library. See the [compilation method](build_plan.md#phase-0-compilation-method). |
| ABI | `nm -D --defined-only` confirmed `create_duel_v2`, `process`, `query_field_info` and `set_responseb` among the inspected exports. |
| Dynamic libraries | `ldd` showed `libstdc++`, `libm`, `libgcc_s` and `libc`, plus the platform loader and vDSO. |
| Native smoke | Loaded the three pinned helpers, inserted synthetic card records into both decks, verified opening hand counts, drained messages, reached the first decision and accepted an integer end-turn response that produced further engine output. Teardown succeeded. |

The assessment did not establish a completed duel, real-card effect coverage, a byte-response integration test, or a Windows/macOS build. Full prompt decoding and deterministic replay remain future gates.

## Card database assessment

The assessment inspected [MyCard’s zh-CN snapshot](https://github.com/mycard/ygopro-database/blob/91d921597cbef26a8acccc6e07921989b3829b6d/locales/zh-CN/cards.cdb) at `91d921597cbef26a8acccc6e07921989b3829b6d`.

- SHA-256 was `549e2ba224b0e30cb177181d1f4da9aa84c874d21096352402a1e84d2ffdce19`.
- Read-only SQLite `PRAGMA quick_check` returned `ok`. The reference loader’s expected columns were present. All 15,250 `datas` rows joined to `texts` by `id`.
- A static comparison applying the core’s script eligibility and alternate-art code resolution found 978 eligible rows without a matching file in the pinned script set. This checks file presence and schema compatibility. Runtime script compatibility and distribution rights remain unresolved.

The first native milestone is a complete real-card fixture duel under a pinned profile, with a decoded win, response coverage, and a reproducible trace.
