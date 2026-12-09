#!/usr/bin/env python3
"""Implicit argument forwarding (docs/ABI_AUDIT.md section 21; tools/audit/patches/argmask_forwarder.patch, force_bin_fwd.patch).
usage, from ports/dreamcast after `. ./env.sh`:  ~/src/venv/bin/python tests/audit/fwd/run.py
  env FWD_ELF  linked SH-4 ELF to inspect (default build/unleashed.elf, else build-abi/fwd/gdi/game.elf)
  1 both patches apply to (or are integrated in) tools/gamelink.py / src/game/force_bin.txt
  2 original evidence (SLUS disassembly): the particle library's allocator trampolines 0x108500 / 0x1084F0 are
    `lw v0, -0x7540/-0x753C(gp); jr v0`; func_000DD5C0 registers operator new 0xDD5A0 / delete 0xDD5B0 in those slots
    through func_00108510; operator new = Heap_Alloc(a0, 0, 0, 0); loadMem 0x100530 passes the chunk size (a3) in a0
  3 the decomp C++ of both trampolines calls the pointer through an empty parameter list (gamelink native_proto: 0 args)
  4 ind_forwarder (gamelink rule -> force_bin, run on the original binary): the natively linked forwarders are the two
    trampolines, the MW vcall-tail families and 0x1E5820 (17); no jump-table function matches; the build's narrowed rows
    hold no forwarder after integration
  5 mips2c: loadMem 0x100530 translated with the narrowed rows calls 0x108500 without arguments (the HEAP_ALLOC BAD
    0x125A300 size = r4 left by func_000DCD20); with the rows kept it passes r_a0 (= the chunk size); the trampoline
    translated from the binary forwards every argument explicitly (mips_resolve(r_jt)(a0..t3, f12..f19))
  5b translated-caller census of the current build (post-fix: no call of the trampolines without arguments)
  5c force_bin_fwd.patch rows = tools/audit/fwd_scan.py --force-bin (non-tail computed forwarders with caller data)
  5d force_bin_fwd_direct.patch rows = fwd_scan fwd-direct rows (direct calls whose original callee reads a register the
     decomp leaves untouched beyond its prototype; exact reads from build-abi/argmask_exact.txt)
  6 SH-4: pre-fix, the native trampoline leaves r4-r7 / fr4-fr11 untouched before its jsr and its callers without r4
    are listed; post-fix (ELF newer than the integrated patches), _func_00108500 is the translation (mips_resolve)
Output: build-abi/fwd/test/. Exit status 0 = all checks pass."""
import os, sys, re, struct, subprocess, tempfile, shutil, bisect, textwrap
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
O = os.path.join('build-abi', 'fwd', 'test'); os.makedirs(O, exist_ok=True)
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:400]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
ELFB = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
w = lambda a: struct.unpack_from('<I', ELFB, 0x200 + a - 0xD0000)[0]
PATCH = os.path.join('tools', 'audit', 'patches', 'argmask_forwarder.patch')

# 1 patch state; GL = gamelink text carrying the rule (tree when integrated, else the patched temp copy)
PATCH2 = os.path.join('tools', 'audit', 'patches', 'force_bin_fwd.patch')
PATCH3 = os.path.join('tools', 'audit', 'patches', 'force_bin_fwd_direct.patch')
PATCH4 = os.path.join('tools', 'audit', 'patches', 'force_bin_fwd_this.patch')
PATCH5 = os.path.join('tools', 'audit', 'patches', 'force_bin_fwd_def.patch')
PATCH6 = os.path.join('tools', 'audit', 'patches', 'force_bin_fwd_def_trim.patch')
PATCH7 = os.path.join('tools', 'audit', 'patches', 'force_bin_fwd_b34.patch')   # section 25, vptr at this+K
integ = PS.integrated(PATCH)[0]; integ2 = PS.integrated(PATCH2)[0]; integ3 = PS.integrated(PATCH3)[0]; integ4 = PS.integrated(PATCH4)[0]; integ6 = PS.integrated(PATCH6)[0]; integ5 = integ6 or PS.integrated(PATCH5)[0]   # the trim removes most of PATCH5's rows
integ7 = PS.integrated(PATCH7)[0]
td = tempfile.mkdtemp(prefix='fwdp')
for pp, rel, ok in ((PATCH, 'tools/gamelink.py', integ), (PATCH2, 'src/game/force_bin.txt', integ2),
                    (PATCH3, 'src/game/force_bin.txt', integ3), (PATCH4, 'src/game/force_bin.txt', integ4),
                    (PATCH5, 'src/game/force_bin.txt', integ5), (PATCH6, 'src/game/force_bin.txt', integ6),
                    (PATCH7, 'src/game/force_bin.txt', integ7)):
    dst = os.path.join(td, 'ports', 'dreamcast', rel); os.makedirs(os.path.dirname(dst), exist_ok=True)
    if not os.path.exists(dst): shutil.copy(rel, dst)
    if ok: check(f'{os.path.basename(pp)} integrated ({rel})', True); continue
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(pp)], capture_output=True, text=True)
    check(f'{os.path.basename(pp)} applies to the current {rel}', r.returncode == 0, r.stdout + r.stderr)
GL = open(os.path.join(td, 'ports', 'dreamcast', 'tools', 'gamelink.py')).read()
FB = open(os.path.join(td, 'ports', 'dreamcast', 'src', 'game', 'force_bin.txt')).read()
shutil.rmtree(td, ignore_errors=True)

# 2 original evidence
LW_V0_GP = lambda off: 0x8F820000 | (off & 0xFFFF)          # lw v0, off(gp)
JR_V0 = 0x00400008
check('0x108500 = lw v0,-0x7540(gp); jr v0 and 0x1084F0 = lw v0,-0x753C(gp); jr v0 (computed tail calls: a0-t3 pass through)',
      [w(0x108500), w(0x108504)] == [LW_V0_GP(-0x7540), JR_V0] and [w(0x1084F0), w(0x1084F4)] == [LW_V0_GP(-0x753C), JR_V0])
dd5c0 = [w(0xDD5C0 + 4 * k) for k in range(26)]
jal = [(x & 0x3FFFFFF) << 2 for x in dd5c0 if x >> 26 == 3]
lui, imm = {}, {}
for x in dd5c0:   # sequential lui / addiu constant tracking (a0 / a1 at the jal 0x108510 and its delay slot)
    if x >> 26 == 0x0F: lui[(x >> 16) & 31] = (x & 0xFFFF) << 16
    if x >> 26 == 9: imm[(x >> 16) & 31] = (lui.get((x >> 21) & 31, 0) + ((x & 0xFFFF) ^ 0x8000) - 0x8000) & 0xFFFFFFFF
reg = [w(0x108510 + 4 * k) for k in range(4)]
check('func_000DD5C0 -> func_00108510(a0 = 0xDD5A0 operator new, a1 = 0xDD5B0 delete) stores them at gp-0x7540 / gp-0x753C',
      0x108510 in jal and imm.get(4) == 0xDD5A0 and imm.get(5) == 0xDD5B0
      and 0xAF848AC0 in reg and 0xAF858AC4 in reg, (hex(imm.get(4, 0)), hex(imm.get(5, 0)), [hex(x) for x in reg]))
check('operator new 0xDD5A0 = Heap_Alloc 0xD6550(a0 = size, 0, 0, 0) (tail j)',
      any(x == (2 << 26) | (0xD6550 >> 2) for x in (w(0xDD5A0 + 4 * k) for k in range(4))) and w(0xDD5A0) != 0)
check('loadMem 0x100530: jal 0x108500 at 0x100554 with a0 = s0 = a3 (chunk size) in the delay slot',
      w(0x100550) == 0x00E0802D and w(0x100554) == (3 << 26) | (0x108500 >> 2) and w(0x100558) == 0x0200202D,
      [hex(w(a)) for a in (0x100550, 0x100554, 0x100558)])

# 3 decomp sources
for a, d in ((0x108500, 'D_00870A30'), (0x1084F0, 'D_00870A34')):
    t = open(os.path.join(REPO, 'src', 'gameplay', f't34_func_{a:08X}.cpp')).read()
    check(f'src/gameplay/t34_func_{a:08X}.cpp: `void func_{a:08X}() {{ {d}(); }}` (empty parameter list)',
          re.search(r'extern "C" void func_%08X\(\)\s*\{\s*%s\(\);\s*\}' % (a, d), t) is not None, t[-120:])

# 4 the rule
m = re.search(r'\n(    def ind_forwarder\(a\):\n(?:        .*\n|\s*\n)+?)    t = time.time\(\)', GL)
check('gamelink: ind_forwarder defined and its decomp units joined to force_bin',
      m is not None and re.search(r'force_bin \|= fwd\b', GL) is not None)
inv = sorted(int(l.split()[0][5:], 16) if l.startswith('func_') else int(l.split()[0], 16)
             for l in open('build/game/funcaddrs.txt') if l.strip())
g = {'elf': ELFB, 'inv_sorted2': inv, 'bisect': bisect, 'struct': struct}
exec(textwrap.dedent(m.group(1)), g); fwd = g['ind_forwarder']
rows = lambda p: {l.split()[0]: l.split() for l in open(p) if l.strip()}
orig, eff = rows('build/game/argmask.txt'), rows('build/game/argmask_eff.txt')
units = {}
for l in open('build/game/units.list'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 3 and p[2] != '-': units.setdefault(int(p[2], 16), p[0])
def native(pth):
    return '/bin2asm/' not in pth and '/asm/' not in pth and not re.search(r'^extern "C" asm ', open(pth, errors='replace').read(), re.M)
natfwd = sorted(a for a, pth in units.items() if 0xD0000 <= a < 0x6FF1E4 and native(pth) and fwd(a))
EXPECT = {0x1084F0, 0x108500, 0x1E5820}
if natfwd:   # pre-fix build: the forwarders are still linked from their decomp source
    fam = [a for a in natfwd if '/families/' in units[a]]
    check(f'ind_forwarder: natively linked forwarders = 0x1084F0, 0x108500, 0x1E5820 + {len(fam)} vcall-tail families',
          set(natfwd) - set(fam) == EXPECT and all('vcall' in units[a] or 'vslot' in units[a] for a in fam), [hex(a) for a in natfwd])
else:
    check('post-fix build: no natively linked register forwarder (all translated from the binary)',
          all('/bin2asm/' in units.get(a, '/bin2asm/') for a in EXPECT), {hex(a): units.get(a) for a in EXPECT})
nar = [k for k in eff if k in orig and eff[k][1:3] != orig[k][1:3] and 0xD0000 <= int(k[5:], 16) < 0x6FF1E4]
hits = sorted(k for k in nar if fwd(int(k[5:], 16)))
print(f'info: narrowed rows that are forwarders: {hits or "none"} (pre-fix: func_001084F0 func_00108500)')
def has_jr(a):
    k = bisect.bisect_right(inv, a); end = min(inv[k] if k < len(inv) else a + 0x800, a + 0x800)
    return any(w(pc) & 0xFC1FF83F == 8 and (w(pc) >> 21) & 31 != 31 for pc in range(a, end, 4))
tabs = [k for k in nar if k not in hits and has_jr(int(k[5:], 16))]
check(f'ind_forwarder: the {len(tabs)} other narrowed rows with a computed jr are jump tables (addu index + table; lw; jr)',
      all(not fwd(int(k[5:], 16)) for k in tabs) and len(tabs) >= 30, len(tabs))
fwd_all = [k for k in orig if 0xD0000 <= int(k[5:], 16) < 0x6FF1E4 and fwd(int(k[5:], 16))]
print(f'info: {len(fwd_all)} original functions end a path in a computed tail call; {len(natfwd)} linked natively')
if integ:
    check('build argmask_eff keeps the argmask rows of func_00108500 / func_001084F0 (8 int + 8 float)',
          all(eff[k][1:3] == orig[k][1:3] for k in ('func_00108500', 'func_001084F0')),
          [eff[k] for k in ('func_00108500', 'func_001084F0')])

# 5 mips2c effect on loadMem
src = os.path.join('build', 'game', 'bin2asm', 'asm', 'func_00100530.cpp')
if not os.path.exists(src): print('info: no build/game/bin2asm/asm/func_00100530.cpp (loadMem linked from C): section 5 skipped')
else:
    fx = os.path.join(O, 'eff_fixed.txt'); narrowed = os.path.join(O, 'eff_narrowed.txt')
    base = open('build/game/argmask_eff.txt').read()
    fix_t, nar_t = base, base
    for k in ('func_00108500', 'func_001084F0'):
        fix_t = re.sub(rf'(?m)^{k} .*$', ' '.join(orig[k]), fix_t)
        nar_t = re.sub(rf'(?m)^{k} .*$', f'{k} 0 0 1 -', nar_t)
    open(fx, 'w').write(fix_t); open(narrowed, 'w').write(nar_t)
    out = {}
    for tag, mf in (('narrowed', narrowed), ('fixed', fx)):
        env = dict(os.environ, MIPS2C_MASKS=mf, MIPS2C_FUNCS='build/game/funcaddrs.txt', MIPS2C_ARGSP='sel', MIPS2C_TRACE='1')
        dst = os.path.join(O, f'loadmem_{tag}.cpp')
        subprocess.run([sys.executable, 'tools/mips2c.py', src, dst], env=env, capture_output=True, text=True)
        t = open(dst).read() if os.path.exists(dst) else ''
        c = re.search(r'&func_00108500\)\(([^;]*)\);', t); out[tag] = c.group(1) if c else None
    check('mips2c loadMem 0x100530, narrowed rows: func_00108500() called with no argument (r4 = func_000DCD20 leftover)',
          out['narrowed'] == '', out['narrowed'])
    check('mips2c loadMem 0x100530, forwarder rows kept: func_00108500((u32)r_a0, ...) (a0 = s0 = chunk size)',
          bool(out['fixed']) and out['fixed'].startswith('(u32)r_a0'), (out['fixed'] or '')[:80])
    cur = os.path.join('build', 'game', 'mips2c', 'func_00100530.cpp')
    if os.path.exists(cur):
        c = re.search(r'&func_00108500\)\(([^;]*)\);', open(cur).read())
        print(f'info: build/game/mips2c/func_00100530.cpp calls func_00108500({"r_a0, ..." if c and c.group(1) else "no arguments: PRE-FIX build"})')
# 5 (cont.) the trampolines translated from the binary (what force_bin links): explicit forwarding of every argument
for a in (0x108500, 0x1084F0):
    bsrc, bdst = os.path.join(O, f'b{a:06X}.cpp'), os.path.join(O, f'm{a:06X}.cpp')
    open(bsrc, 'w').write(subprocess.run([sys.executable, 'tools/bin2asm.py', f'{a:08X}'], capture_output=True, text=True).stdout)
    env = dict(os.environ, MIPS2C_MASKS='build/game/argmask_eff.txt' if integ else os.path.join(O, 'eff_fixed.txt'),
               MIPS2C_FUNCS='build/game/funcaddrs.txt', MIPS2C_ARGSP='sel', MIPS2C_TRACE='1')
    subprocess.run([sys.executable, 'tools/mips2c.py', bsrc, bdst], env=env, capture_output=True, text=True)
    tt = open(bdst).read() if os.path.exists(bdst) else ''
    check(f'mips2c of 0x{a:06X} from the binary: 8+8 parameters, tail call mips_resolve(r_jt)((u32)r_a0, ..., f19)',
          re.search(r'func_%08X\(u32 a0_, u32 a1_, u32 a2_, u32 a3_,[^)]*f32 f19_\)' % a, tt) is not None
          and re.search(r'mips_resolve(?:_w)?\(\(u32\)r_jt[^;]*\)\)\)\(\(u32\)r_a0, [^;]*f19\)', tt) is not None, tt[-300:])
# 5b every translated caller in the current build (build/game/mips2c): calls without arguments = the defect
M2C = os.path.join('build', 'game', 'mips2c')
if os.path.isdir(M2C):
    r = subprocess.run(['grep', '-lE', r'&func_00108500\)\(|&func_001084F0\)\(', '-r', '--include=*.cpp', M2C], capture_output=True, text=True)
    bare = {}
    for f in r.stdout.split():
        for c in re.finditer(r'&(func_00108500|func_001084F0)\)\(([^;]*)\);', open(f).read()):
            bare.setdefault(c.group(1), set()).add(os.path.basename(f)) if not c.group(2) else None
    print('info: translated callers passing no argument: ' + '; '.join(f'{k}: {" ".join(sorted(v))}' for k, v in sorted(bare.items())) or 'none')
    if integ and all(eff[k][1:3] == orig[k][1:3] for k in ('func_00108500', 'func_001084F0')):
        check('build/game/mips2c: no translated call of func_00108500 / func_001084F0 without arguments', not bare, bare)

# 5c force_bin_fwd.patch rows (non-tail computed forwarders) = tools/audit/fwd_scan.py --force-bin on the current build;
# rows the build already translates from the binary drop out of the scan (it reads natively linked units only)
r = subprocess.run([sys.executable, 'tools/audit/fwd_scan.py', os.path.join(O, 'fwd_scan.txt'), '--force-bin'], capture_output=True, text=True)
# every row check below compares against this scan: a scan that fails (or runs on inputs a link is rewriting) fails them
# all at once, so report it on its own with its stderr and the input ages
_ins = [os.path.join('build', 'game', f) for f in ('units.list', 'funcaddrs.txt')] + [os.path.join('build', 'unleashed.elf')]
_age = {f: os.path.getmtime(f) for f in _ins if os.path.exists(f)}
check('fwd_scan runs (exit 0) on a finished build (build/game/units.list, funcaddrs.txt not newer than build/unleashed.elf)',
      r.returncode == 0 and len(_age) == 3 and max(_age[f] for f in _ins[:2]) <= _age[_ins[2]] + 5,
      f'exit {r.returncode}; ' + ' '.join(f'{os.path.basename(f)}={int(v)}' for f, v in _age.items()) + '; ' + r.stderr[-300:])
scan = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd:', r.stdout)); listed = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd:', FB))
# 5d force_bin_fwd_direct.patch rows (section 21b: direct calls, callee's exact original reads) = fwd_scan fwd-direct rows
scand = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd-direct:', r.stdout)); listedd = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd-direct:', FB))
goned = {x for x in listedd - scand if '/bin2asm/' in units.get(int(x, 16), '/bin2asm/')}
check(f'force_bin.txt section 21b rows ({len(listedd)}) = fwd_scan fwd-direct ({len(scand)} still native, {len(goned)} translated)',
      r.returncode == 0 and scand <= listedd and listedd - scand == goned and len(listedd) >= 4, (sorted(scand - listedd), sorted(listedd - scand - goned)))
# 5e force_bin_fwd_this.patch rows (section 25: MW vcalls on `this` forwarding a declared register the member call
# drops) = fwd_scan fwd-this rows; evidence for the b22 vector::at abort (CPhysicsUnit_vfunc03 0x201E30)
scant = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd-this:', r.stdout)); listedt = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd-this:', FB))
gonet = {x for x in listedt - scant if '/bin2asm/' in units.get(int(x, 16), '/bin2asm/')}
check(f'force_bin.txt section 25 rows ({len(listedt)}) = fwd_scan fwd-this ({len(scant)} still native, {len(gonet)} translated)',
      r.returncode == 0 and scant <= listedt and listedt - scant == gonet and {'00201E30', '001EFFC0', '000FFD20'} <= listedt, (sorted(scant - listedt), sorted(listedt - scant - gonet)))
# 0xFFD20 (vptr at +0x24, section 25 with K != 0): lw t9,0x24(a0); lw t9,0x18|0x1C(t9); jalr t9 with a1-a3 untouched
# (whole function: no write of a1-t3); NeParticle::Model vtable 0x84ADA0 slots 4/5 = 0xFFB30 / 0xFF6E0, installed at
# +0x24 by its constructor 0x1006F0 (lui v0,0x85; addiu v0,v0,-0x5260; sw v0,0x24(a0)); vfunc05 copies a1-a3 to s2/s1/a0
# (daddu s2,a1 / daddu s1,a2 / daddu a0,a3) and reads 0(s1) on the type 3/4 paths (lwc1 f0,0(s1))
ffd = [w(0xFFD20 + 4 * k) for k in range(20)]
check('0xFFD20 forwards a1-a3 to vslot 4/5 of the vptr at this+0x24 (NeParticle::Model 0x84ADA0, ctor 0x1006F0 sw at +0x24; '
      'slot 5 = vfunc05 0xFF6E0 reading a1-a3)',
      ffd[5:8] == [0x8C990024, 0x8F390018, 0x0320F809] and ffd[13:16] == [0x8C990024, 0x8F39001C, 0x0320F809]
      and not any(((x >> 26) in (0x09, 0x0F, 0x23) and 5 <= (x >> 16) & 31 <= 11) or (x >> 26 == 0 and 5 <= (x >> 11) & 31 <= 11) for x in ffd)
      and [w(0x84ADA0 + 8 + 4 * k) for k in (4, 5)] == [0xFFB30, 0xFF6E0]
      and [w(0x1006F0), w(0x1006F8), w(0x1006FC)] == [0x3C020085, 0x2442ADA0, 0xAC820024]
      and [w(0xFF6E0 + 4 * k) for k in (6, 7, 8)] == [0x00A0902D, 0x00C0882D, 0x00E0202D], [hex(x) for x in ffd])
# SH-4 (pre-fix evidence, the SH-4 agent's stage hot-set build): native _func_000FFD20 loads r6 = 5 (the slot index for
# dc_mw_null_slot, delay slot of bf.s) and calls slot 5 with it: vfunc05 reads 0(r6) -> TLB miss va 0x00000005
CE = os.path.join('build-sh4', 'stage', 'c.elf')
if os.path.exists(CE) and shutil.which('sh-elf-objdump'):
    nm = subprocess.run(['sh-elf-nm', CE], capture_output=True, text=True).stdout
    m = re.search(r'(?m)^([0-9a-f]{8}) T _func_000FFD20$', nm)
    if m:
        a0 = int(m.group(1), 16)
        dis = subprocess.run(['sh-elf-objdump', '-d', CE, f'--start-address={a0:#x}', f'--stop-address={a0 + 0x40:#x}'], capture_output=True, text=True).stdout
        print('info: build-sh4/stage/c.elf _func_000FFD20 ' + ('native: r6 = #5 before the slot-5 call (pre-fix defect)' if re.search(r'mov\s+#5,r6', dis) else
              'translated / no #5 in r6'))
# 0x201E30: daddu s1,a0 / lw t9,0(a0) / lw t9,0x2C(t9) / jalr t9 / daddu s0,a1 (a1 untouched for the vcall) / sw s0,0x14(s1)
# 0x1EFD40 (vslot 9 of CRigidBody vtable 0x850280): sw s0(=a1),0x2C(s3=this->rb) and sw s0,0x24(s1): the filter index
check('0x201E30 forwards its a1 to vslot 9 (lw t9,0x2C(vtable); jalr; a1 untouched) and stores it at +0x14; vtable 0x850280 slot 9 = '
      '0x1EFD40 storing a1 at rb+0x2C (collision filter info) and this+0x24',
      [w(0x201E40 + 4 * k) for k in range(6)] == [0x0080882D, 0x8C990000, 0x8F39002C, 0x0320F809, 0x00A0802D, 0xAE300014]
      and w(0x850280 + 8 + 4 * 9) == 0x1EFD40 and 0xAE70002C in [w(0x1EFD40 + 4 * k) for k in range(20)]
      and w(0x1EFE18) == 0xAE300024, [hex(w(0x201E40 + 4 * k)) for k in range(6)])
# 5f force_bin_fwd_def.patch (+ _trim) rows (section 27: argument registers the original writes and leaves for the call, dropped by
# the decomp's only matching call) = fwd_scan fwd-def rows; evidence for the b23-b24 stage-load fault (tea 0x74E02F86)
scanf = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd-def:', r.stdout)); listedf = set(re.findall(r'(?m)^([0-9A-F]{8})  fwd-def:', FB))
gonef = {x for x in listedf - scanf if '/bin2asm/' in units.get(int(x, 16), '/bin2asm/')}
check(f'force_bin.txt section 27 rows ({len(listedf)}) = fwd_scan fwd-def ({len(scanf)} still native, {len(gonef)} translated)',
      r.returncode == 0 and scanf <= listedf and listedf - scanf == gonef and '0010BBF0' in listedf, (sorted(scanf - listedf), sorted(listedf - scanf - gonef)))
# 5g refinement (fwd_def_refine.patch / force_bin_fwd_def_trim.patch): candidates verified as temporaries are listed in
# tools/audit/fwd_def_fp.txt with a reason, reported as def-arg-fp, and are not force_bin rows; every entry is either a
# current candidate or a translated function (rows of the first, unrefined section 27 until the trim reaches a build)
FP = {}
for l in open(os.path.join('tools', 'audit', 'fwd_def_fp.txt')):
    m = re.match(r'([0-9A-F]{8})\s+(\S.*)', l)
    if m: FP[m.group(1)] = m.group(2)
ST = open(os.path.join(O, 'fwd_scan.txt')).read()
fpc = set(re.findall(r'(?m)^def-arg-fp func_([0-9A-F]{8}) ', ST))
stale = {x for x in FP if x not in fpc and '/bin2asm/' not in units.get(int(x, 16), '/bin2asm/')}
check(f'fwd_def_fp.txt: {len(FP)} verified temporaries, each with a reason, none a force_bin row; {len(fpc)} current '
      f'candidates, the rest translated (no stale entry)',
      len(FP) >= 30 and all(len(v) > 15 for v in FP.values()) and not (set(FP) & listedf) and not stale and not (fpc - set(FP))
      and '0010BBF0' not in FP, (sorted(stale), sorted(set(FP) & listedf)))
# the refined arity: SLUS evidence that the removed rows' registers are the mwabi flag / hidden return pointer
# 0x474600..: lw t9,0(a0); lw t9,8(t9); jalr t9; addiu a1,zero,1 (delete flag 1); 0x4D4FB4: addiu a0,sp,0x20 (hidden
# CVector return) before jal 0x0DB420 with a1/a2 = the two operands
check('removed-row evidence: 0x474608 slot-0 call passes the MW delete flag (addiu a1,zero,1 in the delay slot); 0x4D4FBC '
      'jal 0x0DB420 passes a0 = the hidden CVector return (addiu a0,sp,0x20), a1/a2 = the operands',
      [w(x) for x in (0x474600, 0x474604, 0x474608, 0x47460C)] == [0x8C990000, 0x8F390008, 0x0320F809, 0x24050001]
      and w(0x4D4FB4) == 0x27A40020 and w(0x4D4FBC) == 0x0C036D08)
# 0x10BBF0: lw a1,0(s0) (p = *out, tested, then the vcall argument) ... lw t9,0x28(v0); lw t9,0xC(t9); jalr t9; daddu a0,v0
# (a1 untouched); vtable 0x84E970 slot 1 = thunk 0x1CFC10 (j 0x1BC360; addiu a0,a0,-0x20) -> jal 0x1BC3A0 -> jal 0x10C1A0
# with a1 = the message (daddu a1,s1 in the delay slot)
check('0x10BBF0 passes p = *out (lw a1,0(s0)) untouched to vslot 1 of the object at +0x28; vtable 0x84E970 slot 1 = 0x1CFC10 '
      '(-> 0x1BC360 -> 0x1BC3A0 -> message dispatch 0x10C1A0, a1 = the message)',
      [w(x) for x in (0x10BC2C, 0x10BC48, 0x10BC4C, 0x10BC50, 0x10BC54)] == [0x8E050000, 0x8C590028, 0x8F39000C, 0x0320F809, 0x0040202D]
      and w(0x84E97C) == 0x1CFC10 and w(0x1CFC10) == 0x0806F0D8 and w(0x1CFC14) == 0x2484FFE0 and w(0x1BC36C) == 0x0C06F0E8
      and w(0x1BC440) == 0x0C043068 and w(0x1BC444) == 0x0220282D)
gone = {x for x in listed - scan if '/bin2asm/' in units.get(int(x, 16), '/bin2asm/')}
check(f'force_bin.txt section 21 rows ({len(listed)}) = fwd_scan --force-bin ({len(scan)} still native, {len(gone)} translated)',
      r.returncode == 0 and scan <= listed and listed - scan == gone and len(listed) >= 11, (sorted(scan - listed), sorted(listed - scan - gone), r.stderr[-200:]))
print('info: ' + (r.stdout.splitlines()[0] if r.stdout else r.stderr[-200:]))

# 6 SH-4 code
E = os.environ.get('FWD_ELF') or next((p for p in ('build/unleashed.elf', 'build-abi/fwd/gdi/game.elf') if os.path.exists(p)), None)
if not E: print('info: no linked ELF: section 6 skipped')
else:
    nm = subprocess.run(['sh-elf-nm', '-n', E], capture_output=True, text=True).stdout
    nml = [(int(p[0], 16), p[2]) for p in (l.split() for l in nm.splitlines()) if len(p) == 3]
    sym = {n: v for v, n in nml}
    t = sym.get('_func_00108500')
    nxt = min((v for v, n in nml if t is not None and v > t), default=(t or 0) + 0x40)
    dis = subprocess.run(['sh-elf-objdump', '-d', '--start-address', hex(t), '--stop-address', hex(nxt), E],
                         capture_output=True, text=True).stdout if t else ''
    ins_of = lambda l: ' '.join(l.split('\t')[2:]).strip()   # objdump: addr:<TAB>bytes<TAB>mnemonic<TAB>operands
    body = [ins_of(l) for l in dis.splitlines() if re.match(r'\s*[0-9a-f]+:\t', l)]
    translated = 'mips_resolve' in dis
    if not body: check(f'{os.path.basename(E)}: _func_00108500 present', False)
    elif translated:
        check(f'{os.path.basename(E)}: _func_00108500 is the binary translation (explicit forwarding through mips_resolve)', True)
    else:
        pre = body[:next((i for i, l in enumerate(body) if l.startswith(('jsr', 'jmp'))), len(body))]
        clob = [l for l in pre if re.search(r',(r[4-7]|fr([4-9]|1[01]))\s*$', l)]
        check(f'{os.path.basename(E)} (pre-fix, native trampoline): writes none of r4-r7 / fr4-fr11 before its jsr',
              not clob, clob or body[:6])
    full = subprocess.run(['sh-elf-objdump', '-d', E], capture_output=True, text=True).stdout.splitlines()
    sites = []
    for i, l in enumerate(full):
        if t and re.search(r'<_func_00108500>\s*$', l) and 'mov.l' in l:
            seen_r4 = False; mm = re.search(r'<(_\w+?)(\+0x[0-9a-f]+)?>,r\d+', l); fn = mm.group(1) if mm else '?'
            for k in range(i - 1, max(0, i - 40), -1):   # back to the previous call: is r4 written in between?
                ins = ins_of(full[k]); prev = ins_of(full[k - 1])
                if ins.startswith(('jsr', 'jmp', 'bsr')) or re.match(r'^[0-9a-f]+ <', full[k]): break
                if prev.startswith(('jsr', 'jmp', 'bsr')): break   # full[k] = delay slot of the previous call
                if re.search(r',r4\s*$', ins): seen_r4 = True
            for k in range(i + 1, min(len(full), i + 12)):   # forward to the jsr (scheduled after the literal load)
                ins = ins_of(full[k])
                if re.search(r',r4\s*$', ins): seen_r4 = True
                if ins.startswith('jsr') or ins.startswith('jmp'):
                    nxt_i = ins_of(full[k + 1]) if k + 1 < len(full) else ''
                    if re.search(r',r4\s*$', nxt_i): seen_r4 = True   # delay slot
                    break
            sites.append((fn, seen_r4))
    no_r4 = sorted({f for f, s in sites if not s})
    print(f'info: {E}: {len(sites)} literal loads of _func_00108500; callers without an r4 setup before the call: {no_r4}')
    if translated:
        check('post-fix ELF: loadMem 0x100530 / emitter 0x104E30 / 0x100EB0 set r4 before calling _func_00108500',
              not [f for f in no_r4 if f in ('_func_00100530', '_func_00104E30', '_func_00100EB0')], no_r4)
    else:
        print('info: pre-fix ELF: the callers above are the defect (no r4 = size not passed)')

print(f'fwd test: {len(FAILS)} failures' + (': ' + ', '.join(FAILS) if FAILS else ''))
sys.exit(1 if FAILS else 0)
