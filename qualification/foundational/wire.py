"""Independent test-only framing of privileged captured OCGCore batches.
Layout references: pinned common.h, playerop.cpp, operations.cpp and processor.cpp.
This is an evidence oracle, never a player interface or game-rules implementation.
"""
import collections
import struct


def inspect(raw):
    events=[]
    fixed={1:0,2:6,5:2,12:13,13:5,18:6,19:6,32:1,40:1,41:2,
           50:16,53:9,54:8,60:8,61:0,62:8,63:0,64:8,65:0,
           70:16,71:1,72:1,73:1,74:0,91:5,93:8,110:8,111:26,112:0,113:0,114:0,160:9}
    for line in raw.decode().splitlines():
        data=bytes.fromhex(line);off=0
        while off<len(data):
            start=off;kind=data[off];off+=1
            if kind in fixed:off+=fixed[kind]
            elif kind in (15,20):off+=5+8*data[off+4]
            elif kind==16:off+=11+14*data[off+1]
            elif kind==31:off+=3+7*data[off+2]
            elif kind in (33,90):off+=2+4*data[off+1]
            elif kind==83:off+=1+4*data[off]
            elif kind in (10,11):
                off+=1
                for group in range(2 if kind==10 else 6):
                    count=data[off];off+=1
                    width=(11 if group==0 else 8) if kind==10 else (11 if group==5 else 7)
                    off+=count*width
                off+=2 if kind==10 else 3
            else:raise AssertionError(('unhandled reference decoder ID',kind,start,line))
            assert off<=len(data),(kind,line)
            body=data[start+1:off]
            event={'kind':kind,'hex':data[start:off].hex()}
            if kind==50:
                code,source,dest,reason=struct.unpack('<IIII',body)
                event.update(code=code,source=list(source.to_bytes(4,'little')),destination=list(dest.to_bytes(4,'little')),reason=reason)
            if kind==111:
                event.update(attacker=list(body[:4]),attacker_atk=int.from_bytes(body[4:8],'little'),
                             attacker_def=int.from_bytes(body[8:12],'little'),attacker_destroyed=body[12],
                             defender=list(body[13:17]),defender_atk=int.from_bytes(body[17:21],'little'),
                             defender_def=int.from_bytes(body[21:25],'little'),defender_destroyed=body[25])
            events.append(event)
    return events


def verify(name,events):
    def moved(code,source,dest,reason=0):
        return any(e['kind']==50 and e['code']==code and e['source'][1]==source and
                   e['destination'][1]==dest and e['reason']&reason==reason for e in events)
    # Pinned REASON_DESTROY=1, RELEASE=2, EFFECT=0x40, BATTLE=0x20.
    if name in ('FND-02','FND-03','FND-05'):
        assert moved(15303296,4,16,2)
    if name=='FND-03':assert moved(91152256,4,16,2)
    if name=='FND-05':assert moved(15303296,16,4,0x800)
    if name=='FND-07':assert moved(91152256,1,2,0x40)
    if name in ('FND-04','FND-09','FND-10'):assert moved(15303296,4,16,0x41)
    if name=='FND-10':assert moved(15303296,16,32,0x40)
    if name in ('FND-11','FND-11-N'):assert moved(15303296,4,2,0x40)
    if name=='FND-11-N':
        assert any(e['kind']==71 and e['hex']=='4702' for e in events)
        assert sum(e['kind']==50 and e['code']==15303296 and e['source'][1]==4 and e['destination'][1]==2 for e in events)==1
    if name=='FND-12':
        assert moved(15303296,4,16,0x21)
        battle=next(e for e in events if e['kind']==111)
        assert [battle[x] for x in ('attacker_atk','attacker_def','defender_atk','defender_def','attacker_destroyed','defender_destroyed')]==[1000,500,2500,1200,1,0]
    return dict(sorted(collections.Counter(e['kind'] for e in events).items()))
