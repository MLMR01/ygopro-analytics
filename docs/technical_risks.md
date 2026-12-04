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
