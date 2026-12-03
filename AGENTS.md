# Engineering instructions

- Keep changes within the authorized phase. Phase 0 is documentation only. Begin Phase 1 after explicit authorization.
- Preserve upstream sources in pristine pinned checkouts. Put build definitions, host code, tests, and generated artifacts outside upstream trees. Record pin changes and compatibility evidence together.
- Keep the offline native target independent of the YGOPro desktop application, rendering, audio, and networking. Use reference host code to verify semantics and review licensing before reusing any implementation.
- Keep the native ABI, buffer ownership, callback registration, and binary engine protocol inside the native host. Expose a versioned application interface to Python after the native fixture gate.
- Begin with one active duel per worker process. Record ordered deck inputs, engine seed words, rule options, responses, and versioned data provenance. Treat scripts and card databases as separately pinned inputs.
- Keep omniscient traces separate from seat-visible observations. Deck legality and format profiles belong to the host. Include seeds and expected outcome in reproducible fixtures.
- Label claims as runtime-verified, source-verified, proposed, or open. Record the command or method, environment, input identifiers, and coverage limits when documenting a result. Update the build log when new evidence changes a phase gate.
- Review licenses and data provenance before bundling dependencies or assets. Keep notices with distributed components.
