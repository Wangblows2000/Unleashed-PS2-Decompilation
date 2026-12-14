#!/usr/bin/env python3
"""closure_host.py MASKS OUT ROOT... -- translate the call closure of ROOT functions (func_XXXXXXXX) from the original
binary with the tree mips2c and the given mask file (gamelink settings: TRACE=1, ARGSP=sel), for host execution
(tests/asm_c/run_strtod_host.sh). Every unit is bin2asm output of the original function (decomp C callees too: their
original code), except SDK aliases (src/game/sdk_map.txt), which closure_rt.cpp implements natively. Frames are
rewritten to closure_rt.h's low-memory bump stack. Writes OUT/u/*.cpp, OUT/tab.cpp (PS2 address -> function, for
mips_resolve) and OUT/units.txt; prints the SDK names the closure needs."""
import os, re, sys
port = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
masks, out, roots = sys.argv[1], sys.argv[2], sys.argv[3:]
os.environ.update({'MIPS2C_MASKS': os.path.abspath(masks), 'MIPS2C_FUNCS': os.path.join(port, 'build', 'game', 'funcaddrs.txt'),
                   'MIPS2C_TRACE': '1', 'MIPS2C_ARGSP': 'sel'})
sys.path.insert(0, os.path.join(port, 'tools'))
import mips2c, bin2asm
mips2c.load_tables()
sdk = {}
for l in open(os.path.join(port, 'src', 'game', 'sdk_map.txt')):
    m = re.match(r'\s*0x([0-9A-Fa-f]+)\s+(\w+)', l)
    if m: sdk[f'func_{int(m.group(1), 16):08X}'] = m.group(2)
DEF = re.compile(r'^extern "C" (?:u32|u64|f32) (\w+)\(', re.M)
FRAME = re.compile(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\((?:16|4)\)\)\);')   # 4: no 128-bit frame access (mips2c B55-R)
os.makedirs(os.path.join(out, 'asm'), exist_ok=True); os.makedirs(os.path.join(out, 'u'), exist_ok=True)
todo = list(roots); done = set(); defs = {}; need_sdk = set(); other = set()
while todo:
    n = todo.pop()
    if n in done: continue
    done.add(n)
    if n in sdk: need_sdk.add(n); continue
    if not re.fullmatch(r'func_[0-9A-F]{8}', n): other.add(n); continue
    a = int(n[5:], 16)
    src = os.path.join(out, 'asm', n + '.cpp'); open(src, 'w').write(bin2asm.asm_text(a))
    dst = os.path.join(out, 'u', n + '.cpp'); mips2c.translate_file(src, dst)
    t = open(dst).read()
    body = t.split('#define ULD_R', 1)[-1]
    for d in DEF.findall(t): defs[d] = n
    t, nf = FRAME.subn(lambda m: f'HFrame hf_({m.group(1)}); u8 *frame = hf_.p;', t)
    open(dst, 'w').write('#include "closure_rt.h"\n' + t)
    todo += [m for m in set(re.findall(r'&(\w+)\)', body)) | set(re.findall(r'&(func_[0-9A-F]{8})\b', body)) if m not in done]
if other: raise SystemExit(f'closure_host: non-address callees {sorted(other)}')
T = ['#include <stdint.h>', 'struct CEnt { uint32_t a; void *f; };']
T += [f'extern "C" void {d}(void);' for d in sorted(defs)]
T.append('extern "C" const CEnt ch_tab[] = {')
T += [f'  {{0x{int(d[5:], 16):08X}u, (void *)&{d}}},' for d in sorted(defs) if re.fullmatch(r'func_[0-9A-F]{8}', d)]
T += ['  {0, 0}', '};']
open(os.path.join(out, 'tab.cpp'), 'w').write('\n'.join(T) + '\n')
open(os.path.join(out, 'units.txt'), 'w').write(''.join(f'{n}\n' for n in sorted(set(defs.values()))))
print(f'closure_host: {len(set(defs.values()))} units, {len(defs)} functions; sdk {" ".join(sorted(f"{n}={sdk[n]}" for n in need_sdk))}')
