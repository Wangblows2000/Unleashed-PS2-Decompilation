#!/usr/bin/env python3
"""coldcross.py ELF: functions in .cold (0x40000000..__cold_end) that straddle a 64 KiB page boundary (coldsplit.py
places none: see its docstring). Prints them; exit 1 if any function of 64 KiB or less straddles."""
import sys, subprocess

def main():
    elf = sys.argv[1]
    lo, hi, funcs = 0x40000000, None, []
    for l in subprocess.run(['sh-elf-nm', '-S', '-n', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[2] == '__cold_end': hi = int(p[0], 16)
        if len(p) == 4 and p[2] in 'Tt': funcs.append((int(p[0], 16), int(p[1], 16), p[3]))
    if hi is None: sys.exit('coldcross: no __cold_end in %s' % elf)
    bad = [(a, n, name) for a, n, name in funcs if lo <= a < hi and n and (a >> 16) != ((a + n - 1) >> 16)]
    small = [b for b in bad if b[1] <= 0x10000]
    for a, n, name in bad[:20]: print('coldcross: %s %#x size %d crosses page %d -> %d' % (name, a, n, (a - lo) >> 16, (a + n - 1 - lo) >> 16))
    print('coldcross: %d functions in .cold, %d straddle a 64 KiB page (%d of them <= 64 KiB)' %
          (sum(1 for a, _, _ in funcs if lo <= a < hi), len(bad), len(small)))
    sys.exit(1 if small else 0)

if __name__ == '__main__':
    main()
