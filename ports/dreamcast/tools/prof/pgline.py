#!/usr/bin/env python3
"""The game disc's pager line in readable form: pgline.py LOG [--total]
"pg" + hex numbers, one line every 2 s (src/mem/dc_vmem.c raw_line, dc_cold.c dc_cold_raw). Printed: what each total grew by since the line
before (--total: the totals), and the values that are a state as they are. A line cut or mixed with other text is counted and left out."""
import re, sys
# name, 1 = total since the start, 0 = now
F = [('ms', 0), ('stored', 1), ('restored', 1), ('codec_us', 1), ('file_drop', 1), ('file_reread', 1), ('reread_us', 1), ('reread_max_us', 0), ('fault_waits', 1),
     ('frames_free', 0), ('store_frames', 0), ('store_vram_used', 0), ('store_vram_blocks', 0), ('bg_evict', 1), ('raw_slots', 0), ('raw_held', 0), ('raw_from_code', 1),
     ('code_disc', 1), ('code_disc_us', 1), ('code_cache_hit', 1), ('code_slots', 0), ('file_cache_hit', 1), ('file_cache_miss', 1), ('phase', 0)]
def parse(text):
    good, bad = [], 0
    for l in text.splitlines():
        if not l.startswith('pg '): continue
        w = l.split()[1:]
        if len(w) == len(F) and all(re.fullmatch('[0-9a-f]{1,8}', x) for x in w): good.append([int(x, 16) for x in w])
        else: bad += 1
    return good, bad
def rows(good, total=False):
    last = None
    for v in good:
        if last and v[0] < last[0]: last = None      # started again
        yield [x if total or not t else x - last[i] & 0xFFFFFFFF if last else x for i, (x, (n, t)) in enumerate(zip(v, F))]
        last = v
if __name__ == '__main__':
    good, bad = parse(open(sys.argv[1], errors='replace').read())
    for r in rows(good, '--total' in sys.argv):
        print('%8.1f s %-5s ' % (r[0] / 1000, ('else', 'play', 'after')[min(r[-1], 2)]) + ' '.join('%s %d' % (n, x) for (n, t), x in list(zip(F, r))[1:-1] if x))
    print('%d lines, %d damaged' % (len(good), bad), file=sys.stderr)
