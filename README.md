# YGOPro Analytics

YGOPro Analytics is a proposed headless Yu-Gi-Oh! deck analysis platform powered by Fluorohydride’s OCGCore. It will use reproducible duels to support Python-based statistical analysis, combo discovery, inference about deck composition from partial observations, planning backward from target end boards, and deck optimization under explicit format constraints.

## Current status

Phase 1 includes a Linux-native fixture host. The fixture completes a real-card duel under Master Rule 2020, resolves Lua effects, checks both seats’ observations, and replays the recorded decisions byte for byte. The fixture uses a custom, small deck and LP profile. Python integration and analysis remain planned work. [Build evidence and limits](docs/build_log.md)

## Run the fixture on Linux

Use Bash, Git, curl, tar, unzip, GNU coreutils, GNU Make, and a GCC-compatible C/C++ toolchain.

```bash
make inputs
make -j2 check
```

The test writes a private trace, response history, and compatibility listing under `build/fixture.*`. The private trace includes both players’ hidden information and is for local verification. Use the host’s seat-specific observation projection for policy input.

## Scope

The proposed platform runs offline without the YGOPro desktop client. A native host supplies decks, card data, Lua scripts, and player responses. OCGCore applies rules and emits events. A future Python interface will consume normalized traces. Each run will identify its engine, card and script snapshots, rules, ordered deck inputs, and response history.

## External native controllers

The v1 worker accepts decisions over separate Linux pipes for the two seats. The supervisor can record and replay a private session archive. The original fixture remains available for historical regression tests. [Worker contract](docs/native_interface_v1.md) · [Phase 1.2 verification](docs/phase_1_corrective_actions.md)

## Documentation

| Document | Purpose |
| --- | --- |
| [Engineering instructions](AGENTS.md) | Persistent constraints and evidence standards |
| [Architecture](docs/architecture.md) | Component boundaries and proposed layout |
| [Dependency inventory](docs/dependency_inventory.md) | Upstream pins and dependency classification |
| [Engine API](docs/engine_api.md) | Duel lifecycle, protocol, and queries |
| [Build plan](docs/build_plan.md) | Compilation and validation methodology |
| [Technical risks](docs/technical_risks.md) | Known risks and open decisions |
| [Licensing](docs/licensing.md) | Source and asset obligations |
| [Roadmap](docs/roadmap.md) | Phase gates and acceptance criteria |
| [Build log](docs/build_log.md) | Phase 0 and Phase 1 verification evidence |
| [Fixture compatibility](docs/card_script_compatibility.md) | Real-card script coverage and effect results |

This repository carries an [MIT license](LICENSE). Upstream components and card data have separate terms.
