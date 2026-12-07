# Native worker interface 1.1 — foundational extension

This additive, Linux-only extension retains the [v1 transport, configuration, errors, archive and trust boundary](native_interface_v1.md). Query the executable with `duel-worker --interface-version`; it prints `native-worker/1.1` without creating a duel. Profiles remain `host-v1` and use exactly the same rules, seeds, ordered Main/Extra lists and initial resources. No new setup privileges or injected board state were introduced. Old fixture transcripts are unchanged.

For opt-in monster-slot associations and the generated-token validation error, see [native worker 1.2](native_interface_v1_2.md).

## Additional decisions and constraints

Before a battle or Tribute prompt, the addressed seat receives zero or more `constraint TOKEN GROUP INDEX PARAMETER` lines. These refer to the following prompt's candidates, contain no card identities, and must be retained by the controller until it answers that token.

| Kind | Candidates and constraints | Response |
| --- | --- | --- |
| 10, battle command | Group 0: activation; group 1: attacker. Group 1 PARAMETER is the engine's direct-attack eligibility bit; group 0 PARAMETER is reserved zero. VALUE bit 0 permits Main Phase 2; bit 1 permits End Phase. | Integer `(index << 16) \| command`, command 0 activation, 1 attack, 2 Main Phase 2, 3 End Phase. OCGCore may then request a target. |
| 20, Tribute selection | Group 0: candidates. PARAMETER is the engine-provided Tribute contribution; MIN is required contribution, MAX is maximum selected cards. Do not interpret MIN as a cardinality bound for weighted Tributes. Only ordinary one-contribution cards have gameplay evidence. | Binary count followed by candidate indices, as with kind 15. Integer -1 only if cancelable. Duplicate, insufficient and out-of-range selections remain the engine's decision and produce retry when rejected. |
| 15, battle target selection | Same schema as v1. The pinned wire permits cancellation marker 2 for attack targets; projection normalizes 1 and 2 to true. | Existing binary selection or cancelable integer -1. |
| 19, position | Unchanged v1 mask; now exercised through Cyber Dragon and Monster Reborn. | Integer position bit. |

The worker validates frame syntax, seat, token, kind, representation, shape and the 512-byte capacity. It never compares decisions with a fixture policy. MSG_RETRY reissues the prompt under a fresh token. Unsupported kinds still fail with private `worker-error PROTOCOL` and exit 2. Yes/no, option, sum, unselect, declaration and advanced material prompts remain unsupported. This is not a general interactive client: description strings, activation descriptions and dynamic action explanations are not exposed.

## Visibility and observation

- Observations additionally query banished cards (zone 32), using the same 20-byte uncached scalar record. Face-up identities are public. A face-down card remains concealed from the other seat; face-down banishment has no real-card qualification in A.
- For kind 15, a candidate in the responding player's Deck is revealed **only in that player's selection prompt**. This is the engine-authorized selectable subset, not a Deck query or an ordered Deck list. Reinforcement of the Army and Foolish Burial exercise this path. Opponent Deck identities are never exposed by this rule.
- ROTA's selected card is separately confirmed by the actual Lua effect to the opponent. A card returned from the field to the opponent's hand remains absent from current hand snapshots; this does not erase legitimate prior knowledge.
- Raw movement, battle detail, card hints, hidden draws and diagnostic archives stay privileged. Added notification records are bounded and consumed, not published as raw player events. Views refresh at decisions and termination; they are not a continuous event feed. LP/damage projection is unchanged, so recovery and other unsupported LP updates still fail closed.

Only the selected foundational scenarios qualify these additions. See [protocol coverage](../qualification/results-1.3a/protocol-coverage.json) and the [package report](phase_1_3a_qualification.md). Unsupported messages, public-hand effects, control changes, arbitrary hidden-zone selections and deployed hostile local controllers remain outside this claim. The supervisor must enforce OS/file/pipe access restrictions.
