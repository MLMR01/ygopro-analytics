# Phase 1.3A — Foundational Mechanics qualification

**Recommendation: GO for the bounded Package 1.3A corpus, subject to independent review before merge.** This is an implementation/test-author recommendation, not an independent sign-off or authorization for Package B or Phase 2. All claims below concern the listed cards, custom initial conditions, fixed pins and Linux environment. The final Phase 1.3H system gate remains NOT AUTHORIZED.

The independent review of merged PR #6 subsequently issued NO-GO. The [final corrective review](phase_1_3a_functional_requalification.md#final-corrective-action-verification) records the disposition on the later candidate.

## Baseline and scope

The branch starts at main `5cd6f27d144342c1b5c008a283977a4b291ac54d`. Reviewed inputs were AGENTS.md, the master plan and common standard, Phase 1 build evidence, the Phase 1.1 report, Phase 1.2 corrective report/contract/evidence, native sources, tests and CI. Historical Q1/Q2 corrections remain intact: the worker never calls the fixture policy, raw frames stay diagnostic, and each seat has separate pipes. Q3/Q4 fixed-ABI and supervisor limitations remain explicit.

Only A is authorized. All fixture setup uses ordinary engine decisions from ordered decks: no debug Lua, synthetic card data, injected board/graveyard, patched upstream source, seed substitution or host-side rule implementation. Profiles use Master Rule 2020 (`327680`), seed words `1 2 3 4 5 6 7 8`, LP 8000/800 and zero automatic turn draws. Small non-tournament decks isolate the mechanic. After checkpoints, Ookazi supplies the common terminal seat-0 win, raw reason 1. This terminal convention does not replace the mechanic assertions.

## Oracles and compatibility

General Normal/Tribute/Flip Summoning, once-per-turn position changes, battle arithmetic, public knowledge and token rules were checked against Konami's [official rulebook](https://www.yugioh-card.com/en/downloads/rulebook/SD_RuleBook_EN_10.pdf), SHA-256 `82be14641b2b7940467034a5b14b0d4037835831866537738d34fd9df5a0f444`. Only foundational sections are used; this older book is not an oracle for later Extra Deck rules. Card-specific expected behavior was checked against each row's Chinese text in the pinned catalog, then compared with the pinned Lua implementation. Catalog text is an upstream data source, not independent certification of every contemporary ruling.

The [compatibility inventory](../qualification/results-1.3a/compatibility.json) records exact IDs, names, aliases, type/level/stats, card-text hashes, script hashes, helper hashes and fixture membership. Normal cards and normal tokens use the core's script exemption. Scapegoat creates IDs 73915052–73915055; three alias 73915052. All four are explicit loader dependencies and retain their distinct queried identities. General alias conversion remains unsupported. Blue-Eyes Shining Dragon is used solely as an ineligible revival target; Hardened Armed Dragon is normally summoned then Tributed for Blue-Eyes. Their other procedures are not qualified.

## Implementation

- Added bounded battle command and Tribute decision decoding, including direct-attack eligibility and per-candidate Tribute contribution. Actual engine responses remain authoritative.
- Accepted pinned attack-target cancellation marker 2, while retaining boolean checks for ordinary Tribute cancellation and validating candidate seats.
- Added only the notification layouts encountered by A: shuffle, position, Special/Flip Summon, attack, battle, damage-step boundaries and card hints. Unknown records still fail closed. Length recognition is distinguished from semantic coverage in the protocol inventory.
- Extended seat observations to the banished zone. Deck selection exposes only the engine-provided own-Deck candidates to the choosing seat. Opponent confirmation still comes from the actual Lua effect.
- Loaded Scapegoat's generated catalog dependencies without modifying upstream scripts or adding tokens to decks.
- Documented [native worker 1.1](native_interface_v1_1.md), including constraint records and explicit unsupported capabilities. Existing v1 profiles and regression transcripts remain compatible.

## Requirement results

All rows below are runtime PASS for the specified assertions, with independent review pending. `T-FND-xx` identifies the positive test; `-N` identifies a separate negative fixture and `-RETRY` a fresh run containing rejected responses. Near-miss availability checks also run inside positive fixtures. Every listed history is replayed in a separate worker and compared on responses, both seat transcripts and raw engine batches.

| Requirement/test | Positive checkpoint | Negative/near-miss evidence |
| --- | --- | --- |
| FND-01 | Gargoyle Normal Summoned in chosen slot | Second ordinary Normal Summon absent; `-BRANCH` replays first response, then chooses another legal placement and reproduces its distinct transcript |
| FND-02 | Summoned Skull on field; Gargoyle released to grave before summon | No Tribute Summon offered without eligible monster |
| FND-03 | Blue-Eyes on field; two distinct monsters released to grave | Insufficient Tributes absent; duplicate indices produce engine retry in `-RETRY` |
| FND-04 | Set Man-Eater Bug flips, triggers and destroys opposing Gargoyle | No same-turn Flip Summon offered; set identity hidden from opponent before flip |
| FND-05 | Monster Reborn revives released Gargoyle beside Summoned Skull | No initial target; `-N`: Foolish Burial sends Blue-Eyes Shining Dragon to grave, Reborn remains unavailable |
| FND-06 | Cyber Dragon Special Summoned from hand against opposing monster | No offer on empty opposing board; `-N`: own occupied field prevents offer |
| FND-07 | ROTA selects Celtic Guardian (91152256), adds it to hand and confirms to opponent | `-N`: no eligible Warrior means no activation; ineligible hidden cards stay concealed |
| FND-08 | Pot of Greed puts exactly the two ordered cards into own hand | `-N`: one remaining card prevents activation; no invented deck-out result |
| FND-09 | Raigeki destroys opposing Gargoyle with destroy/effect movement reasons | No initial target; `-N`: Blue-Eyes Tributed using Hardened Armed Dragon survives Raigeki |
| FND-10 | Soul Release moves destroyed Gargoyle from grave to face-up banishment | No initial grave target; `-RETRY`: out-of-range candidate rejected, legal replacement completes |
| FND-11 | Compulsory returns opposing Gargoyle to its owner's hand | `-N`: second Compulsory returns the target at chain link 2; first resolves without moving it twice |
| FND-12 | Gargoyle 1000/500 attacks Summoned Skull 2500/1200; Gargoyle destroyed, seat-0 LP 8000→6500 | `-RETRY`: invalid attack target rejected, then accepted target resolves correctly |
| FND-13 | Gargoyle changes from face-up attack to face-up defense | Another manual position change not offered that turn |
| FND-14 | Four distinct Sheep Tokens occupy four legal zones, face-up defense | Summon restrictions offered by engine checked; `-N`: two occupied zones leave insufficient space and Scapegoat is unavailable |

The Pot of Greed near-miss corrects the planning matrix's proposed “insufficient deck follows terminal semantics” assumption: the pinned script checks draw eligibility before activation. Deck-out qualification belongs to E and was not executed. The target-disappearance and protection fixtures use only the additional interactions required by A's negative oracles; they do not qualify Package C generally.

## Executed evidence

[Release artifacts](../qualification/results-1.3a/release.json) contain 25 record/replay pairs: 14 positives, seven separate negative fixtures, three engine-retry histories and one deterministic prefix/placement branch. Exact profiles, responses, per-seat outputs, raw batch hex, hashes, observed message counts and terminal results are included. These are **privileged qualification artifacts for controlled, non-tournament real-card scenarios**, not player-facing API payloads; production archives require supervisor-only access.

The independent test-only frame reader verifies movement reasons, release/banish/return transitions and raw battle arithmetic. It is not a game-rules implementation and cannot overrule OCGCore. The native decoder suite checks 15 layouts, 122 truncated prefixes, concatenated records and invalid seats/flags. Existing malformed-response and unsupported-real-effect tests are preserved.

The release and fully instrumented suites were run with ASan, UBSan and Linux leak detection. [Equality result](../qualification/results-1.3a/sanitized-equivalence.json) compares the entire release/instrumented foundational result, not just terminal winners. [Environment and hashes](../qualification/results-1.3a/environment.json) · [Build commands and failures](build_log.md#package-13a--foundational-mechanics)

Historical Phase 1 and 1.2 regressions preserve their original digests and outcomes. The unmodified Phase 1.1 harness reran 100 replay pairs, 1,000 seeded historical fixture wins, 10,000 in-process initialization/teardown cycles and 100,000 generated valid decoder inputs. [Raw historical rerun](../qualification/results-1.3a/legacy) retains the original narrow scope: these are not 10,000 external-worker cycles, broad malformed fuzzing or randomized foundational mechanics coverage. Timing measurements ran on a shared host during other builds and are not a performance gate.

## Information isolation

Executed checks cover both seat transcripts, unrevealed Deck identities, opponent drawn identities, set Man-Eater Bug, own-Deck candidates, ROTA disclosure timing, public face-up banishment and owner-only returned-hand snapshots. The Phase 1.2 tests additionally preserve private opponent-hand target selection and explicit Lua revelation. Test controllers choose from their own prompt stream; the trusted supervisor owns configuration, both transcripts and diagnostics. A source comparison or successful terminal result alone does not establish privacy.

Not tested: face-down banishment, public-hand effects, control changes, opponent-Deck selection, persistent knowledge tracking, indistinguishability/timing proofs, hostile local filesystem access and arbitrary scripted disclosures. Card-hint and raw battle records remain private rather than guessing projection semantics.

## Review gate and residual limitations

No new unresolved critical/high finding was observed in this corpus. The [risk register](technical_risks.md#package-13a-risk-update) retains medium limitations and inherited ABI/process risks. Other protocol families, advanced summons, direct-attack and defense-battle variants, complex effects, arbitrary token creation, weighted Tributes, Windows/macOS, tournament deck legality and full gameplay coverage remain unqualified. The main line is one fixed seed per foundational fixture; historical random seeds do not broaden that claim.

Independent review must reproduce the documented commands, inspect the card-text/oracle mapping, check the before/after hidden-state boundaries, validate raw reasons and battle arithmetic, and review generated aliases and interface 1.1 before merge. A mandatory regression/visibility/replay failure or unresolved critical/high issue changes the recommendation to NO-GO. A request for broader claims requires additional explicitly authorized qualification. No merge, subsequent package implementation or Python library is included.
