# OCGCore engine API

This inventory is source-verified for Fluorohydride core `e5ce3178a7d78d3d31de0ef40993cb83b34772ce`. See the [build log](build_log.md) for the runtime-tested subset.

| Stage | Functions and contract |
| --- | --- |
| Register callbacks | `set_card_reader` populates `card_data`. `set_script_reader` serves script bytes by path. `default_script_reader` reads files relative to the working directory. `set_message_handler` receives diagnostics, which can be retrieved with `get_log_message`. Register callbacks before creating a duel. |
| Create and configure | `create_duel` takes a legacy `uint_fast32_t` seed. `create_duel_v2` takes eight `uint32_t` seed words. Both return an `intptr_t` handle. `set_player_info` sets LP, opening hand and draw counts. |
| Load input | `new_card` takes code, owner, controller, location, sequence and position. `new_tag_card` targets tag pools. `preload_script` loads a scenario. Validate card records and scripts in the host, since missing inputs can otherwise pass through setup. |
| Start and process | `start_duel` takes the rule in the upper 16 bits and flags in the lower 16 bits. `process` returns length in the low 28 bits and status in the high nibble. Drain with `get_message`, which clears the buffer. Decode every record in the batch. |
| Choose | At `PROCESSOR_WAITING`, decode and answer the active prompt with `set_responsei` or `set_responseb`. The byte form copies 512 bytes from the provided pointer. Handle and bound `MSG_RETRY`. Track `MSG_WIN` even if the processor flag is nonterminal. |
| Inspect | `query_card` and `query_field_card` accept `QUERY_*` flags. `query_field_count` reports zone occupancy. `query_field_info` emits `MSG_RELOAD_FIELD` with rule, LP, occupied slots, zone sizes, and chain context. Use uncached queries initially. |
| Destroy | `end_duel` releases the handle. Call it on completion and controlled failure. |

Query fields include code, position, current and base stats, ownership, counters, relationships and overlays. Track turns, phases, decisions and wins from messages. Query buffers are caller-owned without capacity parameters. Pin protocol layouts, size outputs conservatively, and keep decoding inside the native host. The export list has no clone/restore operation. The Edo9300 API uses different symbols, callbacks, and buffer conventions and requires separate integration.

[API header](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/ocgapi.h) · [API implementation](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/ocgapi.cpp) · [Protocol constants](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/common.h) · [Edo9300 API](https://github.com/edo9300/ygopro-core/blob/master/ocgapi.h)
