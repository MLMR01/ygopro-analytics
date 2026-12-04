# Phase 1.3 qualification master plan

Expand and independently qualify the native interface before Phase 2 defines the Python input/output contract and implements the library. This revision establishes requirements and planning gates. Package A has subsequently received explicit execution authorization; its [report](phase_1_3a_qualification.md) and [status](phase_1_3_status.md) record runtime results and pending independent review. All other packages still await explicit authorization. [Common standard](qualification_standard.md) · [Traceability matrix](phase_1_3_traceability_matrix.md) · [Status register](phase_1_3_status.md)

## Reviewed baseline

The review used main at `713ed5ee79716bd7f848086c64735c88f5755735`. The project pins Fluorohydride OCGCore and Lua scripts, MyCard’s zh-CN catalog, Lua 5.4.8 and SQLite 3.50.4. The broader catalog has a documented script-coverage gap. Every proposed fixture still needs a compatibility check, including generated cards and helper dependencies. [Engineering instructions](../AGENTS.md) · [README](../README.md) · [Dependency inventory](dependency_inventory.md) · [Pins](../upstream.lock)

| Baseline | Evidence and limits |
| --- | --- |
| Phase 1 native feasibility | Linux x86-64 real-card fixture under a custom Master Rule 2020 profile demonstrated Gargoyle’s Normal Summon, Axe of Despair’s selected target and ATK effect, Ookazi’s LP-depletion win, integer/binary input and deterministic fixture replay. [Compatibility](card_script_compatibility.md) · [Build log](build_log.md) |
| Phase 1.1 independent findings | Recorded 100 replay pairs, 1,000 narrow seeded fixture runs, 10,000 in-process lifecycle cycles, 100,000 valid decoder batches and sanitizer results. The audit found policy-coupled replay, private trace exposure risks and ABI bounds concerns. Its NO-GO concerned a stable Python-facing interface. [Audit](phase_1_qualification.md) |
| Phase 1.2 corrective scope | Conditional GO for review of the scoped Linux worker. Separate seat pipes, integer/binary input, retry and explicit failure, three deterministic histories including prefix continuation, private archive and a recipient-scoped Lua confirmation were demonstrated. The trusted supervisor controls pipes and artifacts. [Corrective report](phase_1_corrective_actions.md) · [Runtime results](../qualification/results-1.2) |
| Contract and CI | Worker v1 handles idle, card, chain and placement decisions in tested scenarios. Position selection has a schema and still needs end-to-end evidence. The worker projects limited LP, zones, damage, turn, phase and confirmation information. Ubuntu CI runs pinned setup and `make -j2 check` for decoder, historical fixture and external worker tests. Stress and sanitizer harnesses have separate commands. [Contract](native_interface_v1.md) · [CI workflow](../.github/workflows/native.yml) · [Tests](../tests) · [Qualification harness](../qualification) |

Priority risks are catalog/script mismatch, Link and alias conversion, fixed-width ABI assumptions, unknown prompt and event semantics, incomplete LP updates, hidden-state inference, host-level isolation and incomplete abnormal-exit qualification. General gameplay, arbitrary cards, tournament legality and non-Linux support remain outside the demonstrated baseline. Require fixture-level runtime evidence for each claim. [Architecture](architecture.md) · [Risk register](technical_risks.md)

## Execution and approval

Default order is **A → B → C → D → E → F → G → H**. Establish oracle and dependency inventories before fixture work. B and C can develop independently against an accepted A baseline if their shared decoder changes integrate and rerun together. D and E may independently prepare oracles once their specific B/C dependencies are understood. F.1–F.5 can run independently on reviewed mechanics and protocol revisions. F.6 integrates the relevant interruption and counter fixtures. G catalog research can run early when authorized. Gameplay signoffs follow their prerequisites, and H runs from the integrated package heads in a clean environment.

Every definition below incorporates the common standard’s evidence bundle, negative cases, replay and isolation rules, independent review and GO/CONDITIONAL GO/NO-GO gates. The matrix supplies unique requirement and test IDs, representative cards, expected positive and negative outcomes, and proposed native protocol dependencies per scenario. Fixture cards are candidates pending exact text, catalog, script and rules verification.

### 1.3A · Foundational mechanics

- **Objective and scope.** Establish ordinary card and zone transitions for FND-01–14. Use the matrix’s proposed Normal, Tribute, Flip, Special Summon, search, draw, removal, battle and token scenarios.
- **Prerequisites and dependencies.** Reviewed Phase 1.2 baseline, rules profile and catalog/script compatibility, including generated tokens. Expect battle and position prompts, movement reasons, placement, draw/search projection and bounded token identity queries.
- **Exclusions and residual risk.** Advanced summoning, general trigger ordering and tournament legality. Hidden search choice, combat step timing and generated-card catalog gaps can block individual claims.
- **Acceptance and review.** Each scenario’s legal and near-miss path yields the reviewed zones, stats, resources and eligibility. Replay all paths. Compare owner and opponent outputs through private selection, movement and position changes. Independent review samples movement reasons and battle arithmetic against the oracle.

### 1.3B · Advanced summoning mechanics

- **Objective and scope.** Qualify SUM-01–10 including Synchro, Xyz, Fusion, Link, Ritual, Pendulum, contact and alternative Xyz procedures, material branches and consecutive summons.
- **Prerequisites and dependencies.** A’s zone, summon, placement and battle support. Qualify Extra Deck initialization, catalog mapping for Link and Pendulum metadata, material constraints and overlays. Escalate any trigger-order dependency to C.
- **Exclusions and residual risk.** Generalized material solving or arbitrary Extra Deck strategies. Candidate encodings, consumption versus attachment, face-up Extra Deck and linked-zone restrictions can differ across procedures.
- **Acceptance and review.** Check legal and illegal material eligibility, consumption, zones, restrictions, placement and resulting triggers. Replay distinct legal material sets from a common prefix. Hide unauthorized Extra Deck information. Independent review checks that each claimed summon has a complete precondition and postcondition trace.

### 1.3C · Chain and effect resolution

- **Objective and scope.** Qualify CHN-01–17 including chain ordering, negation variants, targeting, activation costs, declarations, triggers and persistent effects.
- **Prerequisites and dependencies.** A’s state transitions and the B fixtures used for interactions with advanced summons. Expect chain link IDs, selection and declaration, effect timing, forced responses, reasoned movements, and LP changes beyond damage.
- **Exclusions and residual risk.** Exhaustive rulings or hidden trigger inference from raw offers. Similar-looking negation events or target loss can conceal distinct semantics.
- **Acceptance and review.** Distinguish costs paid at activation from operations at resolution, activation negation from effect negation, and both from summon negation. Replay alternate chains from one prefix. Confirm event timing and redact private costs or candidates until authorized. Independent review verifies exact links, order, costs and expiry.

### 1.3D · Egyptian Gods and exceptional mechanics

- **Objective and scope.** Qualify GOD-01–08 with Obelisk, Slifer and the three Ra forms separately and in combination. Cover three Tributes, restrictions, ATK/DEF, LP conversion, protection, immunity, opponent Tributes, ownership, control transfer, delayed effects and conditional revival.
- **Prerequisites and dependencies.** A’s Tributes and movements, B’s material/placement primitives where applicable, and C’s chain, timing and LP oracles.
- **Exclusions and residual risk.** Anime rules and alternate print effects outside the pinned profile. Cross-controller choices and form transitions can lose identity or leak private state.
- **Acceptance and review.** Reproduce legal form paths and forbidden shortcuts, compare owner/controller and LP checkpoints, and verify delayed mandatory effects in independent replay. Review each form’s exact script, text version and applicable protection window.

### 1.3E · Exodia and alternative victory conditions

- **Objective and scope.** Qualify WIN-01–13, including LP depletion, deck-out, all listed Exodia variants, Destiny Board, Final Countdown, Exodius, Ghostrick Angel of Mischief and legitimate draws.
- **Prerequisites and dependencies.** A’s draw, search and battle, B’s overlays, C’s timing and effects, and D’s LP/delayed coverage when shared. Verify terminal record semantics directly against the pinned engine.
- **Exclusions and residual risk.** Victory reason inference, concession or match scoring outside verified engine records. Aborted sessions, unsupported interactions and execution failures may look similar to a disconnected duel.
- **Acceptance and review.** Preserve the raw terminal reason and separately assert normalized win, loss or draw, or classified non-game failure. Replay terminal and nonterminal controls, preserving private hand contents before authorized disclosure. Independent review verifies reason mappings and insists on negative controls for premature victory.

### 1.3F · Hand traps and counter-interruptions

- **Objective and scope.** Qualify externally chosen windows, costs, counters, restrictions and recovery. Track F.1 core hand traps, F.2 graveyard/destruction/banishment, F.3 draw-based disruption, F.4 additional interruptions, F.5 counter-interruptions and F.6 multiple interruptions/recovery independently using HT1–HT6 in the matrix.
- **Prerequisites and dependencies.** A/B mechanics used by each fixture, C’s chain and projection and E’s terminal classification. F.6 depends on the accepted relevant F.1–F.5 fixtures. Expect private offers, window and chain ordering, declarations, private costs, draw/summon origin and restriction expiry.
- **Exclusions and residual risk.** Strategic hand trap selection, automated combo search and statistical experiments. Timing, candidate counts and offers can reveal eligibility even when identity is masked.
- **Acceptance and review.** For every applicable test, preserve identical setup and histories through the intervention point. Replay the uninterrupted baseline, alternative legal windows, counters and recoveries separately. Check persistent restriction expiry and both seats’ visibility at intervention. Independent review signs off on each subpackage and the F.6 composition evidence.

### 1.3G · Archetype integration

- **Objective and scope.** Qualify INT-01–10 with Elfnote, Angelechy, Artmage, Power Patron, the listed combinations and interruption/continuation paths.
- **Prerequisites and dependencies.** Relevant accepted A–F mechanics, particularly F.1 and F.6. Verify exact archetype spellings or official equivalents, numeric card IDs, catalog availability, Lua compatibility and script helpers before establishing executable fixtures. Record unavailable candidates as BLOCKED when verified, with a source and impact.
- **Exclusions and residual risk.** Automated discovery, strategy comparisons and broad archetype certification. Name, locale, release date and script mismatch may prevent the proposed setup.
- **Acceptance and review.** Externally scripted legal lines reach reviewed board checkpoints and reproduce each legal continuation. Hidden costs and candidates remain seat scoped. Independent review checks proposed substitutions against the original requirement and separately records any uncovered interaction.

### 1.3H · Independent system qualification

- **Objective and scope.** Independent integration gate for A–G. SYS-01–11 cover clean reproducible builds, old and new tests, external controllers, replay and prefix branching, seeded scenarios, lifecycle/isolation, protocol input validation, adversarial seat visibility, sanitizers, cleanup and abnormal termination, performance and Phase 2 readiness.
- **Prerequisites and dependencies.** Integrated package evidence and complete traceability. Reviewer selects a representative corpus spanning prompt types, privacy boundaries and outcomes. Use approved defensive protocol conformance and malformed-input rejection tests without exploit development.
- **Exclusions and residual risk.** General proof of safety or broad certification beyond the chosen corpus and environment. Historical runs and their narrow fixtures do not close the integrated gate.
- **Proposed targets.** Require 100% pass for mandatory regression and qualification tests. Aim for 100 replays per selected fixture to reveal unstable traces, 1,000 seeded executions across the reviewed corpus to exercise variation, 10,000 worker lifecycle cycles to observe cleanup trends and 100,000 generated protocol inputs including malformed cases to broaden parser coverage. Record distribution, seeds, runtime, environment and achieved counts. These are engineering targets with no statistical guarantee. Require zero unauthorized disclosures in tested scenarios and no unresolved critical or high memory-safety findings. Measure throughput, latency and peak memory with a documented workload and compare with the earlier baseline without inventing thresholds.
- **Acceptance and review.** An independent reviewer reproduces a clean build, checks hosted CI, compares fresh-process replays and prefix forks, exercises worker termination and verifies ASan/UBSan evidence. GO requires documented interface readiness, successful mandatory gates and no blocking findings. CONDITIONAL GO records a bounded approval with a closure gate. NO-GO blocks progression on missing mandatory evidence, unstable replay, leakage or unresolved blockers. Phase 2A requires accepted system evidence and separate authorization.
