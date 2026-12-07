"""Black-box regressions for the two independent review findings (Linux worker)."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from run import entries

HERE = Path(__file__).resolve().parent
SHEEP = range(73915052, 73915056)


def choose_target(prompt, view, labels, position):
    """The controller receives only the current seat's public lines."""
    token = int(prompt.split()[1])
    candidates = entries(prompt)
    assert candidates == [[0, 0, 15303296, 0], [0, 1, 15303296, 0]]
    choices = {}
    for line in labels:
        request, index, owner, zone, slot = map(int, line.split()[1:])
        assert request == token and (owner, zone) == (1, 4)
        card, = [row for row in entries(view) if row[:3] == [owner, zone, slot]]
        assert card[4] == candidates[index][2] and card[3] not in choices
        choices[card[3]] = index
    assert set(choices) == {1, 4}
    return choices[position]


def session(worker, inputs, profile, frames, *, position=None, expected_error=''):
    with TemporaryDirectory() as temp:
        root = Path(temp)
        (root / 'profile').write_text(profile)
        (root / 'in1').write_text(''.join(f + '\n' for f in frames if f.split()[1] == '1'))
        commands = iter(f for f in frames if f.split()[1] == '0')
        argv = [worker, inputs/'cards.cdb', inputs/'scripts', root/'profile',
                root/'in1', root/'out1', root/'private']
        views = []
        labels = []
        view = None
        with subprocess.Popen(argv, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, text=True) as proc:
            try:
                for raw in proc.stdout:
                    line = raw.rstrip('\n')
                    views.append(line)
                    if line.startswith('view '):
                        view = line
                        labels = []
                    if line.startswith('target '):
                        labels.append(line)
                    if not line.startswith('prompt '):
                        continue
                    frame = next(commands, None)
                    if frame is None:
                        proc.stdin.close()
                        continue
                    assert frame.split()[:3] == line.split()[1:4], (frame, line)
                    if position is not None and line.split()[3] == '15':
                        index = choose_target(line, view, labels, position)
                        frame = f"{line.split()[1]} 0 15 bytes 01{index:02x}"
                    proc.stdin.write(frame + '\n')
                    proc.stdin.flush()
                assert next(commands, None) is None
                assert proc.wait(timeout=5) == (2 if expected_error else 0)
                assert proc.stderr.read().strip() == expected_error
            finally:
                proc.kill()
                proc.wait()
        views = [views, (root/'out1').read_text().splitlines()]
        if not expected_error:
            assert all(seat[-1] == 'win 0 1' for seat in views)
        saved = []
        for seat in range(2):
            saved.extend((root/f'private/seat{seat}.responses').read_text().splitlines())
        return dict(views=views, profile=profile, history=sorted(saved, key=lambda f: int(f.split()[0])),
                    raw_sha256=hashlib.sha256((root/'private/raw.hex').read_bytes()).hexdigest(),
                    stderr=expected_error, exit=proc.returncode)


def battle_cases(worker, inputs, fixture):
    record = fixture['battle']
    results = {}
    for order in ('original', 'reordered'):
        frames = record['history'].copy()
        if order == 'reordered':
            # Exchange just the two defender placements on turns 2 and 4.
            for old, new in [('10 1 18 bytes 010403', '10 1 18 bytes 010401'),
                             ('23 1 18 bytes 010401', '23 1 18 bytes 010403')]:
                frames[frames.index(old)] = new
        for pos, name in [(1, 'attack'), (4, 'defense')]:
            profile = record['profile'].replace('host-v1\n', 'host-v1.2\n')
            result = session(worker, inputs, profile, frames, position=pos)
            for transcript in result['views']:
                damage = [line for line in transcript if line.startswith('event 91')]
                assert damage == (['event 91 1 400'] if pos == 1 else []) + ['event 91 1 800']
                survivor, = [c for c in entries(transcript[-2]) if c[:2] == [1, 4]]
                assert survivor[3] == (4 if pos == 1 else 1) and survivor[4] == 15303296
            assert not any(x.startswith('target ') for x in result['views'][1])
            assert session(worker, inputs, profile, result['history']) == result
            results[f'T-FND-12-TARGET-{order}-{name}'] = result
    for name in ('attack', 'defense'):
        a, b = [results[f'T-FND-12-TARGET-{order}-{name}'] for order in ('original', 'reordered')]
        assert a['history'][32] != b['history'][32]
    a, b = [results[f'T-FND-12-TARGET-original-{name}'] for name in ('attack', 'defense')]
    assert a['history'][:32] == b['history'][:32] and a['history'][32] != b['history'][32]

    # Send a structurally valid out-of-range index, then choose the defense target.
    frames = b['history'][:32] + ['33 0 15 bytes 01ff']
    for frame in b['history'][32:]:
        token, rest = frame.split(' ', 1)
        frames.append(f'{int(token)+1} {rest}')
    retry = session(worker, inputs, b['profile'], frames)
    assert 'rejected 33' in retry['views'][0]
    before, after = [[line.split()[2:] for line in retry['views'][0] if line.startswith(f'target {t} ')]
                     for t in (33, 34)]
    assert before == after and len(before) == 2
    assert retry['views'][0][-2:] == b['views'][0][-2:]
    assert session(worker, inputs, b['profile'], retry['history']) == retry
    results['T-FND-12-TARGET-retry'] = retry
    legacy = session(worker, inputs, record['profile'], record['history'])
    assert all(not line.startswith('target ') for seat in legacy['views'] for line in seat)
    assert legacy['raw_sha256'] == a['raw_sha256']
    results['T-FND-12-TARGET-legacy'] = legacy
    return results


def privacy_cases(worker, inputs, fixture):
    concealed = fixture['concealed']
    profile = concealed['profile'].replace('host-v1\n', 'host-v1.2\n')
    cases = {}
    for name, start in [('original', profile), ('defender', profile.replace('15303296', '91152256')),
                        ('attacker-hand', profile.replace('19523799', '15303296'))]:
        run = session(worker, inputs, start, concealed['history'], expected_error='worker-error INPUT')
        left, right = run['views']
        assert left[-2:] == ['target 22 0 1 4 3', 'prompt 22 0 15 1 1 1 0 [0,0,0,0]']
        assert [1, 4, 3, 8, 0, 0] in entries(left[-3])
        assert all(not line.startswith('target ') for line in right)
        cases[name] = run
    for case, seat in [('defender', 0), ('attacker-hand', 1)]:
        assert cases['original']['views'][seat] == cases[case]['views'][seat]
        assert cases['original']['views'][1-seat] != cases[case]['views'][1-seat]
        assert cases['original']['raw_sha256'] != cases[case]['raw_sha256']
    return {'T-FND-12-TARGET-privacy': cases}


def tribute_regression(worker, inputs, archive):
    original = next(case['record'] for case in archive if case['test'] == 'T-FND-03-RETRY')
    profile = original['profile'].replace('host-v1\n', 'host-v1.2\n').replace('91152256', '15303296')
    run = session(worker, inputs, profile, original['history'])
    left = run['views'][0]
    assert 'prompt 22 0 20 2 2 1 0 [0,0,15303296,0] [0,1,15303296,0]' in left
    assert 'rejected 22' in left and '23 0 20 bytes 020001' in run['history']
    assert sum(c[1] == 16 and c[4] == 15303296 for c in entries(left[-2])) == 2
    for token in (22, 23):
        assert [line for line in left if line.startswith(f'target {token} ')] == [
            f'target {token} 0 0 4 0', f'target {token} 1 0 4 1']
    assert not any(line.startswith('target ') for line in run['views'][1])
    assert session(worker, inputs, profile, run['history']) == run
    return {'T-FND-12-TARGET-tribute-regression': run}


def token_cases(worker, inputs, archive):
    error = 'worker-error CONFIG generated token in initial deck\n'
    counts = {}
    with TemporaryDirectory() as temp:
        root = Path(temp)
        (root/'in1').touch()
        for version in ('host-v1', 'host-v1.2'):
            for seat in (0, 1):
                for zone in ('main', 'extra'):
                    for code in SHEEP:
                        lines = [version, '327680', '9 8 7 6 5 4 3 2', '8000 2 0',
                                 '3 91152256 19523799 75953262', '0', '800 0 0', '1 75953262', '0']
                        row = 4 + seat * 3
                        if zone == 'extra':
                            lines[row+1] = f'1 {code}'
                        else:
                            cards = lines[row].split()
                            cards[1] = str(code)
                            lines[row] = ' '.join(cards)
                        (root/'profile').write_text('\n'.join(lines)+'\n')
                        for repetition in range(3):
                            # Both public and diagnostic-enabled worker entry points.
                            args = [worker, inputs/'cards.cdb', inputs/'scripts', root/'profile',
                                    root/'in1', root/'out1']
                            if repetition != 1:
                                args.append(root/'private')
                            proc = subprocess.run(args, input='', capture_output=True, text=True, timeout=5)
                            assert (proc.returncode, proc.stdout, proc.stderr) == (2, '', error)
                            assert (root/'out1').read_bytes() == b'' and not (root/'private').exists()
                        counts[f'{version}/{seat}/{zone}/{code}'] = 3

    original = next(case['record'] for case in archive if case['test'] == 'T-FND-14')
    profile = original['profile'].replace('host-v1\n', 'host-v1.2\n')
    goat = session(worker, inputs, profile, original['history'])
    assert goat['raw_sha256'] == original['raw_sha256']
    for seat in goat['views']:
        tokens = [c for c in entries(seat[-2]) if c[4] in SHEEP]
        assert sorted(c[4] for c in tokens) == list(SHEEP) and len({c[2] for c in tokens}) == 4
        assert all((c[0], c[1], c[3], c[5]) == (0, 4, 4, 0) for c in tokens)
    assert session(worker, inputs, profile, goat['history']) == goat
    return {'T-FND-14-PROFILE': dict(repetitions=counts, exit=2, stderr=error.strip()),
            'T-FND-14-GENERATED': goat}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('worker', type=Path)
    parser.add_argument('inputs', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    versions = subprocess.check_output([args.worker, '--interface-versions'], text=True)
    assert versions.strip() == 'native-worker/1.1 native-worker/1.2'
    fixtures = json.loads((HERE/'battle-targets.json').read_text())
    results = battle_cases(args.worker, args.inputs, fixtures)
    results.update(privacy_cases(args.worker, args.inputs, fixtures))
    archive = json.loads((HERE.parent/'results-1.3a/release.json').read_text())['results']
    results.update(tribute_regression(args.worker, args.inputs, archive))
    results.update(token_cases(args.worker, args.inputs, archive))
    args.output.write_text(json.dumps(results, indent=2)+'\n')
    print(f'{len(results)} corrective groups passed, including 96 rejected profiles')


if __name__ == '__main__':
    main()
