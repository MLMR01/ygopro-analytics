# Phase 1.3A functional requalification

## Final corrective action verification

**GO recommendation for Phase 1.3B using corrective candidate `57263b5f7ae24bb76621d64ae3a647749d9e7788` as its accepted prerequisite.** All mandatory A regressions passed. Both corrective findings are closed within the tested operating envelope. The review branch carries the exact measured candidate and adds its contract, evidence and registers. PR approval, selection of the integration baseline and authorization to begin B remain with the project owner. The original NO-GO still describes the uncorrected merge `41f77ae4597881706338a506f10d8d18f04337c6`. [Corrective PR #7](https://github.com/MLMR01/ygopro-analytics/pull/7)

### Closure evidence

| Required verification | Result from this run | Disposition |
| --- | --- | --- |
| 25 original scenarios | 25/25 recorded and replayed in separate workers in release and instrumented builds. Both full result files matched the original release artifact byte for byte, including game events, both seat views and response histories. The separate checkpoint reader also verified all 14 positive end states. | PASS |
| Historical regressions | Phase 1's original trace and all three Phase 1.2 replay digests matched. The Phase 1.1 extended run completed 100 historical record/replay pairs, 1,000 seeded wins, 10,000 in-process duel create/destroy cycles and 100,000 generated valid decoder inputs. | PASS |
| FND-12 / IR-A01 | The separate observer repeated 100/100 complete battles (four position/layout combinations, 25 each). Selection used the acting seat's slot association. The chosen Gargoyle moved from that slot to the grave. Attacking attack position dealt 400 LP, attacking defense dealt zero. The release and instrumented corrective suites also passed retry, duplicate-code Tribute, legacy and both-seat privacy cases. | CLOSED for the tested choices |
| FND-14 functional | The separate observer rejected 32/32 profiles and then completed 32/32 valid Scapegoat duels. In each full suite the candidate passed 96 rejected-profile invocations and the four-token real-script record/replay. | CLOSED for initial Sheep Tokens and their aliases |
| FND-14 / IR-A04 cleanup | In three same-runtime control launches the old worker exited 1. Each reported 48 bytes for a set and 80 bytes for two nodes in the opening draw. In three corrected launches the exact same profile exited 2 with only `worker-error CONFIG generated token in initial deck`. Both seat outputs were empty in all six runs. ASan/LSan and UBSan emitted no diagnostic on the corrected runs. | Original 128-byte leak reproducible on the control and absent on the candidate |
| Interface and registers | Compared the documented kind-15 example byte for byte with three consecutive addressed-seat lines and checked both response frames, opponent stream, concealed target, kind-20 mapping, retry and legacy evidence. Executed both version discovery commands. Updated FND-12/14 traceability, the A/B status distinction and IR-A01–04 dispositions. | PASS |

The original host treated a generated alias as an ordinary deck card. On the reported opening draw, a missing-card callback diagnostic stopped execution while the pinned core held a temporary `card_set` in the draw processor. Source inspection locates its allocation and assignment to `ptr1` in step 0 and its deletion in step 1. The old control's allocation stacks and repeated LSan totals corroborate this ownership. The correction rejects IDs 73915052–73915055 during profile parsing for both players and both initial zones, before creating a duel. The tested error path therefore has no draw allocation to release. Normal Lua generation still loads the four callback records. [Pinned draw implementation](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/operations.cpp#L384)

The resource comparison used the same freshly instrumented OCGCore/Lua shared library, SQLite object, inputs, sanitizer settings and captured malformed profile for both executables. Leak detection was enabled and UBSan halted on an error. The expected configuration exit code is 2. The old release worker's generic exit 2 alone could not establish the cleanup result. [Exact profile](../qualification/results-1.3a-final/original-token.v1) · [Per-run outcomes](../qualification/results-1.3a-final/profile-runs.json) · [Control allocation stack](../qualification/results-1.3a-final/control.stderr) · [Candidate stderr](../qualification/results-1.3a-final/candidate.stderr)

### Commands and provenance

A new worktree used candidate tree `243b0c7153c71e0412c479422c69f5085e3b1dc0` plus the earlier report. Before execution the candidate and the worktree had identical native sources, Makefile, lockfile, tests, qualification programs and tools. The corrective PR makes the candidate SHA addressable. The build fetched pristine pinned inputs and compiled the shared core, Lua, SQLite and both native executables. The pin and environment table in IQ applies to these runs. Full commands emitted by Make, the suite outputs, input hashes and result hashes accompany this report. [Verification manifest](../qualification/results-1.3a-final/verification.json) · [Release log](../qualification/results-1.3a-final/release-check.log) · [Instrumented log](../qualification/results-1.3a-final/instrumented-check.log) · [Historical summary](../qualification/results-1.3a-final/historical.json)

```bash
make inputs
make -j2 check
bash qualification/sanitize.sh
# Extended historical driver writes to qualification/results. Preserve the previous evidence.
cp -a qualification/results build/pre-historical
bash qualification/run.sh
cp -a qualification/results build/current-historical
cp -a build/pre-historical/. qualification/results/
cmp build/foundational.json qualification/results-1.3a/release.json
cmp build/sanitize/foundational.json build/foundational.json
cmp build/sanitize/corrective.json build/corrective.json
python3 ../independent_checkpoints.py
python3 ../functional_measure.py
build/duel-worker --interface-version
build/duel-worker --interface-versions
```

The earlier functional study's observer is reproduced in the appendix. To rerun it, keep the PR #6 control worker at the documented sibling path and copy the checked-in original-token.v1 to the observer's token.v1 input path. The checkpoint reader used for the independent positive-state assertions is included in the [evidence directory](../qualification/results-1.3a-final/checkpoints.py). The direct original-profile comparison can be repeated from this PR checkout as follows. The control sources are extracted into the build directory. Both executables use the candidate's freshly instrumented shared dependencies.

```bash
mkdir -p build/old-native/obj
git archive 41f77ae4597881706338a506f10d8d18f04337c6 native | tar -x -C build/old-native
flags=(-std=c++17 -O2 -fsanitize=address,undefined -fno-omit-frame-pointer
       -Wall -Wextra -Werror -Ibuild/old-native/native -isystem build/inputs/core
       -isystem build/inputs/sqlite)
g++ "${flags[@]}" -c build/old-native/native/worker/main.cpp -o build/old-native/obj/main.o
g++ "${flags[@]}" -c build/old-native/native/protocol.cpp -o build/old-native/obj/protocol.o
g++ -fsanitize=address,undefined build/old-native/obj/{main,protocol}.o build/sanitize/sqlite.o \
    -Lbuild/sanitize -locgcore -Wl,-rpath,'$ORIGIN/../sanitize' -pthread -lm -o build/old-native/duel-worker
export ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1
for worker in build/old-native/duel-worker build/sanitize/duel-worker; do
  for i in 1 2 3; do
    "$worker" build/inputs/cards.cdb build/inputs/scripts \
      qualification/results-1.3a-final/original-token.v1 /dev/null "build/token-seat1-$i" < /dev/null
    echo "exit $?"
  done
done
```

**Remaining limits.** The recommendation covers the named Linux pins, local worker-per-duel model, tested battle projections and initial Sheep Token rejection. Other generated families, arbitrary mid-processor exceptions, cross-platform determinism, hostile deployment, broader hidden-information policies and advanced summons remain outside this verification. No required verification was blocked. This technical recommendation records observed behavior and does not substitute for a maintainer's PR approval. [1.2 contract](native_interface_v1_2.md) · [Traceability](phase_1_3_traceability_matrix.md) · [Status](phase_1_3_status.md) · [Risk register](technical_risks.md)

## Earlier functional-only decision

**NO-GO for published main. CONDITIONAL GO for the local corrective candidate within the tested Phase 1.3A envelope.** Both builds reproduced the 25 historical record/replay scenarios exactly. Only the candidate met the two additional mandatory requirements. Its controller deliberately selected either same-code defender by public position, and its worker rejected every tested initial Sheep Token entry before emitting game data. Each rejection was followed by a successful Scapegoat duel in a fresh process.

The functional score is **14/14 for the candidate** and **12/14 fully satisfied on main** when the corrective criteria are included. Battle arithmetic and valid token generation passed on both. The remaining conditions are to identify a shared corrective revision containing the measured source, publish its interface contract, and obtain separate technical sign-off. **Phase 1.3B has no accepted repository baseline for execution.** A functional recommendation for this local candidate supplies evidence toward that gate.

## Evaluation identity and independence

| Evaluated item | Revision and evidence |
| --- | --- |
| Published implementation | PR #6 head `83c9ee1484f91d86efe5104cd6d6c4d0362970e3`, merged into main as `41f77ae4597881706338a506f10d8d18f04337c6`. Both PR checks showed SUCCESS. A fresh checkout of the merge was built and exercised here. |
| Corrective candidate | The working branch `phase-1.3a/correct-battle-token` held local changes. A separate validation clone froze the five build, source and test changes over the published merge in local commit `57263b5f7ae24bb76621d64ae3a647749d9e7788`, Git tree `243b0c7153c71e0412c479422c69f5085e3b1dc0`. No corrective PR or remote corrective branch was present at inspection. The snapshot excludes prior output and review drafts. |
| Reference basis | AGENTS.md, the Phase 1.3 master plan, common standard, status register and matrix, Phase 1 build records, Phase 1.1 and 1.2 reports, worker v1/v1.1 specifications, Phase 1.3A report, PRs #3–6, and the local independent NO-GO and corrective evidence. The earlier NO-GO identified IR-A01 (High) and IR-A04 (Medium), alongside the approval-record and visibility limitations. |
| Independent measurements | Fresh native builds, new process launches and separate assertions over freshly read seats, journals and engine movements. Historical expectations were compared after execution. The validation session has access to the corrective implementation and uses some existing test decoders. It provides independent runs and an additional observer. Personnel-independent approval remains open. |

The five candidate file fingerprints below let a reviewer match the tested inputs to a future corrective head. Upstream pins and fixture decks come from the identified base.

| File | SHA-256 |
| --- | --- |
| Makefile | `e1d901852733c4a2347b6aecfac3610a598b4ddda72e8ce839e645518afb1bc8` |
| native/host.h | `d9728cc633d693e1f399ce5da6a685130a1ed498457beb25fcec33d08fd33209` |
| native/worker/main.cpp | `bf8ffb56d05da087815ead995971522a6947a00eeb881fbbe865e1c8e20954f9` |
| qualification/foundational/battle-targets.json | `6c233b2246c7e13aea9959ba564dfc250c3f9400aef27a07bc340fddba8a2a90` |
| qualification/foundational/corrective.py | `cdedc770411cbb43616a1f410f7a85ed1aa09e1e4f43149601dd4469c03e36c0` |

[PR #6](https://github.com/MLMR01/ygopro-analytics/pull/6) · [Master plan](phase_1_3_master_plan.md) · [Qualification standard](qualification_standard.md) · [Original Phase 1.3A report](phase_1_3a_qualification.md) · [Historical matrix](phase_1_3_traceability_matrix.md) · [Published interface](native_interface_v1_1.md)

## IQ — installation and startup

**PASS on both revisions.** Each started with an empty build/input directory. The documented fetch verified Git revisions and archive checksums. Each checkout compiled OCGCore with Lua, SQLite, the fixture executable, the worker and the protocol tests. The resulting core binaries had the same SHA-256. The release workers ran real duels and exited 0. Re-running input verification on the candidate succeeded and its core/script Git trees were clean.

| Input or output | Verified identity |
| --- | --- |
| OCGCore / scripts | `e5ce3178a7d78d3d31de0ef40993cb83b34772ce` / `cfbb14cdbf7b2095db543f2620eb2e88b0fb9220` |
| Lua 5.4.8 / SQLite amalgamation 3500400 | Archive SHA-256 `4f18ddae154e793e46eeab727c59ef1c0c0c2b744e7b94219710d76f530629ae` / `1d3049dd0f830a025a53105fc79fd2ab9431aea99e137809d064d8ee8356b032` |
| Chinese card catalog | Commit `91d921597cbef26a8acccc6e07921989b3829b6d`, file SHA-256 `549e2ba224b0e30cb177181d1f4da9aa84c874d21096352402a1e84d2ffdce19` |
| Input manifest | upstream.lock SHA-256 `3f89118a3f7b47b8f099cab8c9a1fd6f8adafb68a6da755996647f4d5cf403b1` |
| Native binaries | libocgcore.so `1e8bc4273f08acfc83aa935a1fe67ea7c074eb18ba7ebe808df976f49c461254`. Main worker `be4a2008f916f044db997853eca47af263c12498fb8bcdf0e4f4cd01048be839`. Candidate worker `439d1d0fa06bc6d58545bfe2f9a57e50f3d72782c58c71f1dc68f9164357f2fd`. |
| Environment | Debian 13, Linux 6.18.64 x86_64, GCC/G++ 14.2.0, Python 3.12.14 test supervisor. CPU quota equivalent to 2 cores, cgroup memory maximum 8 GiB. |

The independent checkpoint reader opened each database read-only, passed SQLite quick_check, matched names, text digests, alias/type/level/ATK/DEF for all 22 catalog rows, and verified 13 card scripts and three helper hashes. Actual search, destruction and token generation exercised Lua effects. Normal-monster and token records use the qualified normal-card script exemption. [Pinned manifest](../upstream.lock) · [Card/script inventory](../qualification/results-1.3a/compatibility.json)

## OQ — requirement, rule oracle and actual result

The common gameplay profiles use MR2020 (327680), ordered decks, zero normal draws, 8000/800 initial LP and eight seed words. The historical fixtures use 1 through 8 and the additional battle fixtures use 9 through 2. An Ookazi finish supplies a consistent terminal marker after the mechanic checkpoint. Assertions use movement, field or hand state, legal offers and LP before or independently of that finish. The official rulebook provides the underlying summon, battle and token rules. Pinned card text and fixture-specific effects supply the additional conditions. [Rulebook](https://www.yugioh-card.com/en/downloads/rulebook/SD_RuleBook_EN_10.pdf) · [Rules and card-text provenance](phase_1_3a_qualification.md#oracles-and-compatibility)

Each row ran its `T-FND-xx` case and fresh-worker replay on both builds. The separate checkpoint reader also checked each positive result against both seats. The last column gives the **full** functional disposition in the order main / candidate.

| ID | Expected gameplay | Observed evidence, including negative or alternate checks | Result |
| --- | --- | --- | --- |
| FND-01 | One ordinary Normal Summon per turn, with a legal placement | Gargoyle occupied the chosen slot. A second ordinary summon was absent. A shared prefix led to another placement and replayed. | PASS / PASS |
| FND-02 | A Level 6 Summoned Skull needs one Tribute | Gargoyle moved from monster zone to grave with the release reason. Skull occupied the field. No early offer without a Tribute. | PASS / PASS |
| FND-03 | Level 8 Blue-Eyes requires two ordinary Tributes | Gargoyle and Celtic Guardian reached the grave, Blue-Eyes entered the field, and duplicate indices caused a retry. | PASS / PASS |
| FND-04 | A previously set Man-Eater Bug may flip and resolve its destruction effect | The set identity was concealed from the opponent. The later flip left Bug face-up and the opposing Gargoyle in the grave. Same-turn flip was unavailable. | PASS / PASS |
| FND-05 | Monster Reborn may revive the eligible released monster | Gargoyle returned from grave beside Skull. The alternative Shining Dragon graveyard setup lacked a legal Reborn activation. | PASS / PASS |
| FND-06 | Cyber Dragon may Special Summon itself when only its opponent controls a monster | Cyber Dragon entered from hand facing Gargoyle. An occupied own field prevented the offer. | PASS / PASS |
| FND-07 | Reinforcement of the Army adds an eligible Warrior and confirms the selection | Celtic Guardian entered the searcher's hand and was revealed to the opponent. The no-eligible-Warrior fixture lacked activation. | PASS / PASS |
| FND-08 | Pot of Greed draws two eligible cards | Both ordered cards appeared in the owner's hand. With one card left the activation was unavailable. | PASS / PASS |
| FND-09 | Raigeki destroys eligible enemy monsters | Opposing Gargoyle moved to grave with destruction/effect reasons. Blue-Eyes summoned with Hardened Armed Dragon's protection survived. | PASS / PASS |
| FND-10 | Soul Release banishes its selected graveyard card | Gargoyle moved from grave to face-up banishment. An invalid index was retried and a legal choice resolved. | PASS / PASS |
| FND-11 | Compulsory Evacuation Device returns the target to its owner's hand | Gargoyle entered its owner's hand. The two-link counterexample produced one return when the original target had already left. | PASS / PASS |
| FND-12 | Resolve battle arithmetic and let the player identify the intended legal defender | Original battle destroyed the attacking Gargoyle and reduced seat 0 from 8000 to 6500 LP. In the two-defender case both builds calculated the correct outcomes. Main omitted index-to-slot association. The candidate passed all four position/placement alternatives below. | FAIL / PASS |
| FND-13 | A legal manual battle-position change uses that monster's turn allowance | Gargoyle changed from face-up attack to face-up defense. A further manual change that turn was unavailable. | PASS / PASS |
| FND-14 | Scapegoat creates four tokens on the field. Generated-only tokens cannot start in a deck | Both builds generated four distinct Sheep Tokens. Main returned an engine error on the independently reported alias profile. The candidate rejected all tested initial entries with the configuration error and ran valid sessions afterward. | FAIL / PASS |

## Corrective verification

### FND-12 — resolution at the controller boundary

Seat 0 controlled Celtic Guardian (1400 ATK). Seat 1 controlled two Gargoyles (1000 ATK, 500 DEF), one in each face-up battle position. Under the ordinary battle rules, attacking the attack-position monster deals 400 LP to its controller. Attacking the defense-position monster with this non-piercing attacker deals zero. Both defenders should be destroyed when chosen. An independent observer first replayed the common prefix to the target prompt, selected by the position visible to seat 0, then replayed that prefix and the selected response in new workers. The observer consulted privileged movement records only after the choice.

| Candidate layout | Intended defender | Public slot | Opaque index returned | Actual battle LP damage to seat 1 | Verified movement |
| --- | --- | ---: | ---: | ---: | --- |
| Reviewer's slots | Attack | 1 | 0 | 400 | Slot 1 to grave |
| Reviewer's slots | Defense | 3 | 1 | 0 | Slot 3 to grave |
| Additional placement | Attack | 4 | 1 | 400 | Slot 4 to grave |
| Additional placement | Defense | 0 | 0 | 0 | Slot 0 to grave |

Both branches of each layout shared the first 32 responses. At token 33 the observer joined `target TOKEN INDEX CONTROLLER ZONE SLOT` to the responding seat's preceding view. It returned binary count 1 plus the engine index. The opponent received no target association for that prompt. All 100 completed runs had the expected target, source slot, grave destination and battle/destruction reason bits. The recorded 800 damage from Ookazi was checked separately. The same two original-layout histories on main produced identical raw battle trace hashes to the candidate. Main's duplicate candidate entries gave no public mapping. Guessing the index could reproduce a result but could not specify which public defender to attack.

The candidate's existing corrective suite also passed an out-of-range index/retry, duplicate-code Tribute regression, legacy transcripts, and paired concealed-identity substitutions for **both** seats. The new field mapping requires `host-v1.2`. The published `host-v1` contract retains its old output. Controller resolution is established for the exercised monster-zone choices. Hidden Deck positions, arbitrary effects and all other candidate families have no general resolution claim.

### FND-14 — real generation, rejected setup and recovery

In the valid fixture both seats saw IDs 73915052–73915055, four distinct legal main monster slots, face-up defense, 0 ATK and seat 0 control. The historical negative case confirmed insufficient space prevented activation. The canonical Sheep Token and all three aliases remained valid generated dependencies.

The independent observer submitted **32 malformed profiles**: four IDs × Main/Extra × seat 0/1 × two profile versions. Every child exited 2 with exactly `worker-error CONFIG generated token in initial deck`, empty seat streams and no raw trace. Immediately after each rejection, another worker used the same version to run a valid Scapegoat duel. **32/32** reached the terminal marker and reproduced the historical raw engine hash and four-token board. The candidate's own suite additionally ran 96 rejection processes across these entry points. Separately, an unsupported rule word (12345) under each profile header returned exit 2 and `worker-error CONFIG` with empty seat output. These are controlled error exits. A new child handles each subsequent duel.

On main the exact earlier malformed profile (seat 0 opens alias 73915053 beside Ookazi) returned exit 2 and `worker-error ENGINE`. The candidate returned the token-specific configuration error recorded above. The earlier independent review additionally found a 128-byte allocation remaining on this path under LSan. This assignment reproduced the **functional** difference in release builds. Fresh full-worker sanitizer sign-off and arbitrary internal failure-path cleanup are **NOT EVALUATED** here.

## PQ — repeated sessions, latency and memory

The separate observer launched **170 native processes** across the two revisions. The ledger comprised two candidate prefix checkpoints terminated by input EOF, 100 complete candidate battles, two complete main battles, 32 invalid candidate setups followed by 32 valid candidate token duels, and one identical malformed-profile control per revision. Two additional unsupported-rule probes were run separately. The expected EOF status was 2 with `INPUT`. Each valid completion exited 0. All 100 candidate battles agreed within their group on both seat transcripts, both recorded response journals and the raw engine batches. Each group had 25 fresh process launches with identical inputs. The four distinct raw hashes below reflect the two target choices in each of two placements.

| Completed battle group | SHA-256 of raw engine batches |
| --- | --- |
| Original, attack | `4e486bd6a3b9d66feacd03eda64a947a0061282603550605158eca0d742c8cd4` |
| Original, defense | `ef48a2fe944491c8bc6510490a6ef0d6071a32e2abaf6b9454c4c0bd173a5d40` |
| New slots, attack | `83a971d3db84a0fa41ec6d76555fdb079056194c36e815f9552eabb5c6f6a23e` |
| New slots, defense | `40d0854a1305a92d9d369f5961e90f53baeba91a9af7ce7902041eac6ae19332` |

| Candidate metric, 100 serial battle launches | Minimum | Median | p95 | Maximum |
| --- | ---: | ---: | ---: | ---: |
| Launch through exit, ms | 7.53 | 11.19 | 24.49 | 95.38 |
| Child user + system CPU, ms | 7.38 | 10.64 | 20.64 | 73.13 |
| Child peak RSS, KiB | 13,952 | 14,048 | 14,048 | 14,048 |

Effective rate was **72.4 completed workers per second** using the sum of timed intervals. Wall time used a monotonic clock around process creation and reap, with native configuration, database/script loading, journaling, duel execution and teardown inside the interval. Supervisor input preparation and verification happened outside it. Linux `wait4` supplied child CPU and lifetime peak RSS, which includes process startup. The 95th sorted sample supplies p95. These are observations on a shared, warm-cache host during other qualification work. A service-level threshold, hardware-to-hardware variance and in-process retained heap were **NOT EVALUATED**.

### Historical regressions and deviations

- **25/25 record/replay pairs on each revision** (50 real worker executions per revision). Fourteen positives, seven stand-alone negatives, three retry histories and one placement branch passed. Each fresh `build/foundational.json` matched the repository baseline byte for byte, SHA-256 `da45d155043e6e724db2d4b074f8f0f3b4cb79d3af8ab05b16c722cce52f0d32`. The candidate's corrective result also matched the implementation-authored result, SHA-256 `721d4e83d50af16641d7fd0cce1cbc3b218d9a310076bec4b8c938b973952551`.
- **Phase 1 and 1.2** passed `make check` on each build. The original duel recorded the same trace, SHA-256 `7562eebd364c46015a56e51904a4cd4ef0ce37a1f63fb655b30277f076e8e38b`. Three externally controlled histories reproduced, including the prefix alternative, retry, four invalid frames and seat-specific private target/reveal checks.
- **Historical extended suite** exited 0 on the candidate. It recorded 100 replay pairs, 1,000 seeded historical wins across 24 opening orders, 10,000 in-process duel creation/destruction cycles and 100,000 generated valid decoder inputs. Historical median record/replay times were 8.70/9.22 ms. Its historical fixture and driver differ from the 100 battle worker launches above.
- **Expected functional changes** were new opt-in target associations and earlier malformed-profile rejection. The same valid response histories on the original battle board reproduced the old engine trace. The legacy profile retained its original transcript for all 25 scenarios. The two additional mandatory deviations on main remain reproducible even with green historical tests. [Historical raw baseline](../qualification/results-1.3a/release.json)

## Measurement system analysis

| Property | Measurement and interpretation |
| --- | --- |
| Accuracy | Rule-derived expectations were checked against displayed state, raw movements/reason bits, position, LP and rejected offers. Both card instances could lead to the same terminal winner while producing distinct battle damage and grave movements. The terminal marker alone would miss a wrong target. |
| Repeatability | With the seed, ordered decks and response frames fixed, all 25 repetitions in each of four groups gave identical five-part digests. Timing varied despite exact game-state agreement. |
| Reproducibility | Clean builds reproduced committed historical observations. Replay in distinct worker processes agreed within each history. The original two battle branches also matched across builds at the engine trace level. Cross-OS, cross-compiler and unpinned-input agreement are **NOT EVALUATED**. |
| Resolution | Candidate seat 0 could distinguish instances at slots 1/3 and 4/0. The same attack-position intention required opposite response indices after the placement changed. Main's interface lost that distinction. |
| Completeness | The addressed seat had sufficient information for the tested choice and both seats agreed on public battle outcomes. Private substitutions, authorized reveals and legacy redaction passed their fixture assertions. There is no complete contract for arbitrary mechanics, hidden zones, accumulated player knowledge or every prompt. Public release documentation currently ends at v1.1. |
| Traceability | Ordered profiles and seed words identify the setup. Prompt token, seat, kind and payload identify the decision. Separate journals, seat outputs and privileged batch hashes identify its consequences. The binary and input hashes above delimit where the observed repeatability applies. |

## Disposition at the earlier functional-only review

1. **Published main — NO-GO.** IR-A01 still prevents a deliberate same-code battle choice through the supported interface. IR-A04 still surfaces this invalid deck as an engine failure. Correctly calculated battle and generated-token outcomes on valid profiles are retained.
2. **Local corrective candidate — CONDITIONAL GO for bounded functional readiness.** All mandatory functional checks passed in this environment. No further functional blocker was observed on the measured candidate. Its 1.2 field association and token-specific error still need to be documented and attached to an independently reviewed, shared revision before Phase 1.3B can use it as a prerequisite. Any subsequent source change needs equivalence evidence or a rerun.
3. **Outstanding technical qualification.** Full-worker ASan/UBSan/LSan on the eventual corrective head, abnormal termination outside the tested paths, broader information isolation, ABI capacity and approval-process closure remain separate technical work. Earlier implementation-authored sanitizer success is background evidence. This functional study grants neither technical sign-off nor authorization for Phase 1.3B. Advanced summoning, additional cards and production-scale operation are **NOT EVALUATED**.

## Execution record

Commands below use the local validation layout. `functional-base` contains the published revision and `functional-iq` the frozen candidate. Each started with its own downloaded inputs. The observer in the appendix used the historical malformed token profile reproduced immediately below. Independent checkpoint checks read newly produced outputs and compared them with predetermined state expectations and catalog values.

```sh
# In each checkout
make inputs
make -j2 check
python3 ../independent_checkpoints.py
cmp build/foundational.json qualification/results-1.3a/release.json

# In the corrective validation checkout
cmp build/corrective.json ../fnd-corrective/qualification/results-1.3a-corrective/results.json
make inputs
git -C build/inputs/core status --porcelain
git -C build/inputs/scripts status --porcelain
cp -a qualification/results build/original-qualification-results
bash qualification/run.sh
cp -a qualification/results build/qualification-results
cp -a build/original-qualification-results/. qualification/results/
python3 ../functional_measure.py
```

The exact malformed-profile control at `../fnd-corrective/qualification/results-1.3a-corrective/before/token.v1` was:

```text
host-v1
327680
9 8 7 6 5 4 3 2
8000 2 0
3 73915053 19523799 75953262
0
800 0 0
1 75953262
0
```

The original measurement output (including timing) had SHA-256 `856d229cb35e823b77c2bce9fe6fc340cb2222d0c825fe5ddfaeee9ad96893e6`. A new timing run will produce different output bytes. The four game-trace digests above are the stable comparisons.

<details>
<summary>Standalone measurement supervisor used for the 170-process experiment</summary>

Save the following as `../functional_measure.py` alongside the two validation checkouts. It imports the test-only raw frame reader after locating the checkout. The seat decision uses only the addressed seat's output. The SHAs for the observer and prior compatibility inventory are `b6a6916b744bffbb4f33d0dcce73e72cac1cd7e35bcf83637d58aae06a816470` and `e9617ffd058507aca394e35c3f8ca7336ccdcda4dcf6f93430d0fe4443bb99d3`.

```python
"""Offline qualification observer. Launch one native process per measurement."""
import hashlib
import json
import os
from pathlib import Path
import re
import statistics
import subprocess
import sys
import tempfile
import time

root = Path.cwd()
sys.path.insert(0, str(root/'qualification/foundational'))
from wire import inspect
inputs = root/'build/inputs'
exe = root/'build/duel-worker'
main = root.parent/'functional-base/build/duel-worker'
battle = json.loads((root/'qualification/foundational/battle-targets.json').read_text())['battle']
archive = json.loads((root/'build/foundational.json').read_text())
goat = next(row['record'] for row in archive['results'] if row['test']=='T-FND-14')
raw_results = []
sha = lambda data: hashlib.sha256(data).hexdigest()

def invoke(executable, profile, frames, label):
    with tempfile.TemporaryDirectory() as tmp:
        p=Path(tmp)
        (p/'profile').write_text(profile)
        for seat in (0,1):
            (p/f'i{seat}').write_text(''.join(f+'\n' for f in frames if f.split()[1]==str(seat)))
        cmd = [executable,inputs/'cards.cdb',inputs/'scripts',p/'profile',p/'i1',p/'v1',p/'d']
        with (p/'i0').open('rb') as cin, (p/'v0').open('wb') as cout, (p/'err').open('wb') as cerr:
            start=time.monotonic_ns()
            proc=subprocess.Popen(cmd,stdin=cin,stdout=cout,stderr=cerr)
            _,status,usage=os.wait4(proc.pid,0)
            elapsed=(time.monotonic_ns()-start)/1e6
            proc.returncode=os.waitstatus_to_exitcode(status)
        views=[(p/f'v{s}').read_bytes() for s in (0,1)]
        diag=p/'d'
        raw=(diag/'raw.hex').read_bytes() if (diag/'raw.hex').exists() else b''
        journal=[(diag/f'seat{s}.responses').read_bytes() for s in (0,1)] if raw else []
        run=dict(label=label, exit=proc.returncode, err=(p/'err').read_text().strip(),
                 sha=[sha(x) for x in [*views,raw,*journal]], ms=elapsed,rss_kib=usage.ru_maxrss,
                 cpu_ms=1000*(usage.ru_utime+usage.ru_stime))
        raw_results.append(run)
        return [v.decode().splitlines() for v in views],raw,run

def rows(line):
    return [list(map(int,x.split(','))) for x in re.findall(r'\[([^]]+)\]',line)]

def pick(stream, desired):
    prompt=stream[-1].split()
    assert prompt[:8]==['prompt','33','0','15','1','1','1','0']
    assert rows(stream[-1])==[[0,0,15303296,0],[0,1,15303296,0]]
    view=rows(next(x for x in reversed(stream) if x.startswith('view ')))
    pairs={}
    for line in stream:
        if line.startswith('target 33 '):
            _,_,i,seat,zone,slot=line.split()
            card,=[c for c in view if c[:3]==list(map(int,(seat,zone,slot)))]
            assert card[4]==15303296
            pairs[card[3]]=(int(i),card[2])
    assert set(pairs)=={1,4}
    return pairs[desired]

choices={}
profile=battle['profile'].replace('host-v1\n','host-v1.2\n')
for order in ('original','new-slots'):
    frames=battle['history'].copy()
    if order=='new-slots':
        frames[9]='10 1 18 bytes 010400'
        frames[22]='23 1 18 bytes 010404'
    views,_,partial=invoke(exe,profile,frames[:32],'candidate/prefix')
    assert partial['exit']==2 and partial['err']=='worker-error INPUT'
    assert not any(x.startswith('target ') for x in views[1])
    for position in (1,4):
        idx,slot=pick(views[0],position)
        frames[32]=f'33 0 15 bytes 01{idx:02x}'
        label=f'candidate/battle/{order}/{position}'
        expected=None
        for n in range(25):
            v,raw,res=invoke(exe,profile,frames,label)
            assert res['exit']==0 and res['err']==''
            for seat in v:
                assert seat[-1]=='win 0 1'
                assert [x for x in seat if x.startswith('event 91 ')]==(['event 91 1 400'] if position==1 else [])+['event 91 1 800']
                assert len([c for c in rows(seat[-2]) if c[:2]==[1,16] and c[4]==15303296])==1
            events=inspect(raw)
            combat,=[e for e in events if e['kind']==111]
            assert combat['defender']==[1,4,slot,position] and combat['attacker_atk']==1400
            assert (combat['defender_atk'],combat['defender_def'],combat['defender_destroyed'])==(1000,500,1)
            move,=[e for e in events if e['kind']==50 and e['source'][:3]==[1,4,slot] and e['destination'][1]==16]
            assert move['code']==15303296 and move['reason']&0x21==0x21
            if expected is None: expected=res['sha']
            assert res['sha']==expected
        choices[label]=dict(idx=idx,slot=slot,damage=400 if position==1 else 0,raw=expected[2])

for index in (0,1):
    frames=battle['history'].copy()
    frames[32]=f'33 0 15 bytes 01{index:02x}'
    v,raw,r=invoke(main,battle['profile'],frames,'main/battle')
    assert r['exit']==0 and not any(x.startswith('target ') for x in v[0])
    assert [x for x in v[0] if x.startswith('event 91 ')]==(['event 91 1 400'] if index==0 else [])+['event 91 1 800']
    assert 'prompt 33 0 15 1 1 1 0 [0,0,15303296,0] [0,1,15303296,0]' in v[0]
    assert r['sha'][2]==choices['candidate/battle/original/'+('1' if index==0 else '4')]['raw']

for version in ('host-v1','host-v1.2'):
    for code in range(73915052,73915056):
        for seat in (0,1):
            for zone in (0,1):
                lines=battle['profile'].splitlines()
                lines[0]=version
                row=4+3*seat+zone
                lines[row] = (lines[row].split()[0]+' '+str(code)+' '+' '.join(lines[row].split()[2:])) if not zone else '1 '+str(code)
                invalid='\n'.join(lines)+'\n'
                v,raw,r=invoke(exe,invalid,[],f'candidate/reject/{version}/{seat}/{zone}/{code}')
                assert r['exit']==2 and r['err']=='worker-error CONFIG generated token in initial deck'
                assert v==[[],[]] and not raw
                valid=goat['profile'].replace('host-v1\n',version+'\n')
                v,raw,valid_result=invoke(exe,valid,goat['history'],'candidate/valid-after-reject')
                assert valid_result['exit']==0 and valid_result['err']=='' and sha(raw)==goat['raw_sha256']
                for stream in v:
                    assert stream[-1]=='win 0 1'
                    tokens=[c for c in rows(stream[-2]) if c[4] in range(73915052,73915056)]
                    assert sorted(c[4] for c in tokens)==list(range(73915052,73915056))
                    assert len({c[2] for c in tokens})==4 and all(c[:2]==[0,4] and c[2]<5 and c[3]==4 and c[5]==0 for c in tokens)

bad=(root.parent/'fnd-corrective/qualification/results-1.3a-corrective/before/token.v1').read_text()
for image in (main,exe):
    _,_,res=invoke(image,bad,[],'identical-invalid-profile/'+image.parent.parent.parent.name)
    assert res['exit']==2 and res['err']==('worker-error ENGINE' if image==main else 'worker-error CONFIG generated token in initial deck')
samples=[r for r in raw_results if r['label'].startswith('candidate/battle/')]
def describe(k):
    v=sorted(r[k] for r in samples)
    return dict(min=v[0],median=statistics.median(v),p95=v[94],max=v[-1])
summary=dict(executions=len(raw_results),timed=len(samples),wall_ms=describe('ms'),cpu_ms=describe('cpu_ms'),
             rss_kib=describe('rss_kib'),worker_launches_per_second=1000/statistics.mean(r['ms'] for r in samples), choices=choices)
Path('build/measurement.json').write_text(json.dumps(dict(summary=summary,samples=raw_results),indent=2)+'\n')
print(json.dumps(summary,indent=2))
```

</details>
