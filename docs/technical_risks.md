# Technical risks and open questions

| Status | Risk | Planned response |
| --- | --- | --- |
| Source-verified | Global callbacks, duel registry, and script buffer have shared mutable state. | Start with one active duel per worker process. Audit core concurrency before sharing an instance across threads. |
| Source-verified | Legacy ABI uses native integer widths, caller-owned buffers without query capacity arguments, and fixed 512-byte binary responses. | Centralize bounds and protocol checks in the native host. Exercise large query results and reject unsupported messages. |
| Source-verified | Host shuffle and engine RNG are separate in the reference application. | Record ordered decks, seed words, rules and response history. Verify replay equivalence on every supported platform. |
| Source-verified | The API exposes private zones and has no clone/restore operation. | Separate seat-visible observations from omniscient traces. Measure deterministic prefix replay before setting combo search budgets. |
| Runtime evidence, limited scope | MyCard candidate passed schema checks, but static matching found 978 script-eligible rows without corresponding files at the pinned script revision. | Reconcile the catalog, or constrain early fixtures to a verified subset and validate generated cards. |
| Source-verified | Rule 5 is Master Rule 2020. Deck validity depends on host-side format and card-pool policy. | Pin region, date, banlist and errata. Report each experiment under its explicit profile. |
| Proposed | Lua scripts and native faults can stall or invalidate a worker. | Pin script inputs, capture faults and diagnostics, and enforce worker time and memory limits. |
| Open | The fixture verifies terminal handling and byte responses for its own protocol subset. Other effects and prompts, general deck support, and Windows/macOS ABI remain unverified. | Expand protocol and platform coverage as later host requirements warrant. |
| Open | Platform packaging must account for GPL scripts and card data rights. | Resolve distribution model and asset provenance before releasing an engine/data bundle. |

[Engine API](engine_api.md) · [Evidence and limits](build_log.md) · [Licensing](licensing.md)

## Decisions still needed

- Which dated OCG or TCG format and which card subset should define the first real-card fixture?
- Which database snapshot or release can be validated and redistributed, if bundling is planned?
- Which platforms will be supported after Linux x86-64, and what replay equivalence is required?
- What replay cost and policy visibility constraints should govern combo search and deck inference?

## Corrective worker scope

The v1 worker replaces the variable-length field query with fixed scalar queries and isolates decision transport by seat. The legacy fixture remains a privileged regression program. Supervisor deployment, additional protocol semantics, durable error/version compatibility and reveal tracking outside the tested effects are open. [Corrective action register](phase_1_corrective_actions.md)

## Package 1.3A risk update

| ID / severity | Evidence and disposition | Remaining boundary / closure owner |
| --- | --- | --- |
| A-01 / medium | Battle cancellation value 2 was rejected by the earlier decoder. Corrected against pinned `processor.cpp` and tested with real attack-target selection, invalid selection, retry and replay. | Other prompt families remain fail-closed; each future authorized package owns its additions. |
| A-02 / medium | Sheep Tokens require four catalog records, including three aliases. Explicit generated dependencies and narrowly allowed aliases now pass real generation. | No generic alias, generated-card or Link support claim; future package owner must provide its own compatibility evidence. |
| A-03 / medium | Searching needs authorized Deck candidate identities. ROTA/Foolish Burial seat-scoped projection, opponent concealment and explicit ROTA confirmation are tested. | Arbitrary effects, face-down banishment, public-hand effects and prior-knowledge tracking remain unqualified; future visibility review required. |
| A-04 / medium | Newly recognized movement/battle/hint frames are bounded but mostly remain private. Semantic checks are fixture-level diagnostic assertions. | No complete player-facing event feed or text descriptions; Phase 2 must consume the documented supported contract rather than invent fields. |
| A-05 / medium | Custom small decks, 8000/800 LP and zero turn draws isolate foundational mechanics. Setup is played legally through real prompts. | These are not tournament-legal decks or comprehensive rule certification. Broader seeded A–G qualification belongs to separately authorized H. |
| A-06 / medium | Fixed 20-byte scalar queries, process-global callbacks and trusted supervisor boundary are unchanged. | No universal ABI capacity guarantee, hostile-local-user sandbox, cross-platform determinism or crash-recovery guarantee. Existing Q3/Q4 limitations persist. |

Independent review must validate the package's oracle choices, evidence, versioning and visibility scope before merge. Passing A does not authorize B or Phase 2. [Package report](phase_1_3a_qualification.md)

### Final corrective candidate, 57263b5

| Finding | Verified disposition | Remaining boundary |
| --- | --- | --- |
| IR-A01, High — indistinguishable targets | Closed on profile 1.2 for the qualified public monster slots. Selecting by position produced the expected destroyed instance and 400 or zero battle damage across reordered candidates. | Legacy 1.1 controllers need to opt in. Other prompt families, overlays and new mechanics require separate qualification. |
| IR-A04, Medium — suspended opening-draw allocation | Closed for the original Sheep Token setup path. The malformed entry is rejected during profile parsing. The matching instrumented PR #6 control demonstrates sensitivity to the reported 128 bytes. | Early validation removes this route into the suspended OCGCore processor. Arbitrary in-engine interruptions and unrelated generated cards remain unqualified. |
| IR-A02, Medium — stale merge and review record | The register distinguishes PR #6's merge, its independent NO-GO and the candidate's final result. | The project owner retains acceptance and package authorization. |
| IR-A03, Medium — card-specific visibility | The tested battle projections and both-seat concealment checks passed. | Each future card pool needs visibility checks for its own private selections and legal disclosures. |

[Fresh test results and residual limitations](phase_1_3a_functional_requalification.md#final-corrective-action-verification)
