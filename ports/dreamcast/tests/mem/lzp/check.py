#!/usr/bin/env python3
"""tests/mem/lzp/run.sh: the bench's per-page hashes (serial) against the plain COLD.BIN image.
usage: check.py SERIAL PLAIN"""
import re, sys

def fnv(b):
    h = 2166136261
    for c in b:
        h = ((h ^ c) * 16777619) & 0xFFFFFFFF
    return h

ser, plain = sys.argv[1], open(sys.argv[2], 'rb').read()
ok = bad = 0
summary = ''
for ln in open(ser, encoding='latin1'):
    m = re.match(r'LZP p (\d+) cs \d+ us \d+ h ([0-9a-f]{8})', ln)
    if m:
        p = int(m.group(1)); pg = plain[p * 0x10000:(p + 1) * 0x10000]
        if fnv(pg) == int(m.group(2), 16): ok += 1
        else: bad += 1; print('page %d: hash mismatch' % p)
    if ln.startswith('LZP summary'): summary = ln.strip()
print(summary)
print('pages verified %d, mismatched %d' % (ok, bad))
sys.exit(0 if ok and not bad and summary else 1)
