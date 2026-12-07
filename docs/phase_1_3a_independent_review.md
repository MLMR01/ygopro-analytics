# Phase 1.3A independent technical qualification review

**Final disposition for the corrective candidate.** GO recommendation for Phase 1.3B once candidate `57263b5f7ae24bb76621d64ae3a647749d9e7788` is accepted. Fresh release and instrumented runs reproduced all 25 original scenarios. The original profile reproduced the 128-byte allocation in 3/3 control runs and 0/3 candidate runs. IR-A01 and IR-A04 are closed for the tested candidate. The final report records the commands, results, scope and remaining authorization gate. [Final corrective action verification](phase_1_3a_functional_requalification.md#final-corrective-action-verification)

**Original disposition on PR #6 — NO-GO for Phase 1.3B.** The reviewed build reproduces the committed foundational fixtures. A separate controller showed that the public interface cannot tell it which field slot a battle target index selects when two offered targets share a card code. The two legal choices have different consequences. This leaves the player-facing portion of FND-12 partially qualified and affects the selector that later work would depend on for material selection. An additional invalid-profile probe showed a repeatable opening-draw leak on the new token-alias input path. The reproducible mechanics results remain valid for the cases listed below.

## Review identity and basis

| Item | Verified value |
| --- | --- |
| Review date | 2026-12-06 |
| Pull request | [MLMR01/ygopro-analytics #6](https://github.com/MLMR01/ygopro-analytics/pull/6) |
| PR head tested | `83c9ee1484f91d86efe5104cd6d6c4d0362970e3` |
| PR base | `5cd6f27d144342c1b5c008a283977a4b291ac54d` |
| Merge already present on GitHub | `41f77ae4597881706338a506f10d8d18f04337c6` |
| Code tested versus merged code | `git diff --exit-code HEAD 41f77ae4597881706338a506f10d8d18f04337c6` returned 0. Both trees are `c434c609aaf50b8c0d525345085f1bbea7c50c98`. |
| Hosted check | [Run 47367601532](https://github.com/MLMR01/ygopro-analytics/actions/runs/47367601532) succeeded on the final PR head. The pinned input verification and build/validation steps passed on Ubuntu 24.04. The workflow runs `make inputs` and `make -j2 check`. |

GitHub recorded the merge on December 4, 2026 at 15:44:48 UTC, before this review. The checked-in status still records independent review as pending and disposition as unmerged. This is a qualification process finding, separate from the gameplay evidence. [Status register](phase_1_3_status.md) · [Common standard](qualification_standard.md#evidence-and-review)

The review read AGENTS.md, the master plan, common qualification standard, traceability matrix and status register. It compared the A report and submitted artifacts with the Phase 1 build and compatibility records, Phase 1.1 findings Q1–Q7, Phase 1.2 corrective evidence, native v1 and 1.1 contracts, and the exact PR diff across its 40 changed files. Production changes cover the worker, decoder, token input loader and build integration. The lock, fetch/session tools, historical test sources and CI definition are identical to the PR base. The scope check found no Phase 1.3B implementation. [Engineering instructions](../AGENTS.md) · [Master plan](phase_1_3_master_plan.md) · [Traceability](phase_1_3_traceability_matrix.md) · [A report](phase_1_3a_qualification.md) · [Build log](build_log.md) · [Phase 1 card compatibility](card_script_compatibility.md) · [Phase 1.1](phase_1_qualification.md) · [Phase 1.2](phase_1_corrective_actions.md) · [Native v1](native_interface_v1.md) · [Native 1.1](native_interface_v1_1.md)

## Method, commands and observed results

I built a fresh detached checkout with freshly fetched locked inputs, ran the existing qualification and historical checks, and compared the regenerated artifacts against the committed artifacts. I then used a separate Python subprocess controller that imports neither the project's controller nor its decoder. It reads each seat's own projected stream through separate pipes and chooses live actions. Its supervisor captures both streams and the privileged trace hash for comparison. An additional review script checked final zones, positions, identities and LP directly from the regenerated seat views and independently checked the catalog against the committed compatibility inventory.

The local environment was Debian 13, Linux 6.18.64 x86-64, GCC 14.2.0, glibc 2.41 and Python 3.12.14. The lock specifies core `e5ce3178a7d78d3d31de0ef40993cb83b34772ce`, scripts `cfbb14cdbf7b2095db543f2620eb2e88b0fb9220`, catalog commit `91d921597cbef26a8acccc6e07921989b3829b6d`, Lua 5.4.8 and SQLite amalgamation 3500400. `make inputs` checked all three archive/catalog digests and both repository pins. I checked the core and script worktrees for modifications and rechecked pins after execution. The compiled build links the real core and loads the pinned Lua scripts and database. The review verified all 22 fixture catalog rows and text hashes, 13 required card-script hashes and three helper hashes by opening the SQLite file read-only and hashing the actual inputs. [Input lock](../upstream.lock) · [Inventory checked](../qualification/results-1.3a/compatibility.json)

Commands from the review checkout are shown below. The scripts in its parent directory are reviewer test tools. The same directory retains the reviewer logs, sanitizer standard error and probe JSON. Replays use recorded response frames with the existing supervisor archive tool. The stress runner writes results to its usual tracked locations, so the review saved those files before the run and restored them afterward.

```sh
git clone --no-checkout https://github.com/MLMR01/ygopro-analytics.git foundational-independent
cd foundational-independent
git checkout --detach 83c9ee1484f91d86efe5104cd6d6c4d0362970e3
git diff --exit-code HEAD 41f77ae4597881706338a506f10d8d18f04337c6
make inputs
make -j3 check
cmp build/foundational.json qualification/results-1.3a/release.json
sha256sum build/libocgcore.so build/duel-worker build/foundational.json
python3 ../independent_checkpoints.py
python3 ../independent_probe.py
python3 ../independent_archive_replay.py
bash qualification/sanitize.sh
cmp build/foundational.json build/sanitize/foundational.json
REVIEW_VALIDATED_PATHS_ONLY=1 ASAN_OPTIONS=detect_leaks=1 \
  UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
  python3 ../independent_probe.py build/sanitize/duel-worker ../independent-probe-sanitized.json
mkdir -p build/review-original
cp -a qualification/results/. build/review-original/
bash qualification/run.sh
cp qualification/results/summary.json ../independent-stress-summary.json
cp -a build/review-original/. qualification/results/
make inputs
git -C build/inputs/core status --porcelain --untracked-files=all
git -C build/inputs/scripts status --porcelain --untracked-files=all
```

| Verification | Actual result |
| --- | --- |
| Release build and existing tests | Exit 0. All 14 positives, seven separate negative fixtures, three retry histories and the one legal placement branch reproduced with their fresh-worker replays. Both seat projections, responses and privileged batch traces together matched the committed JSON byte for byte. That file's SHA-256 is `da45d155043e6e724db2d4b074f8f0f3b4cb79d3af8ab05b16c722cce52f0d32`. The reviewer build's core and worker hashes were `1e8bc4273f08acfc83aa935a1fe67ea7c074eb18ba7ebe808df976f49c461254` and `be4a2008f916f044db997853eca47af263c12498fb8bcdf0e4f4cd01048be839`. |
| Decoder and frame handling | Existing suite passed with 15 foundational layouts, 122 truncated prefixes and malformed seat/flag cases. Live stale-token and malformed placement-length submissions returned exit 2 with `ASSOCIATION` and `SHAPE` respectively. The historical unsupported real effect still failed closed. |
| Phase 1 and 1.2 regressions | Exit 0. Phase 1 trace SHA-256 `7562eebd364c46015a56e51904a4cd4ef0ce37a1f63fb655b30277f076e8e38b`. Phase 1.2 reproduced all three prior seat transcript digests, its prefix fork, engine retry, malformed/association checks, private target and reveal, and separate worker replay. |
| Independent live probes | 11 cases launched twice each with identical outcomes, per-seat outputs, responses and raw trace hashes within each pair. Feeding the recorded frames from five completed battle/search cases into fresh workers reproduced both seat outputs and privileged trace hashes. All five then passed archive replay. Both battle branches reached a win. The two face-down cases, EOF and malformed/stale input intentionally stopped with exit 2. A generated Sheep Token alias used as a deck entry was rejected with `ENGINE` before any seat output. |
| ASan, UBSan and leak checks | The committed sanitizer suite exited 0 with ASan, UBSan and leak detection enabled. Its full A result file matched the release file. The 10 other independent gameplay, visibility and input cases matched the release run under instrumentation. The token alias profile leaked 128 bytes in three allocations across two instrumented repetitions. LeakSanitizer changed the process status from the intended 2 to 1. See IR-A04 for the separate failed experiment. |
| Historical stress rerun | Exit 0. 100 historical replay pairs, 1,000 seeded historical wins, 10,000 in-process create/destroy cycles and 100,000 valid generated decoder inputs. These workloads exercise the historical baseline, with their original scope. |
| Upstream integrity | Pinned revisions and content checks succeeded. Both upstream repositories were clean before and after the run. |
| Hosted CI | Success for pinned Linux release checks. Sanitizer and stress evidence come from separate commands. |

The source audit compared the new layouts against pinned core `playerop.cpp` (battle, card selection, placement, position and Tribute), `operations.cpp` (summon and move), `processor.cpp` (battle) and `field.cpp` (shuffle). Tribute contribution comes from the fourth location byte and the attack-target cancellation marker has the additional value 2. The 512-byte response buffer is zero-filled before the ABI call. The worker's current scalar query writes a bounded 8-byte header plus three 4-byte fields into 20 bytes, as verified against pinned `ocgapi.cpp` and `card.cpp`. This fixed-size proof depends on the specific flags and ABI. Normal and C++ exception paths invoke duel teardown and end the callback storage lifetime. IR-A04 shows that this RAII alone does not free every allocation in a suspended engine processor. The active-input EOF check exited promptly with code 2. The review did not measure timeout, broken-output-pipe cleanup, arbitrary callback behavior or all future variable-length queries. [Decoder](../native/protocol.cpp) · [Worker](../native/worker/main.cpp) · [Host lifetime and response buffer](../native/host.h)

## Requirements coverage and game-rule oracles

General rules were checked against Konami's v10 rulebook, SHA-256 `82be14641b2b7940467034a5b14b0d4037835831866537738d34fd9df5a0f444`, especially printed pages 24–25 (summons), 36 (manual position change), 42–43 (battle), 46–47 (chain resolution), and 49–50 (tokens and public knowledge). The rulebook covers the foundational rules used here. The workers used the pinned Master Rule 2020 profile. For named effects I read each pinned catalog text and the Lua predicates and operations, using card text to establish the expected effect and core/script inspection to explain format-specific details such as movement flags, replay information, and the Pot of Greed activation check. These custom decks and LP settings isolate the effects and do not assert tournament legality. [Official rulebook](https://www.yugioh-card.com/en/downloads/rulebook/SD_RuleBook_EN_10.pdf) · [Pinned catalog](https://github.com/mycard/ygopro-database/blob/91d921597cbef26a8acccc6e07921989b3829b6d/locales/zh-CN/cards.cdb) · [Pinned Lua scripts](https://github.com/Fluorohydride/ygopro-scripts/tree/cfbb14cdbf7b2095db543f2620eb2e88b0fb9220)

**Evidence labels** used below distinguish an independent execution of the submitted tests `R`, a new reviewer-written runtime case `N`, and source/card-text inspection `S`. The implementation reported PASS for each row at `T-FND-nn` and the applicable `-N`, `-RETRY` and `-BRANCH` variants. Those reported results are the comparison baseline, while the review dispositions reflect the evidence and remaining gaps shown here. [Implementation results](../qualification/results-1.3a/release.json) · [Submitted assertions](../qualification/foundational/run.py) · [Submitted raw framing oracle](../qualification/foundational/wire.py)

| Requirement | Independently reproduced positive and negative evidence | Source/rule basis and remaining limits | Review disposition |
| --- | --- | --- | --- |
| FND-01 Normal Summon | **R** Face-up Gargoyle on the selected slot. Second ordinary Normal Summon absent. Both placement branches reproduced. **N** Normal Summons through independent pipe control at slots 3 and 1. | **S** One ordinary Normal Summon or Set per turn, lower-level monster needs no Tribute. Additional-summon effects untested. | PASS in tested scope |
| FND-02 One Tribute | **R** Summoned Skull (Level 6) follows one release to the graveyard. No initial offer when there is no Tribute. | **S** Level 5 or 6 requires one Tribute. Release is distinct from destruction. Multiple eligible and weighted Tribute choices remain outside this fixture. | PASS in tested scope |
| FND-03 Two Tributes | **R** Blue-Eyes (Level 8) follows two distinct releases. Prior one-monster board cannot offer the summon. Duplicate selection prompts engine retry, then a successful response. | **S** Level 7 or above normally requires two. Decoder retains each contribution. Insufficient count submission was not independently added to the duplicate/availability tests. | PASS for ordinary Tributes in tested scope |
| FND-04 Flip Summon | **R** Set bug is concealed from the other seat, unavailable for same-turn Flip Summon, then face-up in attack position and destroys the selected opposing monster. **N** Substituting a concealed card before a battle selection left the attacker transcript identical. | **S** Flip Summon changes face-down defense to face-up attack on a later permitted turn. Man-Eater Bug targets one monster on flip. The new concealed case stops before any battle flip. | PASS in tested scope |
| FND-05 Graveyard Special Summon | **R** Monster Reborn moves Gargoyle from grave to the field alongside Summoned Skull. No offer initially or with the prohibited Shining Dragon alone in grave. | **S** Monster Reborn targets one monster in either GY subject to Special Summon restrictions. Shining Dragon requires its specified summon procedure. The pinned raw move uses `REASON_SPSUMMON` (0x800). Separate owner/controller revival was not tested. | PASS in tested scope |
| FND-06 Hand Special Summon | **R** Cyber Dragon appears on the chooser's field after its own placement and position prompts. Absent with no opposing monster or with the chooser already controlling a monster. | **S** Its hand procedure requires only the opponent to control a monster. Flipped or alternative procedure variants were not required. | PASS in tested scope |
| FND-07 Deck search | **R** Selected Celtic Guardian moves deck to hand and is confirmed to the opponent. No eligible Warrior disables activation. **N** Two eligible Warriors offered, ineligible Monster omitted, reversed deck order yields identical candidate order, selecting each branch yields only that card's opponent confirmation. | **S** Reinforcement of the Army adds one Level 4 or lower Warrior. Lua makes recipient-specific confirmation and the core shuffles the remaining deck in exercised search. No deck-order claim for other selection scripts. | PASS in tested scope |
| FND-08 Draw | **R** Pot of Greed puts the two expected cards into the authorized hand, neither identity appears in the opponent's transcript, and one card remaining prevents activation. | **S** Card text says draw two and the script uses `IsPlayerCanDraw(tp,2)`. This is an activation near miss. Forced insufficient draws and deck-out remain untested here. | PASS in tested scope |
| FND-09 Destruction | **R** Raigeki destroys opposing Gargoyle with effect/destruction reason bits, while Blue-Eyes summoned by Tributing Hardened Armed Dragon survives the protected case. | **S** Raigeki affects opposing monsters without targeting. Hardened Armed Dragon protects the qualified Level 7+ Tribute Summon. Empty opposing field is the negative eligibility condition. Simultaneous protected/unprotected targets were not exercised. | PASS in tested scope |
| FND-10 Banishment | **R** Soul Release moves the selected GY monster to face-up banishment visible to both seats. No initial eligible card, and an out-of-range index produces engine retry before success. | **S** The effect targets one to five cards in the GYs. The case covers one face-up banished card. Multi-target and face-down variants remain outside the evidence. | PASS in tested scope |
| FND-11 Return to hand | **R** Compulsory returns the monster to its owner's hand. Opponent seat view omits that hand row. In the two-link case the second Trap removes the target first, so only one return occurs. | **S** Card text targets one monster and returns it to hand. Chains resolve last activated first. Prior knowledge after a public return and ownership under control changes were not evaluated. | PASS in tested scope |
| FND-12 Battle and damage | **R** 1000 vs 2500 in attack position destroys the attacker and lowers its controller's LP by 1500. Invalid target retried. **N** One of two same-code defenders is in defense. Separate legal branches deal 400 or zero battle damage and produce the correct game states. The target prompt lacks slot association in both. | **S** Attack-vs-attack uses the ATK difference. Attack-vs-defense uses DEF and deals no damage to the defending player without piercing. The raw record and the public field expose location to the worker, but the prompt omits that mapping. See IR-A01. | PARTIALLY QUALIFIED. Arithmetic and execution pass. Meaningful target selection fails. |
| FND-13 Position change | **R** Gargoyle goes from face-up attack to face-up defense and a second manual change is unavailable. **N** A legal change differentiated the two battle targets. | **S** A manual position change has a once-per-turn limit and timing restrictions. The tests do not cover effect-driven position changes. | PASS in tested scope |
| FND-14 Token generation | **R** Scapegoat generates all four distinct pinned token IDs, 0 ATK, four distinct legal Main Monster Zone slots and face-up defense in both views. Newly summoning a monster is unavailable after activation. Two occupied zones prevent activation. **N** A Sheep Token alias in the configured opening hand fails before any seat output and leaks in the instrumented build. | **S** Card text creates four 0/0 tokens in Defense Position and restricts other summons that turn. Three of the four callback rows alias the base Sheep Token. Later-turn Tribute attempts and other generated card families remain unqualified. See IR-A04. | PARTIALLY QUALIFIED. Generation passes. Invalid-profile cleanup fails. |

## Findings

Severity reflects the supported interface and the impact on progression. No critical finding was observed in the exercised scope.

| ID / severity | Affected requirements and evidence | Failure mode and downstream impact | Recommended corrective action | Blocks 1.3B |
| --- | --- | --- | --- | --- |
| IR-A01 / High | FND-12 directly, FND-02/03/10/11 by shared selection model. **N** The identical battle target prompt offered two Gargoyle codes. Choosing index 0 dealt 400 battle damage to seat 1. Choosing index 1 dealt none. **S** The decoder retains packed location, the view shows public slots and positions, and the prompt emits only group, index, code and forced flag. Tribute/battle constraints add no location. [Decoder](../native/protocol.cpp#L188) · [Prompt projection](../native/worker/main.cpp#L79) · [1.1 contract](native_interface_v1_1.md#additional-decisions-and-constraints) | A controller can submit accepted indexes but cannot map those indexes to the intended public instances using the contract. The submitted single-target scenarios avoid this ambiguity. Relying on undocumented core ordering would couple controllers to native internals. Future material choices can have different outcomes when instances with the same code have different state. | Define a versioned, seat-safe mapping from each selectable index to an authorized public slot or an instance reference. Redact location where it is private, especially Deck positions and hidden-hand targets. Retest both battle branches and duplicate-code Tribute candidates through the public contract. Retest concealed targets, ROTA revelation and historical response/replay compatibility. | **Yes** |
| IR-A02 / Medium | FND-01–14 and the common review gate. **S** GitHub records an already merged PR and the reviewed code is the merged tree. The submitted report and checked-in register record independent review pending. [PR #6](https://github.com/MLMR01/ygopro-analytics/pull/6) · [Status](phase_1_3_status.md) · [Common standard](qualification_standard.md#evidence-and-review) | The repository presents a PASS corpus and a stale pre-merge state. Main branch presence can be mistaken for independent acceptance, even though this review finds an unmet gate. | Record the actual merge and independent NO-GO, link this review, and make independent sign-off a recorded gate before further qualification merges. | **Yes, as a gate closeout**, alongside IR-A01 |
| IR-A03 / Medium | FND-04/05/07/08/10/11 and information isolation. **N** The paired set-card and reordered search cases passed. **S** The worker's generic own-Deck exception depends on the offered zone and answering seat. It does not encode effect-specific visibility. The exact supported version projects incoming confirmations and retains only minimal snapshots. [Deck projection](../native/worker/main.cpp#L99) · [Confirmation forwarding](../native/worker/main.cpp#L195) · [Contract limits](native_interface_v1_1.md#visibility-and-observation) | Verified privacy covers the chosen scripts and states. Expanding the card pool or treating an engine eligibility list as blanket disclosure permission can expose hidden knowledge when a later effect has different visibility rules. Prompt counts, token gaps and timing are also visible side channels. No unauthorized disclosure was observed in these tests. | Require an explicit visibility rule and paired hidden-state tests for each new selection type or effect with different semantics. Keep diagnostics under the supervisor and retain the successful ROTA/reorder case as a regression. | No separate blocker for the tested A corpus. New material types still need their own visibility checks. |
| IR-A04 / Medium | FND-14 and resource cleanup, with the opening-draw path involved (FND-08). **N** Alias 73915053 in an opening deck returns 2 with `ENGINE` under release and returns 1 under LeakSanitizer. Two instrumented repetitions each leaked 128 bytes in three allocations from `field::draw`. **S** Alias acceptance is shared between configured deck rows and generated callback rows. The worker checks its input/engine diagnostic immediately after `process`. The pinned draw processor allocates its set at step 0 and normally deletes it in step 1. [Loader](../native/host.h#L99) · [Worker diagnostic handling](../native/worker/main.cpp#L166) · [Pinned draw processor](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/operations.cpp#L337) | The change permits invalid setup to reach a suspended draw. OS reclaim at process exit bounds impact per attempt. Engine teardown leaves an allocation behind and the instrumented exit changes the structured failure status. | Reject token-only rows from configured Main and Extra decks before duel creation while retaining their availability for Scapegoat. Add the invalid profile to leak-detected regression coverage and inspect other controlled aborts that can interrupt queued processors. | **Yes**, close the reproducible failed cleanup case during A remediation. |
| IR-A05 / Low | FND-07/08/09/12/14 evidence specificity, all rows' results index. **S** Generic JSON fields point at checkpoint functions. The submitted controller's own token assertion counts four in-range records without asserting four different IDs/slots. The raw wire oracle and terminal review add distinct signals. **R** Review independently verified the four IDs/slots, ROTA's shuffle record and the exact Pot hand change. [Test assertions](../qualification/foundational/run.py#L140) · [Wire assertions](../qualification/foundational/wire.py#L47) · [Raw results](../qualification/results-1.3a/release.json) | A weaker assertion can pass despite a regression in a specific state or reason. The A report's Raigeki negative says “No initial target” even though it is a non-targeting effect. | Store exact per-case expected/actual checkpoints, assert slot/ID uniqueness and shuffle explicitly, and describe Raigeki's empty-opponent-field condition in terms of legality. | No |
| IR-A06 / Observation | FND-01–14 across ABI, cleanup and replay. **S** Fixed scalar queries, one process per duel and pinned scripts bound the reviewed interface. **R/N** Historical lifecycle and independent EOF cover different cleanup paths. [Phase 1.1 Q3–Q5](phase_1_qualification.md#defect-and-risk-register) · [Phase 1.2](phase_1_corrective_actions.md#findings-causes-and-residual-risk) | Normal exit and audited input-abort paths are covered. Cross-platform ABI, timeout/broken pipe behavior, large queries, crash recovery and resource ceilings remain open. | Retain the exact flags and one-duel process boundary. Reverify buffer bounds and process cleanup when new query types or deployment models are introduced. | No separate blocker for A's environment. |

## Independent reproduction details

The new profiles use rule 327680, seed words `9 8 7 6 5 4 3 2`, LP 8000/800, and zero automatic draws. The controller executes ordinary engine actions, passes optional chains and uses legal placements preferring slots 3, 1, 4, 0, 2. Cleanup cases terminate at the relevant prompt. Completed cases use Ookazi as the final checkpoint after the mechanic.

### Distinct legal battle targets

Seat 0 opens Celtic Guardian and Ookazi, with Dai Grepher remaining in Deck. Seat 1 opens two Gargoyles and has Dai Grepher remaining in Deck. Turn 1, seat 0 Normal Summons Celtic Guardian. Turn 2, seat 1 Normal Summons Gargoyle into slot 3. Seat 0 passes turn 3. Turn 4, seat 1 changes slot 3 to face-up defense and Normal Summons the other Gargoyle into slot 1. On turn 5, Celtic Guardian attacks. The two branches share the full response history through attack declaration. The reviewer deliberately tested both indices using the public response schema.

```text
view 0 lp=8000 deck=1 hand=1 lp=800 deck=1 hand=0 [0,2,0,10,19523799,0] [0,4,3,1,91152256,1400] [1,4,1,1,15303296,1000] [1,4,3,4,15303296,1000]
prompt 33 0 15 1 1 1 0 [0,0,15303296,0] [0,1,15303296,0]
```

| Response at token 33 | Observed and rule-based expected result |
| --- | --- |
| `33 0 15 bytes 0100` | Slot 1's attack-position monster is destroyed. Seat 1 takes 400 battle damage (1400 − 1000). Seat 1's LP becomes 400 before Ookazi. |
| `33 0 15 bytes 0101` | Slot 3's defense-position monster is destroyed (1400 ATK exceeds 500 DEF). Seat 1 stays at 800 LP before Ookazi. |

Each branch reproduced its own transcript and trace hash. The slot association in this result comes from comparing the state transition. At decision time the public prompt carries neither slot association nor a documented way to reconstruct it. The correct engine resolution and reproducibility do not resolve the contract gap.

### Visibility and input probes

| Probe | Reproduction and observed result |
| --- | --- |
| Concealed target pair | On turn 2, seat 1 sets either Gargoyle or Celtic Guardian in the same slot. Seat 0 declares an attack on turn 5. The seat 0 transcripts through target selection are exactly equal, including one `[0,0,0,0]` candidate. The private trace hashes differ. Closing seat 0 input at that prompt ends each run with exit 2, `INPUT`. This measures the hidden identity before resolution. |
| Search pair and legal alternative | Seat 0 opens ROTA and Ookazi. Remaining deck is Dai Grepher, Celtic Guardian, Gargoyle or the reverse. Activating ROTA consistently offers Celtic Guardian and Dai Grepher in the same order and omits Gargoyle. Independently selecting indices 0 and 1 reveals 91152256 and 75953262 respectively to seat 1. The searcher receives its own card through its hand view. The two unselected cards stay unrevealed to the opponent. |
| Active input EOF | Close the seat 0 input at the first idle prompt. Exit 2, `INPUT`. |
| Stale token | Normal Summon Gargoyle, then respond to placement using the preceding prompt token. Exit 2, `ASSOCIATION`. |
| Truncated placement | Normal Summon Gargoyle, then send a two-byte placement payload. Exit 2, `SHAPE`. |
| Invalid generated alias in deck | Use 73915053 in seat 0’s opening hand. Release exits 2 with `ENGINE`, no public records and an empty privileged trace. ASan/LSan exits 1 with the leak described below. |

### Invalid token profile and cleanup reproduction

Save this profile as `build/review-token.v1`.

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

Run the release and instrumented workers with no controller input. These commands isolate setup and cleanup from the review harness.

```sh
build/duel-worker build/inputs/cards.cdb build/inputs/scripts \
  build/review-token.v1 /dev/null build/review-release.seat1 < /dev/null
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
  build/sanitize/duel-worker build/inputs/cards.cdb build/inputs/scripts \
  build/review-token.v1 /dev/null build/review-sanitize.seat1 < /dev/null
```

The instrumented stderr contains `worker-error ENGINE`, then an 80-byte indirect leak in two tree nodes and a 48-byte indirect leak in one set allocated by `field::draw`. Both seat outputs are empty in the release control and both instrumented repetitions. The profile violates a fundamental token rule. A token is created on the field by a card effect and cannot begin in a Deck. The ordinary Scapegoat case still passes. The allocation stack and processor source are consistent with interruption after the allocation in draw step 0 and before normal step 1 cleanup.

The instrumented PR-base worker rejected the same profile earlier with exit 2 and `worker-error fixture expects original card codes`, with no sanitizer report. I built that control from the base archive using the same pinned instrumented runtime.

```sh
mkdir -p build/review-baseline
git archive 5cd6f27d144342c1b5c008a283977a4b291ac54d native | tar -xf - -C build/review-baseline
g++ -fsanitize=address,undefined -fno-omit-frame-pointer -std=c++17 -O2 \
  -Wall -Wextra -Werror -Ibuild/review-baseline/native \
  -isystem build/inputs/core -isystem build/inputs/sqlite \
  build/review-baseline/native/worker/main.cpp build/review-baseline/native/protocol.cpp \
  build/sanitize/sqlite.o -Lbuild/sanitize -locgcore -Wl,-rpath,'$ORIGIN/../sanitize' \
  -pthread -lm -o build/review-baseline/duel-worker
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
  build/review-baseline/duel-worker build/inputs/cards.cdb build/inputs/scripts \
  build/review-token.v1 /dev/null build/review-baseline.seat1 < /dev/null
```

## Disposition and closure

**NO-GO for progression to 1.3B.** Accept the passed rows as a bounded record of real engine behavior and keep the reproduced release tests as regressions. Keep FND-12 partially qualified until external controllers can associate each target candidate with its legally visible instance. Keep FND-14 partially qualified until the invalid profile is rejected with a clean instrumented exit. The package owner should submit that corrective change separately, with the two-index battle fixture, a duplicate-code Tribute regression and the rejected token profile. An independent reviewer should verify the projected association, redaction and deterministic replays, and record the final qualification disposition against the corrective head. The existing merge does not substitute for that review. [Master plan prerequisites](phase_1_3_master_plan.md#execution-and-approval) · [Qualification decision standard](qualification_standard.md#evidence-and-review)

This review stops at the recommendation. Future Extra Deck or material mechanics, unsupported messages, general tournament decks, a general privacy proof, and hostile local controller isolation remain outside its evidence.
