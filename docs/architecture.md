# Proposed system architecture

This design follows the verified standalone core build and the interfaces described in [Engine API](engine_api.md). Phase 1 implements the fixture in `native/fixture.cpp`, the bounded decoder in `native/protocol.cpp`, and the pinned Linux build in `Makefile`. The layout below describes the longer-term organization.

```text
Decks + format profile + pinned catalog + pinned scripts
                        |
                        v
            Native duel host and policies <----> OCGCore + Lua
                        |
                        v
            Versioned events and snapshots
                        |
                        v
             Future Python integration
                        |
                        v
          Statistics, search, inference, optimization
```

| Boundary | Responsibility |
| --- | --- |
| Catalog and format | Normalize card records for the engine, resolve scripts, and enforce format-specific deck legality before setup. Pin locale, card pool, errata, rules, and banlist separately. |
| Native duel host | Own the duel handle, shuffled or explicitly ordered decks, callbacks, process loop, prompt handling, results, and cleanup. Start with one duel per worker process. |
| Protocol decoder | Decode whole message batches and response formats against the pinned source. Normalize events and augment them with uncached queries where needed. |
| Trace and observations | Version the trace schema. Store provenance and response history for deterministic replay. Derive seat-visible observations for policies and retain private state only in authorized omniscient traces. |
| Future Python layer | Consume stable host events and results. Use deterministic response-prefix replay for branching until benchmarks justify a different approach. Maintain uncertainty when multiple deck lists explain the same observations. |

## Proposed repository layout

```text
Makefile          Project-owned native build
upstream.lock      Core and scripts commits, Lua checksum, toolchain baseline
third_party/       Pinned upstream sources and notices
native/host/       Duel lifecycle, data callbacks, prompt handling
native/protocol/   Engine message and query decoders
data/manifests/    Database, script, format, and banlist provenance
tests/fixtures/    Decks, seeds, responses, expected outcomes
docs/             Design and evidence
python/           Future binding and analysis packages
```

The desktop checkout serves as an audit reference outside the headless build. Distribution boundaries for GPL scripts and card assets remain open. [Licensing](licensing.md)

## Native worker v1

The project now builds two clients of the pinned engine. The original fixture retains its scripted policy and historical trace contract. The external worker uses shared lifecycle, callback, catalog and response-buffer code, the checked protocol decoder, a seat projection and a pipe-based decision loop. The supervisor owns replay manifests and optional privileged journals. Ordered configuration and external controllers provide extension points for future policies and prefix branching. [Native interface v1](native_interface_v1.md)

## Package 1.3A integration

The [worker 1.1 extension](native_interface_v1_1.md) keeps the same one-duel subprocess, callbacks and pinned inputs. The decoder adds bounded foundational records and separate Tribute/battle candidate constraints. The projection adds banished-zone scalar queries and seat-authorized Deck selection identities. Generated Sheep Token catalog dependencies are loaded alongside Scapegoat, without putting tokens into the ordered decks or modifying its Lua script. The loader only permits these specifically checked token aliases; general alternate-art handling remains unqualified.

All strategies remain outside the native worker. `qualification/foundational/run.py` is test-only subprocess orchestration, not a Python application API. It constructs ordered custom decks, plays their setup turns through actual prompts, verifies checkpoints, and replays responses in separate workers. `wire.py` independently frames the privileged captures for movement-reason and battle arithmetic assertions. Neither is linked into the native host. Historical tests remain intact and `make check` also runs the foundational suite.

The opt-in 1.2 projection associates the engine's group-0 candidate index with an occupied monster slot in the acting seat's view for card and Tribute selection. Controllers join the slot to a current observation and return the selected index. The profile parser excludes generated Sheep Tokens from initial zones before the duel lifecycle begins. [Worker 1.2 contract](native_interface_v1_2.md)
