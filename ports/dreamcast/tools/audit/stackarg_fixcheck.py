#!/usr/bin/env python3
"""The mwret stack-arg pass over every decomp unit that defines a function touching its incoming stack slots
(docs/ABI_AUDIT.md section 15): the objects stackarg_sweep.py --mwret built (build-abi/stackarg/dump_fix/**.o) are
scanned with stackarg_scan.py; any store into an incoming slot left is a row of build-abi/stackarg/fix_writers.tsv
(expected: none). Code size vs the linked build's object of the same unit -> fix_size.tsv + one summary line.
usage: python3 tools/audit/stackarg_fixcheck.py   (needs . ./env.sh)"""
import os, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
SA = os.path.join(PORT, 'build-abi', 'stackarg'); OBJ = os.path.join(PORT, 'build', 'game', 'obj')


def text(o):
    r = subprocess.run(['sh-elf-size', o], capture_output=True, text=True).stdout.splitlines()
    return int(r[1].split()[0]) if len(r) > 1 else None


def main():
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(SA, 'sweep_fix.tsv'))]
    left = []; sz = []; n = 0
    for p in rows:
        if len(p) < 5 or not p[3]: continue
        o = p[3][:-4] + '.o'
        if not os.path.exists(o): continue
        n += 1
        out = subprocess.run([sys.executable, os.path.join(HERE, 'stackarg_scan.py'), o], capture_output=True, text=True).stdout
        for l in out.splitlines():
            q = l.split('\t')
            w = [a for a in q[5].split(',') if a.startswith('W:')] if len(q) > 5 else []
            if w: left.append((p[0], q[0], ','.join(w)))
        rel = os.path.relpath(p[0], OBJ)
        base = os.path.join(OBJ, rel)
        sz.append((rel, text(base) if os.path.exists(base) else None, text(o)))
    with open(os.path.join(SA, 'fix_writers.tsv'), 'w') as f:
        f.write('# unit\tfunction\tstores into incoming slots left with the stack-arg pass\n')
        for r in left: f.write('\t'.join(r) + '\n')
    with open(os.path.join(SA, 'fix_size.tsv'), 'w') as f:
        for r in sz: f.write('\t'.join(map(str, r)) + '\n')
    both = [(a, b) for _, a, b in sz if a is not None and b is not None]
    print(f'stackarg_fixcheck: {n} units, {len(left)} functions still storing; text {sum(a for a, _ in both)} -> '
          f'{sum(b for _, b in both)} bytes over {len(both)} units with a linked object')


if __name__ == '__main__':
    main()
