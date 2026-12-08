#!/usr/bin/env python3
"""Census of the gamelink family-file mis-binding (FULLMMU NULL-read root cause, docs/MEMORY_FIT.md section 7).

tools/gamelink.py index() indexes a file by the address in its name (`_XXXXXXXX.cpp`) with instance None and skips the
per-instance markers of multi-instance family files (src/families/*.cpp with `#if FAMILY_INSTANCE == k` blocks). Such
a file, named after its template SEED address, is then compiled without -DFAMILY_INSTANCE. An undefined macro is 0
in `#if`, so the instance-0 body is built and exported under the SEED's name (static initialisers: __GLOBAL__sub_I_ is
renamed to func_<seed>). When the seed is not instance 0, the seed's real code never runs.

usage: family_census.py [ELF]   (ELF: linked game, e.g. build-snap/unleashed.elf, to mark linked addresses)
Replicates index() + srcs_for()[:1] (first candidate in os.walk order) for the decomp tree; force_bin/passthru/fp-bit
overrides of gamelink are not replicated (those addresses are translated from the binary instead: listed as such
when src/game/force_bin.txt names them)."""
import os, re, sys, struct, subprocess

PORT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
REPO = os.path.abspath(os.path.join(PORT, '..', '..'))
SRC = os.path.join(REPO, 'src')
ADDR_RE = re.compile(r'_([0-9A-F]{8})\.(cpp|c)$')
MARK_RE = re.compile(r'^/\* SLUS_218\.46 0x([0-9A-F]{8})', re.M)

def main():
    elf = sys.argv[1] if len(sys.argv) > 1 else None
    by_addr = {}
    for d, _, fs in os.walk(SRC):                     # same traversal and rules as gamelink index()
        for f in fs:
            m = ADDR_RE.search(f); p = os.path.join(d, f)
            if m: by_addr.setdefault(int(m.group(1), 16), []).append((p, None)); continue
            if '/families' in d and f.endswith('.cpp'):
                t = open(p, errors='replace').read(); per = '#if FAMILY_INSTANCE' in t
                for k, mm in enumerate(MARK_RE.finditer(t)):
                    by_addr.setdefault(int(mm.group(1), 16), []).append((p, k if per else None))
    force = set()
    fb = os.path.join(PORT, 'src', 'game', 'force_bin.txt')
    if os.path.exists(fb):
        force = {int(l.split()[0], 16) for l in open(fb) if l.strip() and not l.startswith('#')}
    linked = set()
    if elf:
        r = subprocess.run(['sh-elf-nm', '--defined-only', elf], capture_output=True, text=True).stdout
        linked = {int(m.group(1), 16) for m in re.finditer(r' T _func_([0-9A-F]{8})$', r, re.M)}
    orig = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
    sinit = {struct.unpack_from('<I', orig, a - 0xD0000 + 0x200)[0] for a in range(0x849AF0, 0x84A0F0, 4)}
    bad = []
    for a, lst in sorted(by_addr.items()):
        p, inst = lst[0]
        if inst is not None or '/families/' not in p: continue
        t = open(p, errors='replace').read()
        if '#if FAMILY_INSTANCE' not in t: continue
        marks = [int(m.group(1), 16) for m in MARK_RE.finditer(t)]
        if marks and marks[0] == a: continue          # seed is instance 0: the undefined macro picks the right body
        bad.append((a, p, marks, a in force, a in linked, a in sinit, [os.path.relpath(x, SRC) for x, _ in lst[1:]]))
    print('%-10s %-6s %-6s %-6s %-48s %s' % ('addr', 'sinit', 'linked', 'force', 'unit (compiled as instance 0)', 'instance-0 address / other candidates'))
    for a, p, marks, fo, li, si, others in bad:
        print('%08X   %-6s %-6s %-6s %-48s inst0=%s seed_in_file=%s others=%s' % (a, si, li, fo, os.path.relpath(p, SRC),
              '%08X' % marks[0] if marks else '-', a in marks, others))
    n_eff = sum(1 for b in bad if not b[3] and (b[4] or not elf))
    print('mis-bound seeds: %d (sinit %d); effective in the link (not force_bin, linked): %d' % (
        len(bad), sum(1 for b in bad if b[5]), n_eff))

if __name__ == '__main__':
    main()
