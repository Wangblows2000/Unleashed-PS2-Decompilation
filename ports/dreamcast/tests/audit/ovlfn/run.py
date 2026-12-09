#!/usr/bin/env python3
"""ABI audit section 30: overlay functions reached only through a pointer, missing from the overlay's function set.
  1 patch state: tools/audit/patches/overlays_ptr_entries.patch integrated in tools/overlays.py or applies to it
  2 BIN evidence (b28 0x3C `computed call to overlay code 008e6690, not resident`): ENM_NIGH 0x8E6680 is an indirect
    tail-call stub (lw v0,0(a1); jr v0), 0x8E6690 opens a frame (addiu sp,sp,-0x40) and is formed by
    lui a0,0x8E / addiu a0,a0,0x6690 at 0x8E6740 / 0x8E6748
  3 the patched discover(): ENM_NIGH gains 0x8E6690, ENM_DAY gains 0x8D9500 and 0x8DF200; no start is lost and no
    other function changes its extent
  4 tools/audit/ovl_fnset.py on the current build/overlays: rule in effect (0x8E6690 in fn_ENM_NIGH.txt) -> no FAIL
    row; else FAIL formed 008E6690 among them
Exit status 0 = all checks pass."""
import os, sys, re, struct, subprocess, tempfile, shutil, importlib.util, json
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit')); sys.path.insert(0, os.path.join(PORT, 'tools'))
import patchstate as PS
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:400]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
BIN = os.path.join(os.path.expanduser(os.environ.get('UNLEASHED_GAME', '~/Desktop/game')), 'PS2ROOT', 'BIN')

# 1
PATCH = os.path.join('tools', 'audit', 'patches', 'overlays_ptr_entries.patch')
REL = os.path.join('tools', 'overlays.py')
td = tempfile.mkdtemp(prefix='ovlfn')
try:
    # the patched overlays.py runs from a copy of tools/ (it imports gamelink and reads ../../orig relative to itself)
    # mirror: repo top level and port root as symlinks, tools/ as a directory of symlinks
    rp = os.path.dirname(os.path.dirname(PORT)); pd = os.path.join(td, 'ports', 'dreamcast'); tools = os.path.join(pd, 'tools')
    os.makedirs(tools)
    for f in os.listdir(rp):
        if f != 'ports': os.symlink(os.path.join(rp, f), os.path.join(td, f))
    for f in os.listdir(PORT):
        if f != 'tools': os.symlink(os.path.join(PORT, f), os.path.join(pd, f))
    for f in os.listdir('tools'): os.symlink(os.path.abspath(os.path.join('tools', f)), os.path.join(tools, f))
    os.remove(os.path.join(tools, 'overlays.py')); shutil.copy(REL, os.path.join(tools, 'overlays.py'))
    if PS.integrated(PATCH)[0]: check('overlays_ptr_entries.patch integrated (tools/overlays.py)', True)
    else:
        r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(PATCH)], capture_output=True, text=True)
        check('overlays_ptr_entries.patch applies to the current tools/overlays.py', r.returncode == 0, r.stdout + r.stderr)

    # 2
    b = open(os.path.join(BIN, 'ENM_NIGH.BIN'), 'rb').read(); L = 0x8CEA00
    W = lambda a: struct.unpack_from('<I', b, a - L)[0]
    check('ENM_NIGH 0x8E6680 stub (lw v0,0(a1); jr v0), 0x8E6690 addiu sp,sp,-0x40, formed by lui a0,0x8E; addiu a0,a0,0x6690 '
          '@0x8E6740/0x8E6748', [W(0x8E6680), W(0x8E6684), W(0x8E6690), W(0x8E6740), W(0x8E6748)]
          == [0x8CA20000, 0x00400008, 0x27BDFFC0, 0x3C04008E, 0x24846690])

    # 3
    def load(path, name):
        spec = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(m); return m
    old = load(os.path.abspath(REL), 'overlays_old'); new = load(os.path.join(tools, 'overlays.py'), 'overlays_new')
    inv = old.inventory(); ms = old.main_starts(os.path.join('build', 'game', 'funcaddrs.txt'))
    for n, want in (('ENM_NIGH', {0x8E6690}), ('ENM_DAY', {0x8D9500, 0x8DF200})):
        f1, _ = old.discover(old.Ovl(n, BIN), inv[n], ms); f2, _ = new.discover(new.Ovl(n, BIN), inv[n], ms)
        add = set(f2) - set(f1); lost = set(f1) - set(f2); moved = [a for a in f1 if a in f2 and f1[a] != f2[a]]
        if want <= set(f1): check(f'{n}: discover already has {sorted(hex(x) for x in want)} (rule in the tree)', not lost and not moved)
        else: check(f'{n}: patched discover adds {sorted(hex(x) for x in add)}, loses {len(lost)}, moves {len(moved)} extents',
                    add == want and not lost and not moved)
finally:
    shutil.rmtree(td, ignore_errors=True)

# 4
fn = open(os.path.join('build', 'overlays', 'fn_ENM_NIGH.txt')).read()
rule_in = re.search(r'(?m)^008E6690$', fn) is not None
r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'ovl_fnset.py')], capture_output=True, text=True)
RP = os.path.join('build-abi', 'ovl_fnset', 'report.txt'); rep = open(RP).read() if os.path.exists(RP) else ''
nf = len(re.findall(r'(?m)^FAIL ', rep))
check(f'ovl_fnset ran ({r.stdout.strip()[:220]})', r.returncode in (0, 1) and rep != '', r.stderr[-300:])
check(f'overlay pointers outside the function sets ({"rule in effect" if rule_in else "pre-rule build"}): {nf} FAIL rows',
      nf == 0 if rule_in else re.search(r'(?m)^FAIL ENM_NIGH 008E6690  formed at ', rep) is not None,
      '\n'.join(l for l in rep.splitlines() if l.startswith('FAIL'))[:400])
check('ovl_fnset exit status matches the FAIL rows', r.returncode == (1 if nf else 0))
print(f'ovlfn test: {len(FAILS)} failures' + (': ' + '; '.join(FAILS) if FAILS else ''))
sys.exit(1 if FAILS else 0)
