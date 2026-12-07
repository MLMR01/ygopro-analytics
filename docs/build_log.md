# Build log

## Phase 0 status at the documentation handoff

The source assessment and native smoke test were performed in a separate assessment workspace. This repository records the evidence and plan. The documentation initialization did not download engine dependencies or rerun the build. At the Phase 0 handoff there was no checked-in build target, native host, or Python implementation.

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

## Phase 1 verification

Phase 1 starts from `main` at `27bff00a272d197d242166c954b65cc41b011179`. The [input lock](../upstream.lock) records the tested engine and script Git revisions, catalog Git revision and checksum, and the SHA-256 checksums of the Lua 5.4.8 and SQLite 3.50.4 archives. Both freshly fetched Git input trees were clean after the build and tests. No upstream source files were edited.

### Commands and results

The following commands used the newly populated input directory and a separate output directory. The executable and protocol tests built on Linux x86-64 with GCC 14.2.0 (Debian 14.2.0-19).

```bash
make inputs INPUTS=/workspace/work/phase1-inputs
make -j2 check INPUTS=/workspace/work/phase1-inputs
sha256sum build/libocgcore.so
```

A fresh Alpine 3.22 Linux x86-64 container used image `alpine@sha256:49340b346798875b5592e5d420241f2f9cfba5f47e62ebb1446a1b34734e898f`. It mounted the project and verified inputs read-only, and mounted a fresh output directory. The container installed its own toolchain and ran:

```bash
apk add --no-cache g++ make bash file binutils
g++ --version
make BUILD=/out INPUTS=/inputs core
file /out/libocgcore.so
nm -D --defined-only /out/libocgcore.so
ldd /out/libocgcore.so
```

The container compiled a new x86-64 ELF shared library with Alpine GCC 14.2.0 and musl. `nm` confirmed `create_duel_v2`, `process`, `query_field_info`, and `set_responseb`. `ldd` showed musl, `libstdc++` and `libgcc_s`. The Alpine library SHA-256 was `bf9baa8e880b0ce0882fcb2edac40e0b8f7d8446496124edb4aad93fef3c3c26`. The Debian library SHA-256 was `1e8bc4273f08acfc83aa935a1fe67ea7c074eb18ba7ebe808df976f49c461254`. Build hashes identify these binaries. Trace equivalence is a runtime check.

The full suite also ran in a fresh container at the same Alpine image digest. From `/tmp`, it installed the test prerequisites, marked only the two read-only input repositories as safe, and ran:

```bash
apk add --no-cache g++ make bash git coreutils
git config --global --add safe.directory /inputs/core
git config --global --add safe.directory /inputs/scripts
make -C /project -j2 BUILD=/out INPUTS=/inputs check
```

Record and replay matched on Alpine. All three output checksums also matched the Debian run for this fixture.

### Native acceptance evidence

| Check | Result |
| --- | --- |
| Real database and scripts | Seven catalog-backed cards loaded. The three Lua helpers and three applicable card scripts were available and loaded. See the [compatibility report](card_script_compatibility.md). |
| Integer and byte responses | 16 integer responses and five byte responses passed. The target-selection payload `0100` selected one candidate at index zero. The other byte responses were placements. |
| Lua effects and terminal event | Axe of Despair equipped to Gargoyle and raised its uncached queried ATK from 1,000 to 2,000. Ookazi dealt 800 damage. The decoder observed `MSG_WIN` with winner 0 and LP-depletion reason 1. The field query confirmed seat 1 at 0 LP. |
| Defensive decoding | Parsed 53 records across 21 distinct message IDs. Decoder tests passed for multi-record batches, malformed ranges and seats, truncated records, and unsupported IDs. |
| Visibility | Both seats saw opening hand counts. Each saw its own hand identities and neither saw the other hand or either deck’s hidden identities. The same set slot exposed Sparks to seat 0 and only occupancy and position to seat 1. Both could observe the face-up equipped monster. |
| Determinism | Separate recording and replay processes used the same binary, catalog, scripts, ordered deck contents, rule, seeds and response sequence. Trace, responses and compatibility listing matched byte for byte with `cmp`. |
| Negative replay and data cases | The harness rejected tampered integer and byte histories, histories with missing or trailing decisions, and a missing mandatory script. |

Recorded SHA-256 values:

| Output | SHA-256 |
| --- | --- |
| Private trace | `7562eebd364c46015a56e51904a4cd4ef0ce37a1f63fb655b30277f076e8e38b` |
| Response history | `8ebc2bd09bed1c12eafc8b43aa786404fda5cebbea52d65de14e652c4c053a5c` |
| Compatibility listing | `1727116d40f2fc887c6c0d08900a4b0e0c44875c04954bf2cc937d3a91f9276e` |

### Failures and limits

- The first fresh GCC image could not start because the Docker VFS exhausted disk space. A Debian slim attempt could not provision compiler packages through the environment proxy. The Alpine build succeeded using the configured proxy CA.
- The first live spell-set prompt used a placement count of zero, which this ABI permits for cancelable positioning. Inspection of the pinned response validator showed that one legal placement is accepted. The fixture now chooses that placement and the duel passes.
- The first full Alpine test setup ran Git configuration inside a mounted linked worktree whose common Git directory was outside the container. The retry configured Git from `/tmp` and ran Make from the project directory.
- The native host implements one scripted policy for a small, custom non-tournament fixture, one active duel per process, and the fixture’s protocol subset. It fails closed on unknown engine messages. Its private trace includes all raw events and both seat projections and must not be shared as a seat observation.
- Windows and macOS, broad card coverage, large queries, and advanced deck legality are outside the evidence. No Python integration or statistical analysis was added. Linux GitHub Actions is defined in [native.yml](../.github/workflows/native.yml).

## Phase 1.1 independent qualification

The independent audit reproduced the merged fixture and exercised repeated replay, randomized opening orders, lifecycle stress, sanitizer instrumentation and protocol conformance. Its release decision and qualifications apply to the proposed external interface. [Qualification report and traceability matrix](phase_1_qualification.md)

## Phase 1.2 external worker

The corrective branch built against the existing upstream lock in a fresh checkout on Linux x86-64 with Debian GCC 14.2. The release verification commands were:

```bash
make inputs
make -j2 check
bash qualification/run.sh
bash qualification/sanitize.sh
```

The historical suite reproduced trace SHA-256 `7562eebd364c46015a56e51904a4cd4ef0ce37a1f63fb655b30277f076e8e38b`. The external-worker tests exercised three successful histories, three deterministic replays, a one-response prefix fork, private archive replay, a rejected engine response, malformed responses and a real card-confirmation effect. During development the first reveal experiment failed with PROTOCOL: the pinned engine schedules a separate wait after confirmation. The corrected loop tracks confirmation through that wait without requesting a strategic decision. A compilation error during this correction was fixed before rerunning the tests.

The Phase 1.1 harness completed 100 historical replay pairs, 1,000 seeded wins, 10,000 create/destroy cycles and 100,000 generated valid decoder batches. The original historical measurements are preserved alongside the new results. [Corrective report](phase_1_corrective_actions.md)

The final instrumented build ran the original protocol and fixture regressions and the external-controller suite with AddressSanitizer, UndefinedBehaviorSanitizer and leak detection enabled. All exited successfully. The three seat transcript digests matched their release counterparts. No sanitizer diagnostic was observed in the captured output or legacy negative-case logs. This run covered the exercised profiles on Linux x86-64, not every engine path. [Instrumented worker result](../qualification/results-1.2/sanitized-worker.json)

## Package 1.3A — Foundational Mechanics

Authorization covers A only. Work began from main `5cd6f27d144342c1b5c008a283977a4b291ac54d` in the new `phase-1.3a/foundational-mechanics` worktree. `make inputs` fetched new pinned inputs there. Core/scripts remained clean and `upstream.lock` is unchanged. Linux x86-64, glibc 2.41, Debian GCC 14.2.0 and Python 3.12.14 (test orchestration only) are recorded in the [environment manifest](../qualification/results-1.3a/environment.json), together with dependency, executable and source-file hashes.

Executed from the repository root:

```sh
make inputs
make -j2 check
make -j2 BUILD=build/clean INPUTS=build/inputs check
bash qualification/sanitize.sh
python3 qualification/foundational/evidence.py
```

`build/clean` and `build/sanitize` did not exist before their first builds. Both rebuilt core, Lua, SQLite and host. Subsequent final checks reran after the last native/test changes; logs distinguish initial compilation from final execution. The sanitizer script sets `ASAN_OPTIONS=detect_leaks=1` and `UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1`, instruments native dependencies and host, and now includes A through `make check`. No ASan, UBSan or leak diagnostic was observed in these completed checks.

The historical stress runner was also executed without changing its source or retaining writes over historical evidence:

```sh
cp -a qualification/results build/prior-results
bash qualification/run.sh
cp -a qualification/results qualification/results-1.3a/legacy
cp -a build/prior-results/. qualification/results/
```

Only newly generated historical rerun files were retained in the new evidence folder; copied older regression/sanitizer logs were removed from that copy to prevent misattribution. The original `qualification/results` files remain unchanged.

| Executed check | Actual result |
| --- | --- |
| Historical Phase 1 regression | PASS; original trace `7562eebd364c46015a56e51904a4cd4ef0ce37a1f63fb655b30277f076e8e38b`, response and compatibility digests unchanged |
| Phase 1.2 external workers | PASS; three history/replay digests unchanged, prefix branch, private target/reveal, invalid frames, retry, unsupported real effect and concurrent workers retained |
| A positive/negative corpus | PASS; 25 histories, each with a separate-process replay (50 workers per suite), all with terminal winner 0/reason 1 plus mechanic-specific checkpoints |
| A interface and decoder | `native-worker/1.1`; 15 bounded layout tests, 122 truncated prefixes, invalid flags/seats and concatenation checks pass; 37 raw IDs observed in real A fixtures |
| Fresh-output and sanitizer equivalence | Entire 25-case normalized results equal release output, SHA-256 `da45d155043e6e724db2d4b074f8f0f3b4cb79d3af8ab05b16c722cce52f0d32` |
| Catalog/scripts | 22 exact catalog IDs, including four generated tokens; 13 required card scripts and three helper hashes recorded; nine normal/token exemptions |
| Historical Phase 1.1 rerun | 100 replay pairs; 1,000 seeded historical wins; 10,000 in-process lifecycle cycles; 100,000 generated valid decoder inputs. Original workload scope preserved. |

[Release log](../qualification/results-1.3a/release-check.log) · [Clean build](../qualification/results-1.3a/clean-build.log) · [Final clean checks](../qualification/results-1.3a/clean-final-check.log) · [Instrumented build](../qualification/results-1.3a/sanitizer-build.log) · [Final sanitizer checks](../qualification/results-1.3a/sanitizer-final-check.log) · [Machine-readable results](../qualification/results-1.3a/release.json) · [Historical rerun](../qualification/results-1.3a/legacy/summary.json)

### Observed development failures and corrections

The first battle failed closed because card-selection cancellation value 2 was not recognized. The initial token assertion incorrectly expected aliases to collapse. A blanket privacy assertion incorrectly prohibited the choosing seat from seeing a valid Foolish Burial Deck candidate. The first target-disappearance controller fired its trap too early; its timing is now selected using its own public field view. The initial revival movement oracle expected EFFECT rather than the pinned core's SPSUMMON reason. Each failure was investigated, corrected in project-owned code/tests and followed by the full passing corpus. [Failure register](../qualification/results-1.3a/development-failures.json)

Pot of Greed with only one card remaining was observed to be unavailable for activation. This corrects the proposed matrix near-miss oracle and is not a deck-out claim. Tests use custom small decks and zero turn draws, not tournament legality. Historical stress numbers do not qualify randomized A gameplay, external-worker lifecycle stress or the future H system gate. Hosted CI is tracked on the dedicated pull request; local evidence does not substitute for an observed hosted run.

See the [A qualification report](phase_1_3a_qualification.md), [interface extension](native_interface_v1_1.md), [traceability matrix](phase_1_3_traceability_matrix.md) and [status register](phase_1_3_status.md). Independent review and separate authorization are required before merge and progression respectively.

## Phase 1.3A final corrective verification

Reviewed native and test source at `57263b5f7ae24bb76621d64ae3a647749d9e7788` on the corrective branch. The independent report records the original NO-GO for PR #6, the exact build and regression commands, a same-runtime positive control for the original 128-byte leak, and the candidate-specific recommendation. The phase status and FND-12/FND-14 rows now refer to that revision. [Final verification and commands](phase_1_3a_functional_requalification.md#final-corrective-action-verification) · [Hashes and run inventory](../qualification/results-1.3a-final/verification.json) · [PR #7](https://github.com/MLMR01/ygopro-analytics/pull/7)
