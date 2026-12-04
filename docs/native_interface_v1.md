# Native worker interface v1 (Linux)

The supervisor is trusted. Start one worker subprocess per duel with a verified catalog, script directory and profile. Give each controller access only to its own pipe endpoints. The supervisor owns the filesystem, stderr, artifacts and shutdown. The test runner demonstrates process construction using anonymous pipes. [Controller example](../tests/worker.py)

```text
duel-worker CATALOG SCRIPT_DIR PROFILE SEAT1_INPUT_PATH SEAT1_OUTPUT_PATH [NEW_DIAGNOSTIC_DIR]
```

Seat 0 reads stdout and writes stdin. For seat 1 pass inherited pipes using Linux `/proc/self/fd/N` paths. Each output emits newline-delimited records. Controllers consume concurrently. On a prompt the worker blocks on the addressed input. Closing the active input aborts; process exit releases resources. A 60-second worker alarm and a 10,000-step limit bound this qualification workload. Deploy separate OS principals or a supervisor sandbox before treating controllers as mutually hostile local programs.

## Configuration and replay

The whitespace-delimited profile begins with `host-v1`, packed rule/options (327680), eight unsigned seed words, then each seat's LP/opening count/draw count, counted main list and counted extra list. Lists are top-first. See [fixture profile](../profiles/fixture.v1). The loader supports the tested original IDs and their scripts. Link/alias conversions, Extra Deck mechanics, format legality and additional rule profiles remain unqualified.

```sh
make inputs
make -j2 check
tools/session.sh record NEW_ARCHIVE profiles/fixture.v1 SEAT1_INPUT SEAT1_OUTPUT
tools/session.sh replay ARCHIVE
```

Recording uses the live pipe interface and a new owner-private archive. It stores profile, dependency lock, hashes for the lock, worker, core and profile, plus the actual per-seat frames and raw batch trace. The supervisor checks Git pins, clean input trees and catalog checksum. Replay checks the archive and runtime identity, launches a separate worker and compares both response streams and engine batches. Archives are trusted local files. The manifest gives reproducibility and integrity checks without authentication. A prefix controller feeds the recorded frames up to the chosen token and then answers the next projected prompt. Each continuation can be independently recorded.

## Wire records

- `view VIEWER lp=L deck=D hand=H ... [controller,zone,slot,position,code,attack] ...` describes the two seats in order. Only the viewer's hand, occupied field slots and graveyards are listed. A hidden field slot has zero code and attack. Deck identities stay private. Field cards and current counts refresh at decision and terminal boundaries.
- `prompt TOKEN SEAT KIND MIN MAX CANCEL VALUE [group,index,visible_code,forced] ...` belongs exclusively to the acting seat. Token numbers increase within the worker. Hidden candidates retain their index with identity zero. Idle groups 0–5 correspond to summon, special summon, reposition, set monster, set spell/trap and activate. VALUE carries the battle/end/shuffle flags in bits 0–2. Chain MIN indicates a forced choice. Place VALUE is the forbidden-zone mask. Position MAX is the allowed-position mask.
- Submit `TOKEN SEAT KIND int SIGNED_DECIMAL` or `TOKEN SEAT KIND bytes HEX`. Idle commands encode group in the low half and index in the high half. A card selection supplies a one-byte count followed by indices; cancelable card selections also permit integer -1. Places use seat/zone/slot triples. Chains use a candidate index or -1 for pass. Position uses an allowed position bit. The worker checks frame length, association, representation and shape and zero-pads binary input to 512 bytes. OCGCore makes the final decision on legality.
- `rejected TOKEN` reports engine retry. A new token accompanies the reissued prompt. Malformed frames terminate with exit 2 and a supervisor-side `worker-error` diagnostic (association, format, type, shape or input). An unrecognized or incompatible engine record terminates with `PROTOCOL`. Controllers should treat EOF without a win as failure. Keep stderr private.
- `event KIND SEAT VALUE` projects new turn, new phase and damage. For new phase the seat field is reserved. `reveal CODE` delivers explicit confirmation to the designated recipient. `win WINNER REASON` terminates the encounter. Hints, raw movement and raw draw records stay private. The terminal projection does not reconstruct earlier hidden knowledge.

## Scope

The supported decision kinds are 11, 15, 16, 18 and 19. The tested corpus exercises all except position selection. Recognized notification layouts are enumerated in [the decoder](../native/protocol.cpp); card confirmation adds kind 31 to the Phase 1 inventory. The worker rejects other layouts before releasing batch projections. Recovery, battle commands, hand traps, complex targeting, public-hand effects and general reveal/reshuffle tracking need separate qualification. Each externally controlled seat may choose any supported response without invoking a built-in strategy.

## Foundational extension

Package 1.3A adds the versioned [native worker 1.1 contract](native_interface_v1_1.md). The historical v1 results above retain their original scope; consult the extension for newly qualified battle, Tribute, position, search and banishment behavior.
