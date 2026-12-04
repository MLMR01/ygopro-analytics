"""Summarize existing execution artifacts; never substitute source checks for runtime tests."""
import hashlib
import json
from pathlib import Path
import platform
import re
import sqlite3
import subprocess
import sys
from run import FIXTURES, NEGATIVES, GOAT

root=Path(sys.argv[1] if len(sys.argv)>1 else 'qualification/results-1.3a')
root.mkdir(parents=True,exist_ok=True)
inputs=Path('build/inputs')
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def command(*args):return subprocess.check_output(args,text=True).strip()
source_paths=[Path('Makefile'),Path('upstream.lock')]
for folder in ('native','tests','qualification/foundational'):
    source_paths.extend(p for p in Path(folder).rglob('*') if p.suffix in ('.cpp','.h','.py','.sh'))
manifest={'classification':'executed environment and source/input identity; not additional gameplay coverage',
          'platform':platform.platform(),'compiler':command('g++','--version'),
          'python_test_runner':platform.python_version(),'base_commit':command('git','rev-parse','HEAD'),
          'pins':dict(line.split('=',1) for line in Path('upstream.lock').read_text().splitlines()),
          'core_tree':command('git','-C',str(inputs/'core'),'status','--porcelain','--untracked-files=all'),
          'scripts_tree':command('git','-C',str(inputs/'scripts'),'status','--porcelain','--untracked-files=all'),
          'sources':{str(p):sha(p) for p in sorted(source_paths)},
          'artifacts':{p:sha(p) for p in ('build/duel-worker','build/libocgcore.so','build/inputs/cards.cdb')},
          'rulebook':{'url':'https://www.yugioh-card.com/en/downloads/rulebook/SD_RuleBook_EN_10.pdf',
                      'sha256':'82be14641b2b7940467034a5b14b0d4037835831866537738d34fd9df5a0f444',
                      'scope':'Only foundational rules; Master Rule 2020 remains the engine profile. No Extra Deck claims.'}}
assert manifest['core_tree']==manifest['scripts_tree']==''
(root/'environment.json').write_text(json.dumps(manifest,indent=2)+'\n')
codes=sorted({c for s in FIXTURES+NEGATIVES for hand in s['hands']+[s['tail']] for c in hand}|set(range(GOAT+1,GOAT+5)))
db=sqlite3.connect(f'file:{inputs / "cards.cdb"}?mode=ro',uri=True)
assert db.execute('pragma quick_check').fetchone()[0]=='ok'
cards=[]
for code in codes:
    row=db.execute('select d.id,d.alias,d.type,d.level,d.atk,d.def,t.name,t.desc from datas d join texts t on t.id=d.id where d.id=?',(code,)).fetchone()
    assert row,code
    _,alias,kind,level,atk,defense,name,desc=row
    script=inputs/'scripts'/f'c{code}.lua'
    needs_script=not kind&0x10 or kind&0x1000000
    if needs_script:assert script.is_file(),code
    cards.append(dict(code=code,catalog_name=name,alias=alias,type=kind,level=level,atk=atk,defense=defense,
                      text_sha256=hashlib.sha256(desc.encode()).hexdigest(),
                      script_sha256=sha(script) if needs_script else None,
                      script_requirement='required' if needs_script else 'normal/token exemption',
                      fixtures=[s['name'] for s in FIXTURES+NEGATIVES if code in sum(s['hands'],[])+s['tail'] or
                                (code in range(GOAT+1,GOAT+5) and GOAT in sum(s['hands'],[]))]))
(root/'compatibility.json').write_text(json.dumps({'catalog_sha256':sha(inputs/'cards.cdb'),
    'helpers':{name:sha(inputs/'scripts'/name) for name in ('constant.lua','utility.lua','procedure.lua')},
    'cards':cards},indent=2,ensure_ascii=False)+'\n')
release=json.loads(Path('build/foundational.json').read_text())
(root/'release.json').write_text(json.dumps(release,indent=2)+'\n')
sanitized=json.loads(Path('build/sanitize/foundational.json').read_text())
assert release==sanitized,'instrumented and release fixtures differ'
(root/'sanitized-equivalence.json').write_text(json.dumps({'result':'PASS','fixture_count':len(release['results']),
    'release_sha256':sha('build/foundational.json'),'sanitized_sha256':sha('build/sanitize/foundational.json'),
    'worker_sha256':sha('build/sanitize/duel-worker'),'core_sha256':sha('build/sanitize/libocgcore.so'),
    'scope':'Entire normalized result equality including histories, per-seat projections and raw engine batch digests'},indent=2)+'\n')
observed={int(k) for result in release['results'] for k in result['record']['message_counts']}
definitions=dict(re.findall(r'^#define (MSG_\w+)\s+(\d+)',(inputs/'core/common.h').read_text(),re.M))
handled=set(re.findall(r'case (MSG_\w+):',Path('native/protocol.cpp').read_text()))
(root/'protocol-coverage.json').write_text(json.dumps({name:('runtime-observed-in-A' if int(value) in observed else
    'implemented-not-observed-in-A' if name in handled else 'unsupported-fail-closed') for name,value in definitions.items()},indent=2)+'\n')
print(f'evidence: {len(cards)} catalog rows, {len(observed)} observed message IDs, {len(release["results"])} matching release/sanitized fixtures')
