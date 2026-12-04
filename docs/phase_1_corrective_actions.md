# Phase 1.2 corrective actions and qualification

**CONDITIONAL GO for independent review of the Linux native interface v1.** A future wrapper can drive the tested decisions through separate seat pipes. Approval for general gameplay or deployment to mutually untrusted users requires additional evidence. Phase 2 remains a separate decision.

## Findings, causes and residual risk

Review of the [merged qualification](phase_1_qualification.md) confirmed Q1 through Q7. The historical replay function computes the fixture policy's choice and checks exact text equality. The private trace contains initial deck lists and raw prompts. Both behaviors are still covered by the historical regression suite; its binary is explicitly privileged.

| Finding and initial risk | Corrective action and evidence | Residual risk |
| --- | --- | --- |
| Q1 high, policy equality rejected other legal choices | A separate native worker drives the core without calling the fixture policy. Its parsers check association and encoding, then submit to OCGCore. Both a direct Ookazi activation and the longer set/summon/equip sequence won. | Low within tested decisions. Additional decision kinds need individual contracts. |
| Q2 high, private bytes and policy input shared a trace | Independent input/output channels for each seat. Identity projection resolves candidates against the acting seat's authorized state. The reveal fixture selected an opaque opponent hand candidate, then emitted its identity only on the designated confirmation channel. | The supervisor must control endpoint and filesystem access. Other reveal mechanics and prior-knowledge tracking are open. |
| Q3 high, caller capacity checked after variable-length field query | External worker avoids the aggregate field query. Only fixed scalar records are requested (8-byte header plus three 4-byte fields). Byte responses use the core's 512-byte buffer; message batches use the length from process. | Bound depends on the pinned ABI. The legacy fixture retains the original field query and must stay within its tested profile. |
| Q4 high, callbacks and registry shared across duels | Each worker owns one duel. Callback storage outlives the RAII duel; process exit reclaims worker resources. Two differently controlled workers ran concurrently. EOF, timeout and supervisor termination delimit the process lifetime. | Worker isolation within a single native address space remains unsupported. Crash recovery beyond restart/replay needs deployment tests. |
| Q5 medium, partial files on failure | Private archive uses exclusive directory creation and a completion checksum following a successful duel. Replay verifies inputs and history before accepting the result. | Aborted recordings can leave incomplete directories. Crash-durable storage and signed archives are future work. |
| Q6 high, partial protocol support | Worker returns explicit protocol failure at an unsupported record. A real Upstart Goblin sequence exercised the boundary. No unknown record gets promoted to a seat event. | Other mechanics require new fixtures, projection rules and semantic validation. |
| Q7 medium, ID-specific privacy assertions | Black-box tests inspect actual per-seat outputs across branches and test concealed target selection and Lua-driven revelation. | Coverage is example-based. General noninterference and hostile local controller isolation remain unqualified. |

## Requirements traceability

| Acceptance requirement | Executed evidence |
| --- | --- |
| 1–2 · clean build and original fixture | Pinned dependencies fetched into a new build tree. Original regression checks passed, including the historical trace digest. |
| 3–5 · independent actions and distinct lines | Controllers sent a different idle command and a different legal spell placement. The short and long lines required 4 and 21 decisions. Each reached a decoded win. |
| 6–7 · deterministic and prefix replay | Three histories reproduced their own two-seat transcripts. Separate archive replay compared per-seat response bytes and privileged raw engine batches. Replaying the first long-line response and choosing a different placement produced a third transcript. |
| 8–10 · errors, retry and ownership | Tests covered malformed syntax, oversized payload, wrong token and wrong seat. A structurally valid invalid idle command reached OCGCore. MSG_RETRY identified the rejected token and a subsequent accepted command completed the duel. |
| 11 · unsupported protocol | An unsupported real effect path terminated with the structured PROTOCOL diagnostic. Decoder conformance and malformed-message regressions also passed. |
| 12 · projection | Checked deck contents, opponent hand, face-down Sparks, per-seat prompts and target candidate redaction. The Inexperienced Spy explicitly revealed Blue-Eyes after selection. The diagnostic channel was disabled during the seat transcript checks. |
| 13–14 · lifecycle and regression | Concurrent process test, Phase 1 regression, and the Phase 1.1 workloads reran. The 10,000 cycles and 1,000 seeds exercise the shared lifecycle with the historical policy. The 100 pairs verify historical replay. They are distinct from the external-worker branch tests. |

## Evidence and limitations

The [worker results](../qualification/results-1.2/worker.json) include the hashes of the ordered, normalized seat transcripts. [Repeated qualification](../qualification/results-1.2/legacy-stress.json) records the historical stress workload. See the [build log](build_log.md) for commands and observed failures.

Only five prompt schemas are implemented. Position selection lacks an end-to-end scenario. LP accounting supports the initial conditions and observed damage messages. Other LP-changing messages fail closed. This profile has no battle, hand trap, Extra Deck, controller-change or complex forced-chain qualification. Private state can change between decisions; v1 only snapshots at defined boundaries. Experimental policies can supply independent choices for both seats. Search, inference, optimization and language bindings require separate work.

Before extending the contract, qualify more complex action descriptors, redaction for additional mechanics, OS-level privilege separation for deployed controllers, and stable diagnostic/error handling across worker crashes. [Versioned contract](native_interface_v1.md)
