"""Generate an ASM FALLBACK source (MW inline-asm function) from the original bytes of one function.
Use only after C attempts failed (user policy, session 10). Branches become local labels, `jal` targets become
address-named externs (relocation verified); `lui`/`%lo` immediates stay as raw numbers (MW inline asm has no
hi/lo operators), so data addresses are byte-checked but not symbol-checked.
Usage (repo root): python3 -I tools/session/asmgen.py 0xADDR SIZE [--module M] [--symbol NAME] [--reason TEXT] > out.cpp
"""
import argparse, re, struct, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools' / 'scripts'))
import mwmatch
import rabbitizer

ap = argparse.ArgumentParser()
ap.add_argument('addr'); ap.add_argument('size')
ap.add_argument('--module', default='SLUS_218.46'); ap.add_argument('--symbol'); ap.add_argument('--reason', default='C attempts did not reproduce the original')
a = ap.parse_args()
addr, size = int(a.addr, 16), int(a.size, 0)
code = mwmatch.original_bytes(R / 'orig' / a.module, addr, size)
ins = [rabbitizer.Instruction(struct.unpack_from('<I', code, i)[0], vram=addr + i, category=rabbitizer.InstrCategory.R5900)
       for i in range(0, size, 4)]
targets = {}
for i in ins:
    if i.isBranch() or (i.isJump() and not i.isJumpWithAddress() is False and i.getOpcodeName() == 'j'):
        pass
lines = []
labels = set()
for i in ins:
    if i.isBranch() or i.getOpcodeName() == 'b':
        t = i.getBranchVramGeneric() if hasattr(i, 'getBranchVramGeneric') else None
        if t is not None and addr <= t < addr + size:
            labels.add(t)
externs = set()
for i in ins:
    v = i.vram
    if v in labels:
        lines.append('L%08X:' % v)
    op = i.getOpcodeName()
    txt = i.disassemble()
    if txt.lstrip().startswith('.word') and '#' in txt:
        txt = txt.split('#')[1].strip()
    txt = re.sub(r'^(div|divu|div1|divu1)\s+\$zero,\s*', r'\1 ', txt.strip())
    w = i.getRaw()
    if (w & 0xFFE0003F) == 0x46000004:   # R5900 sqrt.s, which rabbitizer prints as 'c1 0x...'
        txt = 'sqrt.s $f%d, $f%d' % ((w >> 6) & 31, (w >> 16) & 31)
    if (i.isBranch() or op == 'b') and v in () :
        pass
    if i.isBranch() or op == 'b':
        t = i.getBranchVramGeneric()
        if not (addr <= t < addr + size):
            sys.exit('branch outside function at 0x%08X' % v)
        txt = re.sub(r'\.\s*\+\s*4\s*\+\s*\([^)]*\)', 'L%08X' % t, txt)
    elif op in ('jal', 'j'):
        t = i.getInstrIndexAsVram()
        name = 'func_%08X' % t
        externs.add(name)
        txt = '%s %s' % (op, name)
    elif op == 'jalr':
        m = re.match(r'jalr\s+\$(\w+)$', txt.strip())
        if m:
            txt = 'jalr ra, %s' % m.group(1)
    txt = re.sub(r'\$(?=[a-z]|zero)(?!f\d)', '', txt)   # GPR names without $, keep $fN
    txt = re.sub(r'\s+', ' ', txt.strip(), count=1)
    lines.append('    ' + txt)
sym = a.symbol or 'func_%08X' % addr
out = ['/* ASM FALLBACK: %s */' % a.reason, '#include "common.h"']
out += ['extern "C" void %s(void);' % e for e in sorted(externs) if e != sym]
out += ['#pragma schedule off', 'extern "C" asm void %s(void) {' % sym] + lines + ['}', '#pragma schedule on', '']
print('\n'.join(out))
