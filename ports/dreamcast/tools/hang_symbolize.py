#!/usr/bin/env python3
"""Symbolize a hang report (src/platform/dc_hwwatch.c) with the release ELF.

    python3 tools/hang_symbolize.py build/unleashed.elf report.txt     # or the report text on stdin

The report is typed from a photo of the console screen or copied from serial. Call-chain entries are raw: 6 hex
digits = 0x8Cxxxxxx (.text), "c" + 6 = 0x40xxxxxx (.cold), "o" + 6 = 0x60xxxxxx (overlay window, not in the ELF);
wait objects and serial "HANG thread" lines carry full 8-digit addresses. Every line is echoed, followed by the
symbol of each token that falls inside a symbol (text within 64 KiB, data within 4 KiB of its start)."""
import bisect, os, re, subprocess, sys


def load_syms(elf):
    nm = os.environ.get('NM', 'sh-elf-nm')
    if not any(os.access(os.path.join(p, nm), os.X_OK) for p in os.environ.get('PATH', '').split(':')):
        for cand in ('/opt/toolchains/dc/sh-elf/bin/sh-elf-nm',):
            if os.access(cand, os.X_OK):
                nm = cand
    out = subprocess.run([nm, '-n', '-S', '--defined-only', elf], capture_output=True, text=True, check=True).stdout
    syms = []
    for ln in out.splitlines():
        p = ln.split()
        if len(p) == 4:
            a, sz, t, n = int(p[0], 16), int(p[1], 16), p[2], p[3]
        elif len(p) == 3:
            a, sz, t, n = int(p[0], 16), 0, p[1], p[2]
        else:
            continue
        if t in 'TtWwDdBbRr':
            syms.append((a, sz, t, n[1:] if n.startswith('_') else n))
    syms.sort()
    return syms, [s[0] for s in syms]


def lookup(syms, keys, a):
    i = bisect.bisect_right(keys, a) - 1
    if i < 0:
        return None
    s = syms[i]
    off = a - s[0]
    lim = s[1] if s[1] else (0x10000 if s[2] in 'TtWw' else 0x1000)
    return f'{s[3]}+{off:#x}' if off < max(lim, 1) else None


TOK = re.compile(r'(?<![0-9a-zA-Z])([co]?)([0-9a-f]{6}|[0-9a-f]{8})(?![0-9a-zA-Z])')


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    syms, keys = load_syms(sys.argv[1])
    text = open(sys.argv[2]).read() if len(sys.argv) > 2 else sys.stdin.read()
    for ln in text.splitlines():
        print(ln)
        res = []
        for m in TOK.finditer(ln.lower()):
            pre, h = m.group(1), m.group(2)
            v = int(h, 16)
            if len(h) == 6:
                a = {'': 0x8C000000, 'c': 0x40000000, 'o': 0x60000000}[pre] | v
            elif pre:
                continue
            else:
                a = v
            if pre == 'o':
                res.append(f'{pre}{h}=overlay {a:#010x}')
                continue
            s = lookup(syms, keys, a)
            if s:
                res.append(f'{pre}{h}={s}')
        if res:
            print('    ' + '  '.join(res))


if __name__ == '__main__':
    main()
