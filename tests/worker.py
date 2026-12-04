"""Black-box Linux subprocess tests. Each simulated seat reads only its own output."""
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import queue
import re
import subprocess
import sys
import tempfile
import threading

exe, inputs = map(Path, sys.argv[1:3])
base = Path("profiles/fixture.v1")
spy, blue = 81820689, 89631139

def policy(line, branch):
    fields = line.split()
    token, seat, kind, minimum, maximum, cancel, value = map(int, fields[1:8])
    choices = [list(map(int, x.split(","))) for x in re.findall(r"\[([^]]+)\]", line)]
    if kind == 11:
        priorities = [(4, 76103675), (0, 15303296), (5, 40619825), (5, spy), (5, 19523799)]
        if branch == "unsupported":
            priorities = [(5, 70368879)]
        if branch == "short":
            priorities = priorities[-1:]
        for group, code in priorities:
            for g, index, identity, forced in choices:
                if (g, identity) == (group, code):
                    return f"int {(index << 16) | g}"
    if kind == 16:
        return "int -1"
    if kind == 18:
        slots = list(range(5))
        if branch == "alternate":
            slots.reverse()
        for zone, shift in [(4, 0), (8, 8)]:
            for slot in slots:
                if not value & (1 << (slot + shift)):
                    return f"bytes {seat:02x}{zone:02x}{slot:02x}"
    if kind == 15:
        return "bytes 0100"
    raise AssertionError(line)

def run(profile, branch, prefix=(), fault=None):
    read1, write1 = os.pipe()
    read2, write2 = os.pipe()
    proc = subprocess.Popen([exe, inputs/"cards.cdb", inputs/"scripts", profile,
                             f"/proc/self/fd/{read1}", f"/proc/self/fd/{write2}"],
                            pass_fds=(read1,write2),stdin=subprocess.PIPE,stdout=subprocess.PIPE,
                            stderr=subprocess.PIPE,text=True)
    os.close(read1)
    os.close(write2)
    channels = [proc.stdin, os.fdopen(write1,"w")]
    inbox = queue.Queue()
    def pump(stream, seat):
        with stream:
            for line in stream:
                inbox.put((seat,line.rstrip()))
        inbox.put((seat,None))
    for seat, stream in enumerate([proc.stdout, os.fdopen(read2)]):
        threading.Thread(target=pump,args=(stream,seat),daemon=True).start()
    history, views = [], [[],[]]
    closed = 0
    try:
        while closed < 2:
            seat, line = inbox.get(timeout=10)
            if line is None:
                closed += 1
                continue
            views[seat].append(line)
            if line.startswith("prompt "):
                fields = line.split()
                token, owner, kind = map(int,fields[1:4])
                assert seat == owner
                response = policy(line, branch)
                answer = f"{token} {seat} {kind} {response}"
                if len(history) < len(prefix):
                    answer = prefix[len(history)]
                if not history and fault:
                    answer = {"retry": f"{token} {seat} {kind} int 99", "seat": f"{token} 1 {kind} int 0",
                              "id": f"55 0 {kind} int 0", "format": "bad",
                              "capacity": f"1 0 {kind} bytes " + "ff"*513}[fault]
                history.append(answer)
                channels[seat].write(answer+"\n")
                channels[seat].flush()
        status = proc.wait(timeout=3)
        error = proc.stderr.read()
        if branch == "unsupported":
            assert status == 2 and "worker-error PROTOCOL" in error, error
        elif fault in ("seat","id","format","capacity"):
            assert status == 2 and "worker-error" in error, error
        else:
            assert status == 0 and all(v[-1] == "win 0 1" for v in views), error
        return history, views
    finally:
        proc.kill()
        proc.wait()
        for channel in channels:
            channel.close()

with concurrent.futures.ThreadPoolExecutor(max_workers=2) as workers:
    original = workers.submit(run,base,"original")
    independent = workers.submit(run,base,"short")
    long, views = original.result()
    short, short_views = independent.result()
assert long[0] != short[0] and views != short_views
alt, alt_views = run(base, "alternate", long[:1])
assert alt[:1] == long[:1] and alt[1] != long[1]
for seq, output in [(long,views),(short,short_views),(alt,alt_views)]:
    assert run(base, "original", seq) == (seq,output)
assert all(str(blue) not in x for x in views[0])
assert all("76103675" not in x for x in views[1])
for output in views:
    assert all("46986414" not in x and "70781052" not in x for x in output)
for fault in ["seat","id","format","capacity","retry"]:
    _, evidence = run(base,"short",fault=fault)
    if fault == "retry":
        assert "rejected 1" in evidence[0]
with tempfile.TemporaryDirectory() as tmp:
    profile = Path(tmp,"spy")
    profile.write_text(base.read_text().replace("40619825",str(spy)))
    _, reveal = run(profile,"original")
    mark = reveal[0].index(f"reveal {blue}")
    assert any(x.startswith("prompt ") and " 15 " in x and "[0,0,0,0]" in x for x in reveal[0][:mark])
    assert all(str(blue) not in x for x in reveal[0][:mark])
    profile.write_text(base.read_text().replace("19523799","70368879"))
    run(profile,"unsupported")
    for number, sequence in enumerate((long, short, alt)):
        folder = Path(tmp, str(number))
        paths = [Path(tmp, f"input{seat}") for seat in (0, 1)]
        for seat, path in enumerate(paths):
            path.write_text("".join(x+"\n" for x in sequence if x.split()[1] == str(seat)))
        env = dict(os.environ, WORKER=str(exe), INPUTS=str(inputs))
        with paths[0].open() as source:
            subprocess.run(["tools/session.sh","record",folder,base,paths[1],Path(tmp,"view1")],
                           stdin=source, stdout=subprocess.DEVNULL, env=env, check=True)
        subprocess.run(["tools/session.sh","replay",folder],env=env,check=True)
print(json.dumps({"version":1,"wins":3,"replays_matched":3,"prefix_decisions":1,
                  "engine_retry":"passed","invalid_frames":4,"private_target_and_reveal":"passed",
                  "response_counts":list(map(len,[long,short,alt])),
                  "trace_sha256":[hashlib.sha256(json.dumps(x).encode()).hexdigest()
                                  for x in (views,short_views,alt_views)]}))
