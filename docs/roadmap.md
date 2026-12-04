# Development roadmap

| Phase | Scope | Acceptance criteria |
| --- | --- | --- |
| 0 · Source assessment and initialization | Upstream pins, architecture, API, dependencies, build evidence, risks and licensing | Documentation records exact pins, verified evidence and its limits, and a clear native validation gate. |
| 1 · Native engine feasibility | Project-owned build, card/script callbacks, binary protocol and fixture host | Pinned Linux build completes a real-card duel with a decoded outcome. It exercises integer and byte responses, checks a state query, and reproduces a trace from ordered deck inputs and responses. |
| 1.1 · Independent engine qualification | Clean rebuild, stress and privacy/ABI audit | Publish executed evidence, findings and readiness decision. |
| 1.2 · Policy-independent native interface and corrective actions | External controllers, replay and seat projection | Reproduce distinct legal continuations and verify scoped visibility. |
| 1.3 · Expanded native mechanics qualification | Eight work packages and independent system gate | Accept integrated evidence before Phase 2A. [Master plan](phase_1_3_master_plan.md) |
| 2A · Python input/output contract definition | Specify versioned inputs, outputs, visibility and errors | Review representative examples against qualified native evidence. |
| 2B · Python library implementation | Implement the approved contract over the native worker | Reproduce outcomes and errors with clear lifecycle ownership. |
| 2C · Independent Python interface qualification | Verify conformance, interoperability, replay and isolation | Accept reproducible positive and negative evidence. |
| 3 · Statistical analysis and simulation experiments | Reproducible batch experiments and metrics | Fixed inputs reproduce estimates within documented statistical tolerances. Outputs identify sample counts, uncertainty, rules and data versions. |
| 4 · Forward combo discovery | Search over legal action sequences using reproducible branching | Search returns replayable legal lines for labeled scenarios. Record compute budgets, path costs and depth limits. |
| 5 · Reverse deck engineering | Infer unknown opponent deck compositions from partial, seat-visible observations | Evaluate candidate lists and uncertainty against held-out known decks and a stated baseline. |
| 5 · Target-board planning | Work backward from a specified end board to candidate prerequisites and action sequences | Validate candidate sequences by replaying them forward from explicit starting resources. Report unmatched targets and search limits. |
| 6 · Deck and policy optimization | Evaluate decks and policies under card pool, banlist and deck construction constraints | Validate all returned lists against the profile and compare results with baselines on held-out seeds and matchups. |
| 7 · OpenAI agent integration | Integrate agents against qualified analysis and control interfaces | Verify authorized, reproducible actions, visibility boundaries and failure handling. |

Phase 1.3A has been implemented and qualified for its bounded foundational corpus, with independent review and merge pending. The remainder of Phase 1.3 is proposed: Package B is the next package only after A review and separate explicit authorization. No later package has begun. Phase 2A follows independent acceptance of the integrated native gate and separate authorization. [Status register](phase_1_3_status.md) · [Technical risks](technical_risks.md)
