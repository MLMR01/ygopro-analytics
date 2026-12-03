# Phase 1.1 independent engine qualification

**NO-GO for a stable Python-facing API.** The seven-card native scenario is suitable for continued regression testing. Alternate legal actions, public observation contracts and native error containment need further work before a stable integration. This audit adds tests and evidence separately from the merged implementation.

## Baseline and methods

The audit cloned main at `da29dc5f1a74a4da32b706901b0fb0af717bf63c` into a new directory. It staged fresh inputs using the repository lock and built the project using Debian x86-64 GCC 14.2. A clean checkout on the existing machine shares the host kernel and toolchain. Execute from the repository root:

```sh
make inputs
make -j2 check
bash qualification/run.sh
bash qualification/sanitize.sh
```

The release build exercises the original executable. For the two white-box workloads, the runner creates a build-local copy of the fixture source with mutable deck and seed arrays. It links the original engine. The seeded workload permutes the first four cards with MT19937 and changes the first engine seed word. This preserves the prerequisites of the single policy. It samples 24 possible opening orders and provides no estimate of behavior for arbitrary decks or policies.

## Requirements traceability

| Requirement | Evidence and interpretation |
| --- | --- |
| Clean rebuild and original suite | Fresh clone, verified inputs, original protocol and fixture tests. The original tests and upstream code have no changes in this branch. |
| Deterministic replay | Two separate native processes per pair. The runner compares all three files and checks trace equality across pairs. See [timings and hashes](../qualification/results/replays.csv). |
| Randomized fixture | [Seed and outcome log](../qualification/results/seeds.log). Each successful run requires the terminal event, effect evidence and both response encodings. |
| Lifecycle | [Cycle result](../qualification/results/cycles.log). Each iteration constructs the interpreter, loads helpers and destroys the duel in one worker. No decks are inserted in this workload. |
| Sanitizers | Full native rebuild recipe instruments core, Lua, SQLite and host. Results below. |
| Decoder generation | 100,000 seeded, well-formed batches of draw, damage and turn records with independently checked seat, amount, byte boundaries and record count. Original malformed-record regressions were also executed. Broad malformed-input fuzzing was outside this run. |
| Native ownership and isolation | Source findings below. Separate-process replay exercises process startup and shutdown. Concurrent in-process duels and worker crash recovery are unqualified. |
| Hidden information | [Surface checks](../qualification/results/surfaces.json) independently examine actual output. Own opening hand is visible, opponent opening hand is redacted, and Sparks stays absent from seat 1 views. Both the raw draw and acting-seat prompt contain its identity. |
| Independent actions | The first idle prompt offers normal summon at index zero. Submitting that advertised choice in place of setting Sparks fails the policy equality check. The rejection is captured in the surface checks. |
| Performance | Wall-clock subprocess timings include startup, input reads, execution, file writes and exit. Peak child RSS is a cumulative high-water mark across subprocesses. Measurements share this host with other qualification jobs. |
| Unsupported messages and mechanics | The machine-readable inventory classifies each pinned message constant by decoder support and fixture observation. There is no qualification for battle decisions, tag duels, chain ordering, alternate formats, Extra Deck mechanics or arbitrary scripts. |
| Python readiness | Decision and corrective actions below. |

## Defect and risk register

| ID | Finding and evidence | Consequence and corrective action |
| --- | --- | --- |
| Q1 · High · executed | A legal alternative at the first prompt is rejected because replay compares each line against the embedded policy. | Split policy choice from validation of offered actions. Accept externally supplied legal choices and test divergent branches. |
| Q2 · High · executed/static | Private output contains raw draws, ordered decks, prompts and both projected views. Prompts carry card codes. Fixture-specific view checks passed. | Give each seat a distinct typed observation and private action channel. Keep audit traces separately authorized. Test redaction with changing controllers, reveal effects and hidden targets. |
| Q3 · High · static | The legacy query API writes before returning its length. The 20-byte card buffer matches the fixed uncached scalar flags. The 4,096-byte field buffer depends on slot and chain limits. Its post-write length check cannot guarantee capacity for future profiles. | Prove pre-call bounds per supported profile or provide a capacity-aware native boundary. The fixture's 64 KiB message limit precedes allocation and the 512-byte response storage matches the core copy size. |
| Q4 · High · static | Callback registration and the core duel registry are process-global. Callback script pointers refer to host-owned vectors whose lifetime spans the duel. The active pointer clears on normal destruction. | Keep one active duel per worker and add worker supervision, timeout and abnormal-exit tests. Do not expose handles or callbacks to external clients. |
| Q5 · Medium · static | Normal paths use RAII for SQLite handles, statements and duels. Output files open before catalog validation and survive a failed run. | Publish successful artifacts atomically or include an explicit completion marker. Test failed setup and cancellation separately. |
| Q6 · High · static | The decoder supports a limited protocol subset. Some recognized records are length-checked and skipped, and unsupported IDs abort the run. | Version the supported protocol and error surface. Add fixtures and semantic checks for each promised mechanic. |
| Q7 · Medium · static | Seat redaction tests compare specific IDs, and the trusted native policy sees the raw current prompt. | Exercise indistinguishable hidden states, define what the acting seat may see for each prompt, and test exported serialization. |

The benchmark and lifecycle results qualify only the stated environment and workloads. No Python binding, engine fix or production host change is included.

## Measured results

All 100 pairs matched. All 1,000 seeds reached the same seat-0 LP victory across 24 distinct opening orders. All 10,000 create/destroy iterations completed in one process. These results characterize repeatability under a narrow fixture policy. The scope excludes arbitrary legal strategies, random deck construction and long-running matches.

| End-to-end subprocess | Median | P95 | Throughput |
| --- | ---: | ---: | ---: |
| Record | 6.81 ms | 40.66 ms | 104.83 duels/s |
| Replay | 7.02 ms | 40.11 ms | 82.06 duels/s |

Peak child RSS was 11,136 KiB during this benchmark. RSS includes process launch overhead. This measurement does not isolate allocator retention or establish a long-run memory ceiling. [Raw samples](../qualification/results/replays.csv) · [Summary and order frequencies](../qualification/results/summary.json)

**Executed sanitizer result.** The complete original suite passed with AddressSanitizer and UndefinedBehaviorSanitizer instrumentation and Linux leak detection enabled. The instrumented record and replay produced the same release trace digest. No sanitizer diagnostic was observed in the suite output or its captured negative-case logs. The generated valid-batch decoder test also passed under that instrumentation. The 10,000-cycle stress and 1,000-seed runs used the release build. [Sanitizer output](../qualification/results/sanitizers.log)

**Scope of the decision.** General external action selection and seat-safe API serialization are release blockers. General malformed-input fuzzing, arbitrary-card safety, concurrent duels in one address space, and non-Linux platforms remain unqualified.
