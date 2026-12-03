# Development roadmap

| Phase | Scope | Acceptance criteria |
| --- | --- | --- |
| 0 · Source assessment and initialization | Upstream pins, architecture, API, dependencies, build evidence, risks and licensing | Documentation records exact pins, verified evidence and its limits, and a clear native validation gate. |
| 1 · Native headless duel | Project-owned build, card/script callbacks, binary protocol and fixture host | Pinned Linux build completes a real-card duel with a decoded outcome. It exercises integer and byte responses, checks a state query, and reproduces a trace from ordered deck inputs and responses. |
| 2 · Python integration | Stable host boundary and trace ingestion | Python drives the native fixture and receives versioned events, results and structured errors. Fixture coverage verifies lifecycle ownership and seat visibility. |
| 3 · Statistical analysis | Reproducible batch experiments and metrics | Fixed inputs reproduce estimates within documented statistical tolerances. Outputs identify sample counts, uncertainty, rules and data versions. |
| 4 · Combo discovery | Search over legal action sequences using reproducible branching | Search returns replayable legal lines for labeled scenarios. Record compute budgets, path costs and depth limits. |
| 5 · Deck-list inference | Infer unknown opponent deck compositions from partial, seat-visible observations | Evaluate candidate lists and uncertainty against held-out known decks and a stated baseline. |
| 5 · Target-board planning | Work backward from a specified end board to candidate prerequisites and action sequences | Validate candidate sequences by replaying them forward from explicit starting resources. Report unmatched targets and search limits. |
| 6 · Deck optimization | Search under card pool, banlist and deck construction constraints | Validate all returned lists against the profile and compare results with baselines on held-out seeds and matchups. |

Phase 1 covers the native fixture and its verification. Phases 2 onward remain future work. The [technical risks](technical_risks.md) identify decisions that can affect later acceptance gates.
