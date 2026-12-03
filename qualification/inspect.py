"""Check privacy surfaces and derive message support from the pinned sources."""
import json
from pathlib import Path
import re
import subprocess
import tempfile

output = Path("qualification/results")
fixture = next(Path("build").glob("fixture.*/record.trace"))
lines = fixture.read_text().splitlines()
opening = [next(line for line in lines if line.startswith(f"view {seat}")) for seat in (0, 1)]
assert "89631139" not in opening[0] and "89631139" in opening[1]
assert "76103675" in opening[0] and all("76103675" not in line for line in lines if line.startswith("view 1 "))
first_draw = bytes.fromhex(next(line.split()[2] for line in lines if line.startswith("event 90 ")))
first_idle = bytes.fromhex(next(line.split()[2] for line in lines if line.startswith("event 11 ")))
assert (76103675).to_bytes(4, "little") in first_draw
assert (76103675).to_bytes(4, "little") in first_idle
assert first_idle[2] > 0 and int.from_bytes(first_idle[3:7], "little") == 15303296
with tempfile.TemporaryDirectory() as tmp:
    directory = Path(tmp)
    history = fixture.with_suffix(".responses").read_text().splitlines()
    history[0] = "11 0 int 0"  # Advertised normal summon, index zero
    alt = directory / "alternate"
    alt.write_text("\n".join(history) + "\n")
    result = subprocess.run(["build/duel-fixture", "build/inputs/cards.cdb", "build/inputs/scripts",
                             directory/"trace", directory/"responses", directory/"compat", alt],
                            capture_output=True, text=True)
    assert result.returncode != 0 and "does not match" in result.stderr

definitions = dict(re.findall(r"^#define (MSG_\w+)\s+(\d+)", Path("build/inputs/core/common.h").read_text(), re.M))
handled = set(re.findall(r"case (MSG_\w+):", Path("native/protocol.cpp").read_text()))
observed = {line.split()[1] for line in lines if line.startswith("event ")}
(output/"surfaces.json").write_text(json.dumps({
    "opening_views": opening, "private_draw_contains_sparks": True,
    "private_prompt_contains_sparks": True, "seat1_redacts_sparks_all_checkpoints": True,
    "alternative_legal_response": result.stderr.strip(),
    "messages": {name: ("observed" if value in observed else "implemented_unobserved" if name in handled
                        else "unsupported") for name, value in definitions.items()}
}, indent=2) + "\n")
