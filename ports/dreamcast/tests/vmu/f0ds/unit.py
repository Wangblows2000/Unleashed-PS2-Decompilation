#!/usr/bin/env python3
"""f0_read_after() cases (float result of a call read in the delay slot of the next branch / call).
usage: unit.py MIPS2C.py   exit 1 on a wrong answer"""
import importlib.util, sys
spec = importlib.util.spec_from_file_location('m2c', sys.argv[1]); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
CASES = [   # (asm after `jal/jalr` + its delay slot, expected f0_read_after)
    ('jal func_001EC4E0\nmov.s $f12, $f0', True),          # MAutoSave func_004FAB60: dt handed to /60 in the slot
    ('beqz v0, L1\nswc1 $f0, 0x28(s3)\nL1:\nnop', True),    # store of the result in a branch delay slot
    ('b L1\nmov.s $f20, $f0\nL1:\nnop', True),
    ('jal func_001EC4E0\nnop\nmov.s $f12, $f0', False),     # read after the NEXT call: that call's result
    ('jal func_001EC4E0\nmov.s $f0, $f2', False),           # slot overwrites f0
    ('mov.s $f12, $f0\njal func_001EC4E0\nnop', True),       # plain read (unchanged rule)
    ('mtc1 zero, $f0\nbeqz v0, L1\nmov.s $f12, $f0\nL1:\nnop', False),   # f0 written first
]
bad = 0
for k, (tail, want) in enumerate(CASES):
    txt = 'extern "C" asm void t(void) {\njalr ra, t9\nnop\n' + tail + '\njr ra\nnop\n}\n'
    body = m.parse(txt)[0][1]
    got = m.f0_read_after(body, 0)
    print('%s case %d: f0_read_after = %s (want %s)  %s' % ('ok  ' if got == want else 'FAIL', k, got, want, tail.replace('\n', ' ; ')))
    bad += got != want
sys.exit(1 if bad else 0)
