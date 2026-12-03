# Fixture card and script compatibility

The fixture reads actual numeric card records from the pinned MyCard zh-CN SQLite catalog. Take the exact catalog and script versions from [upstream.lock](../upstream.lock). The loader checks original IDs and requires each applicable card script and the three bootstrap files. The fixture makes no catalog-wide compatibility claim.

| Card | Code | Script status and runtime evidence |
| --- | ---: | --- |
| Gargoyle | 15303296 | Normal Monster exemption. Normal Summon succeeded. An uncached query returned 1,000 ATK before equipping and 2,000 after. |
| Axe of Despair | 40619825 | `c40619825.lua` loaded. Target selection consumed a byte response for Gargoyle, the engine emitted `MSG_EQUIP`, and the registered continuous ATK effect changed the query result. The recycle-from-graveyard branch was outside fixture coverage. |
| Ookazi | 19523799 | `c19523799.lua` loaded. Its chain resolved for 800 effect damage and the engine emitted `MSG_WIN`. |
| Sparks | 76103675 | `c76103675.lua` loaded during registration. The fixture set the card face-down and tested redaction. Sparks’s damage operation was outside fixture coverage. |
| Dark Magician | 46986414 | Normal Monster exemption. Remained undrawn in seat 0’s deck. |
| Blue-Eyes White Dragon | 89631139 | Normal Monster exemption. Entered seat 1’s opening hand and was visible only to that seat’s observation. |
| Summoned Skull | 70781052 | Normal Monster exemption. Remained undrawn in seat 1’s deck. |

The `constant.lua`, `utility.lua`, and `procedure.lua` helpers loaded from the pinned script tree. The fixture had no tokens, generated cards, alternate artworks, or Extra Deck cards. The harness emits the database/script compatibility check for every selected code into `record.compat`. Removing Ookazi’s script causes a test failure before a duel starts.

This is a deliberately small, non-tournament test profile. Rule 5, opening counts, starting LP, the top-first deck orders, and seed words are explicit in the [fixture host](../native/fixture.cpp). The [build log](build_log.md) records the terminal and replay evidence.
