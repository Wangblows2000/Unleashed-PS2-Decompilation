#!/usr/bin/env python3
"""Data check for a skinned mesh-set cull (docs/VU1.md "Mesh-set cull", skinned route): every skinned mesh set of the given
.sno models: vertex-list flags, bone counts, 2-bone weights (pos.w, blend A * (1 - w) + B * w) inside [0, 1], packet
positions inside the mesh set sphere, bone reference words. Prints per-invocation totals (xargs splits: sum them).
usage: find assets/extracted/oneps2/unpacked -name "*.sno" -type f | xargs -d "\\n" python3 tests/asm_c/meshcull_skin.py
2026-12-20, full disc: 1,908 skinned sets (flags 0x11 737, 0x31 1,156, 0x12 10, 0x32 5), 798,227 vertices, 576,692
2-bone weights in [0.0011, 1.0], 0 outside [0, 1]; 0 positions outside their sphere.
Bone references (check (a)): the programs read bone rows at VU qword 0x180 + ref (dc_vu1_native.c: 2-bone 51e3322a
A = uv word 3, B = uv word 2; 1-bone 3c86d23c pos.w as an integer), func_00522E50 uploads nmtx bones at 0x180 + 4 i:
a reference is inside when it is a multiple of 4 below 4 * nmtx. Counted per vertex-list flags ("ref_bad <flags>"),
with nmtx > 28 (the upload would run past 0x1F0: "nmtx_over") and palette indices at or beyond the object's palette
size (NSOB word 13 = obj + 0x34: "mtxpal_outside_palette").
2026-12-20, full disc: 1,374,919 references (0x11 1,150,404, 0x31 220,626, 0x12 2,980, 0x32 909), 0 outside; nmtx 1..28;
0 palette indices outside."""
import struct, sys, collections, math
B=0x20; st=collections.Counter(); wmin=9e9; wmax=-9e9; refs=collections.Counter(); worst=[]
for path in sys.argv[1:]:
    try: b=open(path,'rb').read()
    except Exception: continue
    if b[:4]!=b'NSIF': continue
    ch={};p=0
    while p+8<=len(b):
        tag,n=b[p:p+4],struct.unpack_from('<I',b,p+4)[0]; ch.setdefault(tag,p+8)
        if tag==b'NEND':break
        p+=8+n
    if b'NSOB' not in ch: continue
    w=struct.unpack_from('<4f15I',b,struct.unpack_from('<I',b,ch[b'NSOB'])[0]+B)
    pvtx,nsub,psub=w[7],w[14],w[15]
    for s in range(nsub):
        ty,n,pm,_,_=struct.unpack_from('<5I',b,psub+B+20*s)
        if not ty&0x200: continue
        for i in range(n):
            cx,cy,cz,rad=struct.unpack_from('<4f',b,pm+B+36*i)
            vl=struct.unpack_from('<i',b,pm+B+36*i+28)[0]
            t,vp=struct.unpack_from('<II',b,pvtx+B+8*vl)
            fl,qwc,pk,nm,mp=struct.unpack_from('<5I',b,vp+B)
            mpal=struct.unpack_from('<%dI'%nm,b,mp+B) if 0<nm<=64 else ()
            st['mtxpal_max']=max(st['mtxpal_max'],max(mpal) if mpal else 0); st['nmtx_max']=max(st['nmtx_max'],nm)
            if nm>28 or nm<1: st['nmtx_over']+=1
            if mpal and max(mpal)>=w[13]: st['mtxpal_outside_palette']+=1
            setbad=0
            st['sets']+=1; st['flags %x type %x'%(fl,t)]+=1; st['nmtx %d'%min(nm,9)]+=1
            data=b[pk+B:pk+B+16*qwc]; q=0
            while q+4<=len(data):
                c=struct.unpack_from('<I',data,q)[0]; q+=4
                cmd,num,imm=(c>>24)&0x7F,(c>>16)&0xFF,c&0xFFFF
                if cmd>=0x60:
                    vn,vl2=(cmd>>2)&3,cmd&3; nn=num or 256
                    sz=((nn*((32>>vl2)*(vn+1) if vl2!=3 else 16))+31)//32*4
                    if (cmd&0x6F)==0x6C and nn>=5 and (nn-2)%3==0:
                        nv=(nn-2)//3
                        for v in range(nv):
                            o=q+16*(2+3*v)
                            x,y,z,ww=struct.unpack_from('<4f',data,o)
                            wi=struct.unpack_from('<I',data,o+12)[0]
                            u=struct.unpack_from('<4I',data,o+32)
                            st['verts']+=1
                            rr=(u[3],u[2]) if (fl&0x70)==0x10 else (wi,)
                            for r in rr:
                                st['refs %x'%fl]+=1
                                if r&3 or r>=4*nm: st['ref_bad %x'%fl]+=1; setbad=1
                            d=math.dist((x,y,z),(cx,cy,cz))
                            if d>rad*1.001: st['pos_outside']+=1
                            if (fl&0x70)==0x10:
                                st['v2']+=1
                                if not (0.0<=ww<=1.0): st['w_out']+=1; worst.append((ww,path.split('/')[-1]))
                                wmin=min(wmin,ww); wmax=max(wmax,ww)
                            else:
                                st['v1']+=1; refs['1b posw %08x'%wi]+=1
                            refs['uv2 %x'%u[2]]+=1; refs['uv3 %x'%u[3]]+=1
                    q+=sz
                elif cmd==0x20: q+=4
                elif cmd in (0x30,0x31): q+=16
                elif cmd==0x4A: q+=8*(num or 256)
                elif cmd in (0x50,0x51): q=(q+15)&~15; q+=16*(imm or 65536)
            st['sets_ref_bad %x'%fl]+=setbad
for k in sorted(st): print(k,st[k])
print('w range',wmin,wmax)
print(refs.most_common(24))
print(sorted(worst)[:5], sorted(worst)[-5:])
