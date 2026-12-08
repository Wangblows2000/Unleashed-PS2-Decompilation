#!/usr/bin/env python3
"""MWCC (mwccps2, the matched game compiler) vs sh-elf-g++ (port decomp flags) on layout / type rules.
Compiles one probe TU with both compilers, reads the `probe` int array and initialised unions from each object, and
disassembles small conversion functions (MW: rabbitizer R5900; SH: sh-elf-objdump). Output: build-abi/mw_probe.txt
usage: ~/src/venv/bin/python tools/audit/mw_probe.py   (needs . ./env.sh for sh-elf-g++)"""
import os, sys, subprocess, tempfile, shutil, json, struct
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
REPO = os.path.dirname(os.path.dirname(PORT)); OUT = os.path.join(PORT, 'build-abi')
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(PORT, 'tools'))
import elfo

PROBE = r'''
enum E1 { E1a, E1b };
enum E2 { E2a = 200 };
enum E3 { E3a = -1, E3b = 1 };
enum E4 { E4a = 0x10000 };
enum E5 { E5a = 0x7FFF };
enum E6 { E6a = 0x8000 };
enum E7 { E7a = -129 };
struct SE { char c; E1 e; char d; };
struct BF1 { unsigned a:3; unsigned b:5; unsigned c:24; };
union UB1 { BF1 s; unsigned w; };
struct BF2 { unsigned char a:4; unsigned char b:4; };
struct BF3 { int a:4; char b; };
struct BF4 { unsigned a:30; unsigned b:4; };
struct BF5 { short a:4; int b:20; };
struct BF6 { char c; unsigned a:12; };
struct BF7 { unsigned a:4; unsigned :0; unsigned b:4; };
struct BF9 { unsigned short a:9; unsigned short b:9; };
union UB9 { BF9 s; unsigned w; };
struct BF10 { char c; unsigned a:20; };
union UB10 { BF10 s; unsigned w[2]; };
struct Emp {}; struct DE : Emp { int x; };
struct LD { char c; long double d; };
struct DD { char c; double d; };
struct LL { char c; long long d; };
struct DM { int a; int b; };
struct S8 { float x, y; };
struct VB { virtual void f(); int a; };
struct VD : VB { char c; };
extern "C" {
UB1 ub1 = { {1, 2, 3} };
UB9 ub9 = { {0x1FF, 0x101} };
UB10 ub10 = { {0x11, 0xABCDE} };
int DM::*pdm = &DM::b;
int DM::*pdm0 = 0;
int probe[] = {
 sizeof(E1), sizeof(E2), sizeof(E3), sizeof(E4), sizeof(E5), sizeof(E6), sizeof(E7), sizeof(SE), (int)&((SE*)0)->d,
 sizeof(BF1), sizeof(BF2), sizeof(BF3), (int)&((BF3*)0)->b, sizeof(BF4), sizeof(BF5), sizeof(BF6), sizeof(BF7), sizeof(BF9), sizeof(BF10),
 sizeof(Emp), sizeof(DE), 0, sizeof(long double), sizeof(LD), sizeof(DD), sizeof(LL),
 sizeof(bool), (char)0xFF < 0, sizeof(long), sizeof(int DM::*), sizeof(void (DM::*)()), 0, sizeof(short), sizeof(void*),
 sizeof(S8), sizeof(VD), sizeof(E1) * 0 + (E1)-1 < 0
};
}
struct BS { int a:3; int b:5; };
struct BU { unsigned a:3; };
extern "C" int rd_bf(BS *s) { return s->a; }
extern "C" int rd_bu(BU *s) { return s->a; }
extern "C" int f2i(float x) { return (int)x; }
extern "C" unsigned f2u(float x) { return (unsigned)x; }
extern "C" unsigned char f2u8(float x) { return (unsigned char)x; }
extern "C" short f2s16(float x) { return (short)x; }
extern "C" float u2f(unsigned x) { return (float)x; }
extern "C" long long f2ll(float x) { return (long long)x; }
extern "C" int cmpch(char c) { return c < 0; }
extern "C" int ch2int(char *c) { return *c; }
extern "C" S8 ret8(float a) { S8 s; s.x = a; s.y = a; return s; }
extern "C" float take8(S8 s) { return s.y; }
extern "C" int rd_enum(E1 *e) { return *e; }
'''
NAMES = ['sizeof enum{0,1}', 'sizeof enum{200}', 'sizeof enum{-1,1}', 'sizeof enum{0x10000}', 'sizeof enum{0x7FFF}',
         'sizeof enum{0x8000}', 'sizeof enum{-129}', 'sizeof {char;E1;char}', 'offsetof SE.d (after enum)',
         'sizeof bf{u3,u5,u24}', 'sizeof bf{uc4,uc4}', 'sizeof bf{i4;char}', 'offsetof bf{i4;char}.b', 'sizeof bf{u30,u4}',
         'sizeof bf{s4,i20}', 'sizeof bf{char;u12}', 'sizeof bf{u4,:0,u4}', 'sizeof bf{us9,us9}', 'sizeof bf{char;u20}',
         'sizeof empty', 'sizeof Emp-base+int', '(wchar_t not builtin in MW)', 'sizeof long double', 'sizeof {char;long double}',
         'sizeof {char;double}', 'sizeof {char;long long}', 'sizeof bool', 'plain char signed', 'sizeof long',
         'sizeof data-member ptr', 'sizeof pmf', '(unused)', 'sizeof short', 'sizeof void*', 'sizeof {float,float}',
         'sizeof VD (vptr base + char)', 'enum (E1)-1 < 0 (signed enum)']
FUNCS = ['rd_bf', 'rd_bu', 'f2i', 'f2u', 'f2u8', 'f2s16', 'u2f', 'f2ll', 'cmpch', 'ch2int', 'ret8', 'take8', 'rd_enum']


def mw_compile(src, td):
    import mw_vtables as V
    cd = os.path.join(td, 'mw'); os.makedirs(cd)
    for f in os.listdir(V.CDIR): shutil.copy(os.path.join(V.CDIR, f), cd)
    p = os.path.join(td, 'probe.cpp'); open(p, 'w').write(src)
    r = subprocess.run([os.path.join(V.LOCAL, 'wibo'), './mwccps2.exe', *V.CFG['default_flags'].split(), '-c', p, '-o', 'out.o'],
                       cwd=cd, env=dict(os.environ, MWCIncludes=os.path.join(REPO, 'include')), capture_output=True, text=True, timeout=300)
    if r.returncode: raise SystemExit('MW compile failed:\n' + r.stdout + r.stderr)
    return open(os.path.join(cd, 'out.o'), 'rb').read()


def gcc_compile(src, td):
    import gamelink as G
    p = os.path.join(td, 'probe_gcc.cpp'); open(p, 'w').write(src); o = os.path.join(td, 'g.o')
    abi = ['-fpcc-struct-return', '-fplugin=' + G.MWRET] if os.path.exists(G.MWRET) else []
    cmd = [G.CXX] + G.FLAGS + abi + G.DECOMP_FLAGS + [p, '-o', o]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: raise SystemExit('GCC compile failed:\n' + r.stderr)
    return open(o, 'rb').read(), o


def mw_disasm(d, name):
    import rabbitizer as rz
    b = elfo.data_of(d, name)
    return [rz.Instruction(struct.unpack_from('<I', b, k)[0], vram=k, category=rz.InstrCategory.R5900).disassemble()
            for k in range(0, len(b), 4)]


def sh_disasm(o, name):
    t = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', o], capture_output=True, text=True).stdout
    out = []; on = False
    for l in t.splitlines():
        if l.endswith(f'<_{name}>:'): on = True; continue
        if on and not l.strip(): break
        if on: out.append(l.split(':', 1)[-1].strip())
    return out


def main():
    td = tempfile.mkdtemp()
    try:
        md = mw_compile(PROBE, td); gd, go = gcc_compile(PROBE, td)
        mp, gp = elfo.words(md, 'probe'), elfo.words(gd, 'probe')
        res = {'values': [], 'data': {}, 'funcs': {}}
        lines = ['MW vs GCC probe (tools/audit/mw_probe.py)', f'{"property":40s} {"MW":>10s} {"GCC":>10s}']
        for n, a, b in zip(NAMES, mp, gp):
            res['values'].append((n, a, b)); lines.append(f'{n:40s} {a:10d} {b:10d}' + ('   <-- DIFF' if a != b else ''))
        for s in ('ub1', 'ub9', 'ub10', 'pdm', 'pdm0'):
            a, b = elfo.data_of(md, s).hex(), elfo.data_of(gd, s).hex()
            res['data'][s] = (a, b); lines.append(f'data {s:35s} {a:>18s} {b:>18s}' + ('   <-- DIFF' if a != b else ''))
        for f in FUNCS:
            m, g = mw_disasm(md, f), sh_disasm(go, f)
            res['funcs'][f] = (m, g)
            lines.append(f'--- {f}\n  MW : ' + ' ; '.join(m) + '\n  GCC: ' + ' ; '.join(g))
        os.makedirs(OUT, exist_ok=True)
        open(os.path.join(OUT, 'mw_probe.txt'), 'w').write('\n'.join(lines) + '\n')
        json.dump(res, open(os.path.join(OUT, 'mw_probe.json'), 'w'), indent=1)
        print('\n'.join(lines))
    finally:
        shutil.rmtree(td)


if __name__ == '__main__':
    main()
