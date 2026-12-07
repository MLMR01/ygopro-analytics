# Native worker 1.2 — selectable monster slots

A supervisor selects this contract with `host-v1.2` as the first word of the duel profile. Rules, seed words, ordered zones and initial resources follow the 1.1 profile layout. `--interface-versions` lists `native-worker/1.1 native-worker/1.2`. The singular `--interface-version` reports the default `native-worker/1.1`. A `host-v1` profile retains the 1.1 player stream. The supervisor retains the profile header when recording or replaying the session. [Base transport](native_interface_v1.md) · [Foundational prompts](native_interface_v1_1.md)

## Choosing a monster

For kind 15 (select card, including battle targets) or 20 (select Tribute), the addressed seat receives its current `view`, any applicable `constraint` records, then zero or more lines of this form before the associated `prompt`:

```text
target TOKEN INDEX CONTROLLER ZONE SLOT
```

`INDEX` is the zero-based opaque group-0 candidate index for this prompt. `CONTROLLER` is the current controller of the monster. `ZONE` is the monster zone (4). `SLOT` is its zero-based sequence in that controller's zone. Join those three values to the current seat view to read the authorized position, identity and attack. A face-down enemy monster has an occupied public slot and a redacted identity. A line is emitted only when the candidate matches a monster slot in the addressed seat's projection. Candidates outside this zone have no slot association in this version.

In the two-Gargoyle fixture seat 0 sees the following lines. The accompanying view puts seat 1's attack-position Gargoyle in slot 1 and its defense-position Gargoyle in slot 3.

```text
target 33 0 1 4 1
target 33 1 1 4 3
prompt 33 0 15 1 1 1 0 [0,0,15303296,0] [0,1,15303296,0]
```

To choose slot 3, seat 0 submits `33 0 15 bytes 0101`: one selection, candidate index 1. For slot 1 it submits `33 0 15 bytes 0100`. Determine the index anew at each decision. The engine validates the choice. On retry the worker reports `rejected TOKEN` and emits fresh associations under a new token. These lines carry no card codes or raw engine records and are delivered only to the acting seat. Overlay materials and other zones have no qualified slot contract here.

## Generated-only profile entries

For both profile headers, an initial Main or Extra Deck entry from 73915052 through 73915055 on either seat causes exit 2 and exactly `worker-error CONFIG generated token in initial deck` on stderr. The worker checks this during profile parsing, before opening the card database, attaching callbacks, creating a duel or opening a diagnostic archive. Both seat streams are empty. Authorized Scapegoat generation uses all four pinned callback records, including the three aliases. The supervisor starts a fresh worker for the next duel. [Verification](phase_1_3a_functional_requalification.md#final-corrective-action-verification)
