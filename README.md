# YGOPro Analytics

YGOPro Analytics is a proposed headless Yu-Gi-Oh! deck analysis platform powered by Fluorohydride’s OCGCore. It will use reproducible duels to support Python-based statistical analysis, combo discovery, inference about deck composition from partial observations, and deck optimization under explicit format constraints.

## Current status

Phase 0 documents the source assessment, upstream pins, and native build plan. The assessment built the pinned engine on Linux x86-64 and exercised it through the first decision and an integer response with synthetic card records. A complete duel with real cards and effects remains the next acceptance milestone. The platform implementation, Python interface, and analytics are planned work. See the [build log](docs/build_log.md) for the evidence and its limits.

## Scope

The proposed platform runs offline without the YGOPro desktop client. A native host supplies decks, card data, Lua scripts, and player responses. OCGCore applies rules and emits events. A future Python interface will consume normalized traces. Each run will identify its engine, card and script snapshots, rules, ordered deck inputs, and response history.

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
| [Build log](docs/build_log.md) | Phase 0 verification evidence |

This repository carries an [MIT license](LICENSE). Upstream components and card data have separate terms.
