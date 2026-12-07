"""Independent state and input-provenance checks on the newly reproduced results."""
import json
import hashlib
from pathlib import Path
import re
import sqlite3

def cards(line):
    return [tuple(map(int,field.split(','))) for field in re.findall(r'\[([0-9,]+)\]',line)]

outcome=json.loads(Path('build/foundational.json').read_text())
results={r['test']:r['record'] for r in outcome['results']}
r=15303296
# seat, zone, code, position where rules supply a position
expected={
  '01': [(0,4,r,1)], '02': [(0,4,70781052,1),(0,16,r,None)],
  '03': [(0,4,89631139,1),(0,16,r,None),(0,16,91152256,None)],
  '04': [(0,4,54652250,1),(1,16,r,None)],
  '05': [(0,4,70781052,1),(0,4,r,1)],'06': [(0,4,70095154,1),(1,4,r,1)],
  '07': [(0,2,91152256,None)], '08': [(0,2,91152256,None),(0,2,89631139,None)],
  '09': [(1,16,r,None)], '10': [(1,32,r,5)],
  '11': [(1,2,r,None)], '12': [(1,4,70781052,1),(0,16,r,None)],
  '13': [(0,4,r,4)], '14': [(0,4,c,4) for c in range(73915052,73915056)],
}
for key,rows in expected.items():
    record=results['T-FND-'+key]
    for viewer,stream in enumerate(record['views']):
        assert stream[-1]=='win 0 1'
        view=cards(stream[-2])
        for seat,zone,code,pos in rows:
            if zone==2 and seat!=viewer:
                assert all(c!=code for s,z,_,_,c,_ in view if s==seat and z==zone)
            else:
                assert any((s,z,c)==(seat,zone,code) and (pos is None or p==pos)
                           for s,z,_,p,c,_ in view),(key,viewer,view)
        if key=='12':
            assert 'lp=6500' in stream[-2]
        if key=='14':
            tokens=[(_,c,attack) for s,z,_,p,c,attack in view if s==0 and z==4]
            assert len(tokens)==4 and len({slot for slot,_,_ in tokens})==4
            assert all(slot<5 and attack==0 for slot,_,attack in tokens)
    print('FND-'+key, 'two-seat terminal checkpoint agrees',flush=True)

def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

p=Path('build/inputs')
db=sqlite3.connect('file:build/inputs/cards.cdb?mode=ro',uri=True)
assert db.execute('pragma quick_check').fetchone()==('ok',)
reported=json.loads(Path('qualification/results-1.3a/compatibility.json').read_text())
used=set()
for record in results.values():
    profile=record['profile'].splitlines()
    used.update(map(int,profile[4].split()[1:]))
    used.update(map(int,profile[7].split()[1:]))
assert used|set(range(73915052,73915056))=={c['code'] for c in reported['cards']}
assert sha(p/'cards.cdb')==reported['catalog_sha256']
for name,h in reported['helpers'].items():
    assert sha(p/'scripts'/name)==h
for c in reported['cards']:
    row=db.execute('select name,desc,alias,type,level,atk,def from texts join datas using(id) where id=?',(c['code'],)).fetchone()
    assert row[0]==c['catalog_name']
    assert hashlib.sha256(row[1].encode()).hexdigest()==c['text_sha256']
    assert row[2:]==tuple(c[k] for k in ('alias','type','level','atk','defense'))
    if c['script_sha256']:
        assert sha(p/'scripts'/f"c{c['code']}.lua")==c['script_sha256']
    print(c['code'],row[0],row[1].replace('\r','').replace('\n',' '),flush=True)
print('22 catalog rows, text hashes, 13 script hashes and 3 helper hashes verified')
