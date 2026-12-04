"""Real-card external-controller qualification; no engine rules implemented here.
Controllers see one seat's projection. The trusted test supervisor checks both transcripts.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import queue
import re
import subprocess
import tempfile
import threading
from wire import inspect, verify

GARGOYLE, SKULL, BLUE, BUG = 15303296, 70781052, 89631139, 54652250
REBORN, CYBER, ROTA, POT = 83764718, 70095154, 32807846, 55144522
RAIGEKI, SOUL, COMPULSORY, GOAT = 12580477, 5758500, 94192409, 73915051
FOOLISH, SHINING, HARDENED = 81439173, 53347303, 68473226
WARRIOR, OOKAZI, DARK = 91152256, 19523799, 46986414

def fixture(name, hand, actions, opponent=(), enemy=(), tail=(DARK, BLUE)):
    return dict(name=name, hands=[list(hand)+[OOKAZI], list(opponent)], tail=list(tail),
                actions=[list(actions), list(enemy)])

# (absolute turn, idle group, card). All field/graveyard setup is obtained by real actions.
FIXTURES = [
    fixture('FND-01',[GARGOYLE,WARRIOR],[(1,0,GARGOYLE)]),
    fixture('FND-02',[GARGOYLE,SKULL],[(1,0,GARGOYLE),(3,0,SKULL)]),
    fixture('FND-03',[GARGOYLE,WARRIOR,BLUE],[(1,0,GARGOYLE),(3,0,WARRIOR),(5,0,BLUE)]),
    fixture('FND-04',[BUG],[(1,3,BUG),(3,2,BUG)],[GARGOYLE],[(2,0,GARGOYLE)]),
    fixture('FND-05',[GARGOYLE,SKULL,REBORN],[(1,0,GARGOYLE),(3,0,SKULL),(3,5,REBORN)]),
    fixture('FND-06',[CYBER,GARGOYLE],[(3,1,CYBER)],[GARGOYLE],[(2,0,GARGOYLE)]),
    fixture('FND-07',[ROTA],[(1,5,ROTA)],tail=[WARRIOR,BLUE,DARK]),
    fixture('FND-08',[POT],[(1,5,POT)],tail=[WARRIOR,BLUE,DARK]),
    fixture('FND-09',[RAIGEKI],[(3,5,RAIGEKI)],[GARGOYLE],[(2,0,GARGOYLE)]),
    fixture('FND-10',[RAIGEKI,SOUL],[(3,5,RAIGEKI),(3,5,SOUL)],[GARGOYLE],[(2,0,GARGOYLE)]),
    fixture('FND-11',[COMPULSORY],[(1,4,COMPULSORY),(3,5,COMPULSORY)],[GARGOYLE],[(2,0,GARGOYLE)]),
    fixture('FND-12',[GARGOYLE],[(1,0,GARGOYLE)],[GARGOYLE,SKULL],[(2,0,GARGOYLE),(4,0,SKULL)]),
    fixture('FND-13',[GARGOYLE],[(1,0,GARGOYLE),(3,2,GARGOYLE)]),
    fixture('FND-14',[GOAT,GARGOYLE,SKULL],[(1,5,GOAT)]),
]

NEGATIVES = [
    fixture('FND-05-N',[FOOLISH,REBORN],[(1,5,FOOLISH)],tail=[SHINING,DARK]),
    fixture('FND-06-N',[CYBER,GARGOYLE],[(1,0,GARGOYLE)],[GARGOYLE],[(2,0,GARGOYLE)]),
    fixture('FND-07-N',[ROTA],[]),
    fixture('FND-08-N',[POT],[],tail=[DARK]),
    fixture('FND-09-N',[RAIGEKI],[(7,5,RAIGEKI)],[HARDENED,GARGOYLE,BLUE],[(2,0,HARDENED),(4,0,GARGOYLE),(6,0,BLUE)]),
    fixture('FND-11-N',[COMPULSORY],[(1,4,COMPULSORY),(3,5,COMPULSORY)],
            [GARGOYLE,COMPULSORY],[(2,0,GARGOYLE),(2,4,COMPULSORY)]),
    fixture('FND-14-N',[GOAT,GARGOYLE,WARRIOR],[(1,0,GARGOYLE),(3,0,WARRIOR)]),
]
for spec in NEGATIVES:
    spec['wait_until']={'FND-06-N':3,'FND-14-N':5}.get(spec['name'],1)

def entries(line):
    return [list(map(int,x.split(','))) for x in re.findall(r'\[([^]]+)\]',line)]

def digest(value):
    return hashlib.sha256(value if isinstance(value,bytes) else json.dumps(value,sort_keys=True).encode()).hexdigest()

class Controller:
    def __init__(self, spec, seat, alternate=False, invalid=False):
        self.spec, self.seat = spec, seat
        self.todo = list(spec['actions'][seat])
        self.turn = 0
        self.views = []
        self.last = []
        self.checks = []
        self.alternate, self.invalid = alternate, invalid
        self.attacked = False
        self.countered = False
        self.retried = False

    def observe(self,line):
        self.views.append(line)
        if line.startswith('event 40 '): self.turn += 1
        if line.startswith('view '): self.last = entries(line)

    def answer(self,line):
        token,seat,kind,minimum,maximum,cancel,value = map(int,line.split()[1:8])
        assert seat == self.seat
        choices=entries(line)
        name=self.spec['name']
        available={(g,c) for g,i,c,f in choices}
        if kind == 11:
            if seat==0:
                if name=='FND-02' and self.turn==1: assert (0,SKULL) not in available
                if name=='FND-03' and self.turn<5: assert (0,BLUE) not in available
                if name=='FND-05' and self.turn==1: assert (5,REBORN) not in available
                if name=='FND-06' and self.turn==1: assert (1,CYBER) not in available
                if name in ('FND-09','FND-10') and self.turn==1: assert (5,RAIGEKI) not in available
                if name=='FND-10' and self.turn==1: assert (5,SOUL) not in available
            if self.todo and self.todo[0][0] <= self.turn:
                turn,group,code=self.todo[0]
                found=[i for g,i,c,f in choices if (g,c)==(group,code)]
                assert found, (name,self.turn,self.todo,line,self.last)
                self.todo.pop(0)
                return f'int {(found[0]<<16)|group}'
            if name=='FND-04' and self.turn==1 and not self.todo:
                assert (2,BUG) not in available
            if name=='FND-04' and self.turn==1 and self.todo and self.todo[0][0]==3:
                assert (2,BUG) not in available
            if self.todo or seat==1 or self.turn < self.spec.get('wait_until',1): return 'int 7'
            if name=='FND-12':
                if self.turn<5: return 'int 7'
                if not self.attacked: return 'int 6'
            self.verify(available)
            return next(f'int {(i<<16)|5}' for g,i,c,f in choices if (g,c)==(5,OOKAZI))
        if kind==10:
            if not self.attacked:
                self.attacked=True
                return 'int 1'
            return 'int 2'
        if kind==16:
            if (name=='FND-11-N' and seat==1 and self.turn==3 and not self.countered
                    and any(c[0]==0 and c[1]==8 and c[4]==COMPULSORY and c[3]&5 for c in self.last)):
                found=[i for g,i,c,f in choices if c==COMPULSORY]
                if found:
                    self.countered=True
                    return f'int {found[0]}'
            return 'int 0' if minimum else 'int -1'
        if kind in (12,13): return 'int 1'
        if kind==18:
            slots=range(4,-1,-1) if self.alternate else range(5)
            for zone,shift in [(4,0),(8,8)]:
                for slot in slots:
                    if not value & (1<<(slot+shift)): return f'bytes {seat:02x}{zone:02x}{slot:02x}'
        if kind==19: return f'int {maximum & -maximum}'
        if kind in (15,20):
            if self.invalid and not self.retried:
                self.retried=True
                return 'bytes 020000' if kind==20 else 'bytes 01ff'
            count=max(minimum,1)
            # Bug must destroy the opponent; revival chooses the released Gargoyle;
            # Soul Release selects the destroyed monster instead of the resolved spell.
            wanted=GARGOYLE if name in ('FND-04','FND-05','FND-10','FND-11','FND-11-N','FND-12') else None
            indices=[i for g,i,c,f in choices if c==wanted] if wanted else []
            if name=='FND-05-N': indices=[i for g,i,c,f in choices if c==SHINING]
            if not indices: indices=[i for g,i,c,f in choices][:count]
            return 'bytes '+bytes([len(indices)]+indices).hex()
        raise AssertionError(line)

    def verify(self,available):
        # Called only after scripted actions resolve, before the terminal Ookazi.
        cards=self.last
        def has(code,zone,owner=0,pos=None):
            return any(c[0]==owner and c[1]==zone and c[4]==code and (pos is None or c[3]==pos) for c in cards)
        name=self.spec['name']
        if name=='FND-01': assert has(GARGOYLE,4) and (0,WARRIOR) not in available
        if name=='FND-02': assert has(SKULL,4) and has(GARGOYLE,16) and not has(GARGOYLE,4)
        if name=='FND-03': assert has(BLUE,4) and has(GARGOYLE,16) and has(WARRIOR,16)
        if name=='FND-04': assert has(BUG,4,pos=1) and has(GARGOYLE,16,1) and not has(GARGOYLE,4,1)
        if name=='FND-05': assert has(SKULL,4) and has(GARGOYLE,4) and not has(GARGOYLE,16)
        if name=='FND-06': assert has(CYBER,4) and (1,CYBER) not in available
        if name=='FND-07': assert has(WARRIOR,2) and not has(BLUE,2)
        if name=='FND-08':
            assert has(WARRIOR,2) and has(BLUE,2)
            assert len([c for c in cards if c[0]==0 and c[1]==2])==3
        if name=='FND-09': assert has(GARGOYLE,16,1) and not has(GARGOYLE,4,1)
        if name=='FND-10': assert has(GARGOYLE,32,1) and not has(GARGOYLE,16,1)
        if name=='FND-11': assert not has(GARGOYLE,4,1) and not has(GARGOYLE,16,1)
        if name=='FND-12':
            assert has(GARGOYLE,16) and has(SKULL,4,1)
            assert any('lp=6500 ' in x for x in self.views)
        if name=='FND-13': assert has(GARGOYLE,4,pos=4) and (2,GARGOYLE) not in available
        if name=='FND-14':
            assert len([c for c in cards if c[1]==4 and c[3]==4 and c[4] in range(73915052,73915056)])==4, cards
            assert (0,GARGOYLE) not in available and (0,SKULL) not in available
        if name=='FND-05-N': assert has(SHINING,16) and (5,REBORN) not in available
        if name=='FND-06-N': assert has(CYBER,2) and has(GARGOYLE,4) and (1,CYBER) not in available
        if name=='FND-07-N': assert has(ROTA,2) and (5,ROTA) not in available
        if name=='FND-08-N': assert has(POT,2) and (5,POT) not in available
        if name=='FND-09-N': assert has(BLUE,4,1) and has(HARDENED,16,1) and has(GARGOYLE,16,1)
        if name=='FND-11-N': assert not has(GARGOYLE,4,1) and not has(GARGOYLE,16,1)
        if name=='FND-14-N': assert has(GARGOYLE,4) and has(WARRIOR,4) and has(GOAT,2) and (5,GOAT) not in available
        self.checks.append('resolved checkpoint and applicable negative offers')

def run(exe,inputs,spec,history=None,alternate=False,invalid=False,prefix=()):
    with tempfile.TemporaryDirectory() as temp:
        root=Path(temp)
        profile='host-v1\n327680\n1 2 3 4 5 6 7 8\n'
        for seat in (0,1):
            hand=spec['hands'][seat]
            deck=hand+(spec['tail'] if seat==0 else [DARK,BLUE])
            profile+=f'{8000 if seat==0 else 800} {len(hand)} 0\n{len(deck)} '+ ' '.join(map(str,deck))+'\n0\n'
        (root/'profile').write_text(profile)
        r1,w1=os.pipe();r2,w2=os.pipe()
        proc=subprocess.Popen([exe,inputs/'cards.cdb',inputs/'scripts',root/'profile',
                               f'/proc/self/fd/{r1}',f'/proc/self/fd/{w2}',root/'private'],
                              pass_fds=(r1,w2),stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
        os.close(r1);os.close(w2)
        channels=[proc.stdin,os.fdopen(w1,'w')]
        inbox=queue.Queue()
        def pump(stream,seat):
            with stream:
                for line in stream: inbox.put((seat,line.rstrip()))
            inbox.put((seat,None))
        threads=[]
        for seat,stream in enumerate([proc.stdout,os.fdopen(r2)]):
            t=threading.Thread(target=pump,args=(stream,seat));t.start();threads.append(t)
        controllers=[Controller(spec,s,alternate,invalid) for s in (0,1)]
        answers=[];closed=0
        try:
            while closed<2:
                seat,line=inbox.get(timeout=10)
                if line is None: closed+=1;continue
                controller=controllers[seat];controller.observe(line)
                if line.startswith('prompt '):
                    assert len(answers)<150, 'unexpected decision loop'
                    if history is not None and len(answers)<len(history):
                        answer=history[len(answers)]
                        assert answer.split()[:3]==line.split()[1:4]
                    else:
                        answer=' '.join(line.split()[1:4])+' '+controller.answer(line)
                        if len(answers)<len(prefix):
                            answer=prefix[len(answers)]
                            assert answer.split()[:3]==line.split()[1:4]
                    answers.append(answer);channels[seat].write(answer+'\n');channels[seat].flush()
            status=proc.wait(timeout=5);error=proc.stderr.read()
            views=[c.views for c in controllers]
            if status!=0:
                raise AssertionError((spec['name'],status,error,answers,views,(root/'private/raw.hex').read_text()))
            assert all(v[-1]=='win 0 1' for v in views),(spec['name'],views)
            if history is None: assert controllers[0].checks
            raw=(root/'private/raw.hex').read_bytes()
            events=inspect(raw)
            coverage=verify(spec['name'],events)
            # Unrevealed tail card is never published to either seat.
            assert all(str(DARK) not in line for seat,v in enumerate(views) for line in v
                       if not (spec['name']=='FND-05-N' and seat==0 and line.startswith('prompt ')))
            if spec['name']=='FND-07':
                reveal=views[1].index(f'reveal {WARRIOR}')
                assert all(str(WARRIOR) not in line for line in views[1][:reveal])
                assert any(f',{WARRIOR},' in line for line in views[0] if line.startswith('prompt '))
            if spec['name'] in ('FND-11','FND-11-N'):
                assert any(c[1]==2 and c[4]==GARGOYLE for line in views[1] if line.startswith('view ') for c in entries(line))
            if spec['name']=='FND-04':
                assert any(c[1]==4 and c[3]==8 and c[4]==0 for line in views[1] if line.startswith('view ') for c in entries(line))
            if spec['name']=='FND-08':
                assert all(str(code) not in line for code in (WARRIOR,BLUE) for line in views[1])
            if spec['name']=='FND-07':
                assert all(str(BLUE) not in line for v in views for line in v)
            if invalid: assert any(line.startswith('rejected ') for v in views for line in v)
            return dict(profile=profile,history=answers,views=views,raw_sha256=digest(raw),
                        trace_sha256=digest(views),message_counts=coverage,privileged_raw_hex=raw.decode(),status=status)
        finally:
            proc.kill();proc.wait()
            for ch in channels: ch.close()
            for t in threads:t.join(timeout=2)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('worker',type=Path);ap.add_argument('inputs',type=Path)
    ap.add_argument('--output',type=Path,default=Path('build/foundational.json'));ap.add_argument('--only')
    args=ap.parse_args();results=[]
    assert subprocess.check_output([args.worker,"--interface-version"],text=True).strip()=="native-worker/1.1"
    for spec in FIXTURES+NEGATIVES:
        if args.only and spec['name']!=args.only: continue
        record=run(args.worker,args.inputs,spec)
        replay=run(args.worker,args.inputs,spec,record['history'])
        assert record==replay
        results.append(dict(requirement=spec['name'],test='T-'+spec['name'],result='PASS',expected={'terminal':[0,1],'checkpoint':'Controller.verify and wire.verify','fresh_process_replay':'identical'},actual={'terminal':[0,1],'checkpoint_assertions':'passed','fresh_process_replay':'identical'},record=record))
        print(spec['name'],'record/replay passed',flush=True)
    if not args.only:
        for name in ('FND-03','FND-10','FND-12'):
            spec=next(s for s in FIXTURES if s['name']==name)
            record=run(args.worker,args.inputs,spec,invalid=True)
            assert record==run(args.worker,args.inputs,spec,record['history'],invalid=True)
            results.append(dict(requirement=name,test='T-'+name+'-RETRY',result='PASS',expected={'terminal':[0,1],'checkpoint':'Controller.verify and wire.verify','fresh_process_replay':'identical'},actual={'terminal':[0,1],'checkpoint_assertions':'passed','fresh_process_replay':'identical'},record=record))
        # Same first action and prompt association, different legal placement at token two.
        spec=FIXTURES[0]
        baseline=results[0]['record']
        branch=run(args.worker,args.inputs,spec,alternate=True,prefix=baseline['history'][:1])
        assert baseline['history'][:1]==branch['history'][:1]
        assert baseline['history'][1]!=branch['history'][1]
        assert baseline['trace_sha256']!=branch['trace_sha256']
        assert branch==run(args.worker,args.inputs,spec,branch['history'])
        results.append(dict(requirement='FND-01',test='T-FND-01-BRANCH',result='PASS',expected={'shared_prefix':1,'different_placement':True,'fresh_process_replay':'identical'},actual={'shared_prefix':1,'different_placement':True,'fresh_process_replay':'identical'},record=branch))
    args.output.parent.mkdir(parents=True,exist_ok=True)
    args.output.write_text(json.dumps(dict(schema=1,results=results),indent=2)+'\n')
if __name__=='__main__':main()
