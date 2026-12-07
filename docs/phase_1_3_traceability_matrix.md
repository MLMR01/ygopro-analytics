# Phase 1.3 requirements traceability matrix

Package A status refers to the final corrective candidate `57263b5` and its controlled fixtures. The earlier independent decision on PR #6 remains in the [original review](phase_1_3a_independent_review.md). Later packages retain their planned status.

Allowed qualification statuses are **NOT STARTED**, **IN PROGRESS**, **PASS**, **FAIL**, **BLOCKED**, **PARTIALLY QUALIFIED** and **NOT APPLICABLE**. Assign PASS only with linked runtime evidence and reviewed oracles. Record partial coverage, blocker evidence or applicability rationale alongside the status.

## Package 1.3A

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| FND-01 | Normal Summoning | Gargoyle | Normal Summon occupies the chosen legal slot | Idle, place, summon | `T-FND-01` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Second ordinary Normal Summon unavailable |
| FND-02 | Single-monster Tribute Summoning | Summoned Skull | One eligible Tribute leaves field before summon | Card selection, movement, summon | `T-FND-02` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | No eligible Tribute |
| FND-03 | Two-monster Tribute Summoning | Blue-Eyes White Dragon | Two distinct eligible Tributes leave field | Card selection, movement, summon | `T-FND-03` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Duplicate or insufficient selections |
| FND-04 | Flip Summoning | Man-Eater Bug | Eligible set monster flips and queues its trigger | Idle, flip, chain | `T-FND-04` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Newly set monster cannot freely Flip Summon |
| FND-05 | Special Summoning from Graveyard | Monster Reborn | Eligible graveyard target moves to chosen zone | Target, movement, special summon | `T-FND-05` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Prohibited revival target |
| FND-06 | Special Summoning from hand | Cyber Dragon | Hand summon observes field conditions | Idle, placement, special summon | `T-FND-06` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Own field occupied |
| FND-07 | Deck searching | Reinforcement of the Army | Eligible Warrior enters hand and deck handling follows effect | Private selection, movement, shuffle | `T-FND-07` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | No eligible search candidate |
| FND-08 | Drawing cards | Pot of Greed | Exactly two draws reach authorized hand | Draw, hand counts | `T-FND-08` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Insufficient deck prevents activation (corrected against pinned oracle) |
| FND-09 | Destruction | Raigeki | Eligible opposing monsters are destroyed | Movement, reason, public zone | `T-FND-09` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Protected monster survives |
| FND-10 | Banishment | Soul Release | Selected graveyard cards are banished | Selection, movement, banished zone | `T-FND-10` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Out-of-range or ineligible target |
| FND-11 | Returning to hand | Compulsory Evacuation Device | Target returns to owner's hand where applicable | Target, movement, private hand | `T-FND-11` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Target leaves before resolution |
| FND-12 | Battle and damage calculation | Gargoyle / Summoned Skull and Celtic Guardian / two Gargoyles | Select a public slot by opaque index, reconcile LP and destroyed instance | Battle command, kind 15, target association, damage and movement | `T-FND-12`, `T-FND-12-TARGET-*` | [Functional and instrumented runs](phase_1_3a_functional_requalification.md#final-corrective-action-verification) | PASS | Version 1.1 lacks the same-code slot association. Other selection families need their own evidence. |
| FND-13 | Battle position changes | Gargoyle | Legal position change reflected in field | Idle, position, position change | `T-FND-13` | [A report](phase_1_3a_qualification.md#requirement-results), [raw results](../qualification/results-1.3a/release.json) | PASS | Prohibited second change |
| FND-14 | Token generation and setup validation | Scapegoat, original malformed 73915053 opening deck | Four Sheep Tokens generated on field. Reject all four generated-only IDs from initial zones and exit cleanly. | Special summon, placement, token catalog, profile parser | `T-FND-14`, `T-FND-14-PROFILE`, `T-FND-14-GENERATED` | [Original profile and instrumented control](phase_1_3a_functional_requalification.md#final-corrective-action-verification) | PASS | Other generated families and interruptions inside other engine processors remain unqualified. |

## Package 1.3B

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| SUM-01 | Synchro Summoning | Junk Synchron, Speed Warrior, Junk Warrior | Eligible Tuner and non-Tuner consumed | Material selection, place, summon | `T-SUM-01` | Pending | NOT STARTED | Wrong levels or Tuner eligibility |
| SUM-02 | Xyz Summoning | Number 39: Utopia | Eligible materials attach as overlays | Selection, overlay, summon | `T-SUM-02` | Pending | NOT STARTED | Wrong levels |
| SUM-03 | Fusion Summoning | Polymerization, Flame Swordsman | Required materials consumed and Fusion summoned | Selection, movement, summon | `T-SUM-03` | Pending | NOT STARTED | Incorrect material |
| SUM-04 | Link Summoning | LANphorhynchus | Correct Link materials and zone | Material selection, Link data, placement | `T-SUM-04` | Pending | NOT STARTED | Illegal linked zone |
| SUM-05 | Ritual Summoning | Black Luster Soldier, Black Luster Ritual | Ritual from hand with eligible Tributes | Selection, movement, summon | `T-SUM-05` | Pending | NOT STARTED | Level total insufficient |
| SUM-06 | Pendulum Summoning | Stargazer Magician, Timegazer Magician | Eligible monsters summoned within scales | Multi-selection, scales, zone, summon | `T-SUM-06` | Pending | NOT STARTED | Outside scales or illegal Extra Deck slot |
| SUM-07 | Contact Fusion | Gladiator Beast Gyzarus | Required field materials returned by procedure | Selection, movement, summon | `T-SUM-07` | Pending | NOT STARTED | Missing named material |
| SUM-08 | Alternative Xyz procedure | Divine Arsenal AA-ZEUS | Eligible existing Xyz and materials transfer | Battle history, overlay, summon | `T-SUM-08` | Pending | NOT STARTED | No qualifying battle |
| SUM-09 | Alternative legal materials | Two legal Junk Warrior material sets | Each choice consumes its own set | Candidate bounds, movement | `T-SUM-09` | Pending | NOT STARTED | Ineligible set rejected |
| SUM-10 | Consecutive Extra Deck summons | Utopia into AA-ZEUS | Both transitions maintain overlays and zone rules | Summon, battle, overlay, placement | `T-SUM-10` | Pending | NOT STARTED | Restricted follow-on summon |

## Package 1.3C

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| CHN-01 | Multi-link chains | Mystical Space Typhoon and Book of Moon | Multiple links retain activator and link indices | Chain selection and link events | `T-CHN-01` | Pending | NOT STARTED | Invalid timing offer or response |
| CHN-02 | Reverse-order chain resolution | Book of Moon chained to targeting effect | Resolve later link first | Chain solving and solved | `T-CHN-02` | Pending | NOT STARTED | Assert forward-order result is incorrect |
| CHN-03 | Activation negation | Solemn Judgment vs Spell | Activation marked negated and operation absent | Chain negation, LP cost | `T-CHN-03` | Pending | NOT STARTED | Illegal activation window |
| CHN-04 | Effect negation | Skill Drain vs face-up monster effect | Activation observed and effect suppressed as applicable | Chain and effect result | `T-CHN-04` | Pending | NOT STARTED | Outside Skill Drain's applicable state |
| CHN-05 | Summon negation | Solemn Warning | Summon procedure interrupted at correct window | Summon attempt, chain, movement | `T-CHN-05` | Pending | NOT STARTED | Wrong summon window |
| CHN-06 | Targeting effects | Book of Moon | Selection occurs at activation and valid target changes position | Target selection, chain, position | `T-CHN-06` | Pending | NOT STARTED | Ineligible target |
| CHN-07 | Non-targeting effects | Raigeki | Effect operates without target prompt | Chain, movement | `T-CHN-07` | Pending | NOT STARTED | No invented target prompt |
| CHN-08 | Discard and other activation costs | Twin Twisters | Discard on activation remains after negation | Selection, cost reason, movement | `T-CHN-08` | Pending | NOT STARTED | Cannot pay discard |
| CHN-09 | Life Point payments | Solemn Judgment | Payment reconciles with engine LP | Payment event and query | `T-CHN-09` | Pending | NOT STARTED | Insufficient LP where applicable |
| CHN-10 | Once-per-turn restrictions | Verified once-per-turn script | First activation available and legal reset observed | Idle/chain offers, turn | `T-CHN-10` | Pending | NOT STARTED | Second activation within restricted window unavailable |
| CHN-11 | Simultaneous trigger effects | Two eligible graveyard triggers | Independent controller selects legal trigger order | Trigger ordering, chain | `T-CHN-11` | Pending | NOT STARTED | Illegal order rejected |
| CHN-12 | Mandatory and optional effects | Verified mandatory plus optional triggers | Mandatory link occurs while optional branch can be declined | Chain choice, forced flag | `T-CHN-12` | Pending | NOT STARTED | Passing mandatory choice rejected |
| CHN-13 | Target disappearance before resolution | Compulsory versus Book of Moon | Earlier target leaves and operation follows script | Target, movement, chain | `T-CHN-13` | Pending | NOT STARTED | No retargeting without authority |
| CHN-14 | Card declaration | Mind Crush | Declared card validated and effect resolves | Declare card and hand projection | `T-CHN-14` | Pending | NOT STARTED | Invalid declaration |
| CHN-15 | Continuous effects | Skill Drain | Effect applies and ceases with source | Status and chain context | `T-CHN-15` | Pending | NOT STARTED | Inactive source cannot sustain effect |
| CHN-16 | Temporary restrictions | Dimensional Barrier | Named restriction expires at correct boundary | Declare option, restrictions, phase | `T-CHN-16` | Pending | NOT STARTED | Restricted summon unavailable |
| CHN-17 | Effect immunity | The Arrival Cyberse @Ignister | Unrelated effect leaves immune card unaffected | Effect, status, movement | `T-CHN-17` | Pending | NOT STARTED | Nonimmune control responds |

## Package 1.3D

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| GOD-01 | Obelisk the Tormentor | Obelisk | Three Tributes and applicable targeting protection | Tribute, summon, protection | `T-GOD-01` | Pending | NOT STARTED | Two Tributes or forbidden target |
| GOD-02 | Slifer the Sky Dragon | Slifer | Three Tributes and ATK/DEF follow hand changes | Tribute, draw, stats, triggers | `T-GOD-02` | Pending | NOT STARTED | Ineligible summon or suppressed trigger |
| GOD-03 | The Winged Dragon of Ra | Ra | Authorized summon and LP conversion reconcile | Tribute, position, LP, stats | `T-GOD-03` | Pending | NOT STARTED | Forbidden ordinary revival |
| GOD-04 | Ra – Sphere Mode | Sphere Mode | Legal opponent Tribute and ownership/control transitions | Tribute, redirect, control, phase | `T-GOD-04` | Pending | NOT STARTED | Insufficient eligible Tributes |
| GOD-05 | Ra – Immortal Phoenix | Immortal Phoenix | Conditional Special Summon and immunity verified | Trigger, summon, immunity | `T-GOD-05` | Pending | NOT STARTED | Unmet condition |
| GOD-06 | Combined Ra form interactions | All three Ra forms | Legal transitions preserve identity, owner and timing | Chain, movement, control, summon | `T-GOD-06` | Pending | NOT STARTED | Disallowed form substitution |
| GOD-07 | Negation, protection and immunity | God forms and Judgment / removal controls | Different protections produce their documented outcomes | Negation, query, chain | `T-GOD-07` | Pending | NOT STARTED | Forbidden target suppressed |
| GOD-08 | Mandatory delayed and End Phase effects | Ra forms and Slifer | Mandatory effects occur at specified delayed boundary | End Phase and forced chain | `T-GOD-08` | Pending | NOT STARTED | Absent when timing condition unmet |

## Package 1.3E

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| WIN-01 | Life Point depletion | Ookazi | Engine terminal result and observed reason follow LP depletion | Damage, win | `T-WIN-01` | Pending | NOT STARTED | Nonlethal damage continues |
| WIN-02 | Deck-out | Short deck and forced draw | Failed required draw triggers engine outcome | Draw, win | `T-WIN-02` | Pending | NOT STARTED | Drawing final available card alone continues |
| WIN-03 | Exodia in opening hand | All five pieces | Opening-hand check yields verified engine outcome | Opening draws, win | `T-WIN-03` | Pending | NOT STARTED | Replace one piece and continue |
| WIN-04 | Draw fifth Exodia piece | Four pieces plus ordered draw | Fifth piece completes win on draw | Draw, win | `T-WIN-04` | Pending | NOT STARTED | Draw unrelated card |
| WIN-05 | Add fifth Exodia piece | Sangan or verified eligible search | Legal effect adds missing piece and wins | Selection, hand movement, win | `T-WIN-05` | Pending | NOT STARTED | Search unrelated card |
| WIN-06 | Four pieces without victory | Four Exodia pieces | Duel remains active | Hand and progression | `T-WIN-06` | Pending | NOT STARTED | Terminal assertion fails if premature |
| WIN-07 | Pieces across zones without victory | Exodia split across eligible zones | No victory while pieces outside hand | Zone query, progression | `T-WIN-07` | Pending | NOT STARTED | No cross-zone aggregation |
| WIN-08 | Destiny Board | Destiny Board and Spirit Messages | Correct completion yields engine outcome | Delayed triggers, placement, win | `T-WIN-08` | Pending | NOT STARTED | Missing or removed piece |
| WIN-09 | Final Countdown | Final Countdown | Terminal occurs at correct turn boundary | LP payment, turn count, win | `T-WIN-09` | Pending | NOT STARTED | Earlier boundary remains active |
| WIN-10 | Exodius the Ultimate Forbidden Lord | Exodius and five pieces | Only qualifying sends satisfy condition | Battle, reasoned movement, win | `T-WIN-10` | Pending | NOT STARTED | Nonqualifying send |
| WIN-11 | Ghostrick Angel of Mischief | Angel of Mischief and materials | Verified material threshold produces outcome | Overlay count, win | `T-WIN-11` | Pending | NOT STARTED | One material short |
| WIN-12 | Legitimate draw | Simultaneous LP depletion fixture | Verified engine draw sentinel and reason | Damage, win | `T-WIN-12` | Pending | NOT STARTED | One side survives |
| WIN-13 | Execution versus outcome | Completed duel, abort and unsupported scenario | Only decoded terminal message gets game outcome | Win, EOF, structured error | `T-WIN-13` | Pending | NOT STARTED | Crash, timeout and unsupported interactions never score |

## Package 1.3G

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| INT-01 | Elfnote | Verified Elfnote starters | Scripted line reaches reviewed board | Summon, trigger, selection | `T-INT-01` | Pending | NOT STARTED | Illegal material/zone |
| INT-02 | Angelechy | Verified Angelechy starters | Scripted line reaches reviewed board | Summon, trigger, selection | `T-INT-02` | Pending | NOT STARTED | Unavailable required resource |
| INT-03 | Elfnote and Angelechy | Verified combined engine | Cross-archetype step resolves legally | Chain, summon, movement | `T-INT-03` | Pending | NOT STARTED | Incorrect material rejected |
| INT-04 | Artmage | Verified Artmage starters | Scripted line reaches reviewed board | Selection, chain, summon | `T-INT-04` | Pending | NOT STARTED | Restricted follow-up rejected |
| INT-05 | Power Patron | Verified Power Patron starters | Scripted line reaches reviewed board | Chain, movement, summon | `T-INT-05` | Pending | NOT STARTED | Ineligible candidate rejected |
| INT-06 | Elfnote, Angelechy and Power Patron | Verified three-way card pool | Ordered interaction and restrictions preserved | Chain, summon, restrictions | `T-INT-06` | Pending | NOT STARTED | Forbidden continuation absent |
| INT-07 | Elfnote vs Ash Blossom | INT-01 plus Ash Blossom | Externally selected legal interruption changes result | Private chain, cost, negation | `T-INT-07` | Pending | NOT STARTED | Ineligible timing absent |
| INT-08 | Elfnote vs Nibiru | INT-01 plus Nibiru | Eligible window and resulting board verified | Chain, summon count, token | `T-INT-08` | Pending | NOT STARTED | Early activation unavailable |
| INT-09 | Elfnote vs Droll & Lock Bird | INT-01 plus Droll | Permitted window and rest-of-turn restriction verified | Draw/search events, chain, restriction | `T-INT-09` | Pending | NOT STARTED | Outside trigger window unavailable |
| INT-10 | Alternative combo continuations | Verified INT prefix and two legal choices | Each branch reaches its own reproducible state | Prompt identity and prefix replay | `T-INT-10` | Pending | NOT STARTED | Wrong token or stale action rejected |

## Package 1.3F.1

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| HT1-01 | Ash Blossom & Joyous Spring | Ash Blossom vs Reinforcement of the Army | Selected legal interruption suppresses search | Private chain, discard, negation | `T-HT1-01` | Pending | NOT STARTED | Decline preserves baseline |
| HT1-02 | Infinite Impermanence | Impermanence and eligible monster | Target negated from legal activation zone | Private chain, target, negation | `T-HT1-02` | Pending | NOT STARTED | Hand activation unavailable with own cards |
| HT1-03 | Effect Veiler | Veiler vs Main Phase monster | Target effect suppressed for duration | Private chain, cost, status | `T-HT1-03` | Pending | NOT STARTED | Outside opponent Main Phase |
| HT1-04 | Droll & Lock Bird | Droll after deck-to-hand effect | Further applicable additions restricted | Trigger, cost, timing | `T-HT1-04` | Pending | NOT STARTED | No preceding qualifying addition |
| HT1-05 | Nibiru, the Primal Being | Nibiru after qualifying summons | Tributes and token follow effect | Counts, chain, movement, summon | `T-HT1-05` | Pending | NOT STARTED | Below summon threshold |

## Package 1.3F.2

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| HT2-01 | Ghost Belle & Haunted Mansion | Ghost Belle vs Monster Reborn | Applicable activation negated | Chain, cost, negation | `T-HT2-01` | Pending | NOT STARTED | Ineligible effect |
| HT2-02 | Ghost Ogre & Snow Rabbit | Ghost Ogre vs face-up source | Source destroyed and effect result verified separately | Chain, cost, movement | `T-HT2-02` | Pending | NOT STARTED | Invalid trigger window |
| HT2-03 | D.D. Crow | Crow vs graveyard target | Target banished and downstream result checked | Private chain, target, banish | `T-HT2-03` | Pending | NOT STARTED | Target disappears |
| HT2-04 | Dimension Shifter | Shifter with empty graveyard | Replacement applies and expires | Cost, movement, phase | `T-HT2-04` | Pending | NOT STARTED | Nonempty graveyard |
| HT2-05 | Artifact Lancea | Lancea vs banishment | Banishment prevented during restriction | Chain, cost, movement | `T-HT2-05` | Pending | NOT STARTED | Outside legal window |
| HT2-06 | Bystial Magnamhut | Magnamhut vs LIGHT/DARK target | Target banished, summon and delayed effect checked | Target, summon, delayed trigger | `T-HT2-06` | Pending | NOT STARTED | No eligible target |
| HT2-07 | Skull Meister | Meister vs graveyard effect | Eligible graveyard effect negated | Chain, discard, effect outcome | `T-HT2-07` | Pending | NOT STARTED | Effect activated elsewhere |

## Package 1.3F.3

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| HT3-01 | Maxx "C" | Maxx "C" and Special Summons | Draws follow eligible summon events | Chain, draw, expiry | `T-HT3-01` | Pending | NOT STARTED | Normal Summon gives no draw |
| HT3-02 | Mulcharmy Fuwalos | Fuwalos and Deck/Extra Deck summons | Qualifying draws and end-phase hand handling | Summon origin, draw, selection | `T-HT3-02` | Pending | NOT STARTED | Ineligible origin |
| HT3-03 | Mulcharmy Purulia | Purulia and hand summons | Qualifying draws and end-phase hand handling | Summon origin, draw, selection | `T-HT3-03` | Pending | NOT STARTED | Ineligible origin |
| HT3-04 | Mulcharmy Meowls | Meowls and graveyard/banished summons | Qualifying draws and end-phase hand handling | Summon origin, draw, selection | `T-HT3-04` | Pending | NOT STARTED | Ineligible origin |

## Package 1.3F.4

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| HT4-01 | PSY-Framegear Gamma | Gamma and PSY-Frame Driver | Negation and qualifying summons resolve | Chain, summon, movement | `T-HT4-01` | Pending | NOT STARTED | Controlled monster or missing resource |
| HT4-02 | Dominus Impulse | Impulse vs eligible summon effect | Negation and hand-use restriction tracked | Chain, restrictions | `T-HT4-02` | Pending | NOT STARTED | Ineligible activation |
| HT4-03 | Dominus Purge | Purge vs eligible addition effect | Negation and hand-use restriction tracked | Chain, restrictions | `T-HT4-03` | Pending | NOT STARTED | Ineligible activation |
| HT4-04 | Fantastical Dragon Phantazmay | Phantazmay vs Link Summon | Summon, draw and hand return reconcile | Link trigger, draw, selection | `T-HT4-04` | Pending | NOT STARTED | Non-Link summons |
| HT4-05 | Herald of Orange Light | Herald and Fairy cost | Cost paid and effect negated | Selection, cost, chain | `T-HT4-05` | Pending | NOT STARTED | Insufficient Fairy cost |

## Package 1.3F.5

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| HT5-01 | Called by the Grave | Called by vs discarded hand trap | Eligible target banished and restrictions tracked | Chain, target, banish, expiry | `T-HT5-01` | Pending | NOT STARTED | No target |
| HT5-02 | Crossout Designator | Crossout and named card in deck | Declaration, banish and negation reconcile | Declare, private deck selection, banish | `T-HT5-02` | Pending | NOT STARTED | No matching deck card |
| HT5-03 | Triple Tactics Talent | Talent after eligible monster effect | Selected mode resolves | Option, draw/control/hand projection | `T-HT5-03` | Pending | NOT STARTED | No qualifying activation |
| HT5-04 | Triple Tactics Thrust | Thrust after eligible monster effect | Eligible Spell/Trap set or added as applicable | Option, search, placement | `T-HT5-04` | Pending | NOT STARTED | Unavailable destination or timing |
| HT5-05 | Forbidden Droplet | Droplet against monster board | Cost and response restrictions verified | Cost selection, chain, stats | `T-HT5-05` | Pending | NOT STARTED | Insufficient costs |
| HT5-06 | Forbidden Chalice | Chalice against face-up monster | ATK change, negation and expiry verified | Target, stats, phase | `T-HT5-06` | Pending | NOT STARTED | Ineligible target |

## Package 1.3F.6

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| HT6-01 | Uninterrupted baseline | Pinned scripted opening | Reference checkpoints reproduced | Archive and replay | `T-HT6-01` | Pending | NOT STARTED | Altered prefix detected |
| HT6-02 | Externally selected timing | Same prefix plus one interruption | Authorized seat chooses intervention | Prompt association, chain | `T-HT6-02` | Pending | NOT STARTED | Wrong seat rejected |
| HT6-03 | Alternative legal windows | Same initial state, separate legal windows | Independent branches replay | Chain, prefix | `T-HT6-03` | Pending | NOT STARTED | Expired window unavailable |
| HT6-04 | Multiple hand traps | Two legal externally driven interruptions | Costs, actions and results reconcile | Private prompts, chains | `T-HT6-04` | Pending | NOT STARTED | Invalid repeated activation |
| HT6-05 | Counter-interruptions | Hand trap plus eligible counter | Counter resolves at correct link | Chain ordering, negation | `T-HT6-05` | Pending | NOT STARTED | Illegal counter timing absent |
| HT6-06 | Recovery continuations | Disrupted board plus two continuations | Each legal recovery reaches its own checkpoints | Response records and replay | `T-HT6-06` | Pending | NOT STARTED | Stale prompt rejected |
| HT6-07 | Persistent restriction and expiration | Applicable interruption with duration | Boundary removes restriction when required | Phase, offers, status | `T-HT6-07` | Pending | NOT STARTED | Early expiration rejected |
| HT6-08 | Deterministic prefix branching | One recorded prefix and multiple decisions | Common prefix and independent suffixes reproduced | Archive identity, responses | `T-HT6-08` | Pending | NOT STARTED | Changed seed or pin invalidates comparison |

## Package 1.3H

| Requirement | Mechanic or capability | Proposed fixture | Expected outcome | Native protocol dependency | Test reference | Evidence | Status | Residual risk / negative oracle |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| SYS-01 | Reproducible build and CI | Clean pinned Linux checkout | Clean and hosted runs reproduce required results | Build identity | `T-SYS-01` | Pending | NOT STARTED | Changed pin fails integrity |
| SYS-02 | Historical and new mandatory regressions | Phase 1 through 1.3G suites | All mandatory tests pass | All reviewed interfaces | `T-SYS-02` | Pending | NOT STARTED | Missing evidence prevents pass |
| SYS-03 | Independent external controller | Two independent seat clients | Legal choices drive outcomes | Versioned seat pipes | `T-SYS-03` | Pending | NOT STARTED | Wrong seat and token rejected |
| SYS-04 | Deterministic replay and prefix branching | Selected corpus from A–G | 100 repeats per selected fixture and alternative branches agree | Archive and responses | `T-SYS-04` | Pending | NOT STARTED | Changed history rejected or diverges explicitly |
| SYS-05 | Seeded execution | Stratified representative corpus | 1,000 seeded runs accounted for | Seed, state, result | `T-SYS-05` | Pending | NOT STARTED | Unexpected divergence recorded |
| SYS-06 | Worker lifecycle and isolation | Short sessions and concurrent workers | 10,000 cycles plus cross-worker separation | Lifecycle and pipe ownership | `T-SYS-06` | Pending | NOT STARTED | EOF, timeout, kill, crash |
| SYS-07 | Generated protocol inputs | Qualified message formats | 100,000 documented valid and malformed inputs handled to specification | Decoder and response frames | `T-SYS-07` | Pending | NOT STARTED | Malformed input terminates safely |
| SYS-08 | Information isolation | Paired hidden states and legal reveal cases | No unauthorized disclosure in tested projections | Observations, choices, events, diagnostics | `T-SYS-08` | Pending | NOT STARTED | Cross-seat access and premature reveal |
| SYS-09 | Sanitizers and cleanup | Instrumented clean build | ASan and UBSan evidence with cleanup on error paths | Fixed buffers and ownership | `T-SYS-09` | Pending | NOT STARTED | Abnormal termination and partial archive |
| SYS-10 | Performance | Representative phased workload | Throughput, latency and peak RSS recorded against baseline | Process and trace instrumentation | `T-SYS-10` | Pending | NOT STARTED | Report noisy or failed samples |
| SYS-11 | Phase 2 readiness | Independent interface review | Version, support boundaries and evidence accepted | Native contract and traces | `T-SYS-11` | Pending | NOT STARTED | Open critical/high blockers prevent GO |
