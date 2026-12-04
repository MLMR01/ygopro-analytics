# Phase 1.3 common qualification standard

This standard governs every package and subpackage. Execute only work explicitly authorized for that package. Preserve the established dependency pins, project-owned build and all qualified regressions. A pin change requires separate approval, provenance, impact analysis and requalification of affected baselines.

## Execution and oracles

1. Use the real compiled OCGCore and actual pinned Lua card scripts. Verify catalog rows, exact card IDs and names, aliases, generated cards, script dependencies and compatible rules before selecting fixtures. Record unavailable or incompatible inputs as limitations with evidence. Preserve upstream sources.
2. Pin the rules profile and card-text version used by each oracle. Independently verify expected effects, costs, timing, eligibility, zones and terminal results against applicable card text and rules. Record deliberate custom fixture conditions. Tournament deck legality is a separate check.
3. Preserve external policy-independent control and one duel per worker process. OCGCore decides game legality. The host validates framing, association and capacity. Version incompatible native contract changes and fail safely on unsupported messages. Report unsupported data and capabilities explicitly.
4. Exercise positive and negative cases. Include near misses, illegal or stale controller inputs where applicable, and the expected failure class. For every new wire message record layout, bounds, handling, seat visibility and fallback. Preserve previously qualified regression tests.
5. Store ordered decks, profile, pins, versions, seeds, response history and prompt associations. Reproduce outcomes and relevant traces in separate workers. Preserve shared prefixes before deliberate branching and compare each suffix with its own replay.
6. Restrict raw frames, full state, deck order, diagnostics and archives to the trusted supervisor. Verify player-visible prompts, events and observations per seat. Check that hidden identities stay concealed and that authorized disclosures occur at the correct time and reach the correct recipient. Record timing and side-channel limits.

## Evidence and review

Record actual commands, platform, compiler, versions, hashes, fixture IDs, outcomes, failures and reproduction steps. Classify findings as runtime evidence, source inspection, proposed functionality or unresolved limitations. Attribute oracles and distinguish unexecuted plans from observed results. A decoder recognizing a frame, an upstream script existing, and a clean compilation each provide limited evidence.

Each authorized package delivers project-owned changes within its scope, controlled real-card fixtures, automated tests, a traceability update, a protocol coverage update, machine-readable results, build documentation, an updated risk register and a package qualification report with a GO, CONDITIONAL GO or NO-GO recommendation. Each result should identify the requirement, test and fixture IDs, input hashes, expected and actual outcomes, attempts, result status and locations of authorized artifacts.

An independent reviewer verifies the oracle, source and pin provenance, trace comparisons, negative cases, information boundaries and outstanding risks before each package merges. **GO** requires all mandatory in-scope tests and gates to pass with reproducible evidence and no unresolved critical or high findings for the claimed scope. **CONDITIONAL GO** allows only an explicitly bounded scope or follow-on activity with documented conditions, owner and closure gate. It cannot bypass a mandatory failure or authorize Phase 2. **NO-GO** applies when a mandatory result fails or lacks evidence, reproducibility or visibility is compromised, or an unresolved critical or high finding blocks the claim.
