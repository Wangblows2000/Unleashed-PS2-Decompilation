#!/usr/bin/env python3
"""tools/check_cache_maint.py -- host check (seconds) for SH-4 operand-cache maintenance around DMA (docs/COMPATIBILITY.md
"hw-cache"). Flycast models no SH-4 cache, so a missing write-back before a DMA or a no-op write-back passes every
emulator gate and only corrupts on a console. Exit 1 on a violation (tools/gates.sh fails the build).

Rules (comments are stripped first; src/game/ is generated and skipped):
 1. No whole-cache write-back through the OC address array: KOS dcache_wback_all() / arch_dcache_wback_all() and any
    associative (A=1) cache-array address 0xF4000008 / 0xF0000008. With MMUCR.AT=1 the SH-4 translates the written tag
    through the UTLB (SH7750 manual, 4.6 memory-mapped cache), so nothing is written back here. Use dc_dcache_purge_all().
 2. KOS range write-backs (dcache_wback_range / dcache_flush_range / arch_dcache_wback_range) fall back to rule 1's
    wback_all at >= 65560 bytes: the size must be a literal below that, a sizeof, DC_VM_FRAME, or the line carries a
    `cache-ok: <reason>` comment.
 3. Hardware DMA starters only in their owners, which write back / purge the exact range first:
    pvr_dma_transfer, spu_dma_transfer, g2_dma_transfer, pvr_txr_load_dma, pvr_dma_load_ta, pvr_dma_load_txr ->
    src/dma/dc_dma.c (dc_dma_wback in submit); cdrom_read_sectors_ex -> src/platform/dc_disc.c (KOS invalidates P1
    destinations; P0 destinations go through dc_dma_purge).
"""
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = os.path.join(ROOT, 'src')
EXTS = ('.c', '.h', '.S', '.s', '.cpp', '.inl')

FORBID = re.compile(r'\b(?:arch_)?dcache_wback_all\b|\b0x[fF][04]000008\b')
RANGE = re.compile(r'\b(?:arch_)?dcache_(?:wback|flush)_range\s*\(')
OWNERS = {
    'src/dma/dc_dma.c': re.compile(r'\b(?:pvr_dma_transfer|spu_dma_transfer|g2_dma_transfer|pvr_txr_load_dma|pvr_dma_load_ta|pvr_dma_load_txr)\s*\('),
    'src/platform/dc_disc.c': re.compile(r'\bcdrom_read_sectors_ex\s*\('),
}
KOS_THRESHOLD = 65560


def strip_comments(text):
    """C comments -> spaces (newlines kept, so line numbers stay); string literals untouched."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            out.append(text[i:j + 1]); i = j + 1
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2); j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j])); i = j
        elif text.startswith('//', i):
            j = text.find('\n', i); j = n if j < 0 else j
            out.append(' ' * (j - i)); i = j
        else:
            out.append(c); i += 1
    return ''.join(out)


def call_args(code, start):
    """text between the '(' that ends the match at `start` and its closing ')'."""
    depth, i = 1, start
    while i < len(code) and depth:
        depth += {'(': 1, ')': -1}.get(code[i], 0); i += 1
    return code[start:i - 1]


def size_ok(arg):
    a = arg.strip()
    if 'sizeof' in a or re.fullmatch(r'DC_VM_FRAME', a):
        return True
    m = re.fullmatch(r'(0[xX][0-9a-fA-F]+|\d+)[uUlL]*', a)
    return bool(m) and int(m.group(1), 0) < KOS_THRESHOLD


def main():
    bad = []
    for d, dirs, files in os.walk(SRC):
        rel_d = os.path.relpath(d, ROOT).replace(os.sep, '/')
        if rel_d == 'src/game' or rel_d.startswith('src/game/'):
            dirs[:] = []; continue
        for f in files:
            if not f.endswith(EXTS):
                continue
            rel = f'{rel_d}/{f}'
            raw = open(os.path.join(d, f), encoding='utf-8', errors='replace').read()
            code = strip_comments(raw)
            raw_lines = raw.split('\n')
            line = lambda pos: code.count('\n', 0, pos) + 1
            for m in FORBID.finditer(code):
                bad.append(f'{rel}:{line(m.start())}: whole-cache write-back via the OC address array ({m.group(0)}): '
                           'a no-op with the MMU on; use dc_dcache_purge_all()')
            for m in RANGE.finditer(code):
                args = call_args(code, m.end())
                parts = [p for p in re.split(r',(?![^()]*\))', args)]
                ln = line(m.start())
                if len(parts) == 2 and size_ok(parts[1]):
                    continue
                if 'cache-ok:' in raw_lines[ln - 1]:
                    continue
                bad.append(f'{rel}:{ln}: {m.group(0).strip("( ")} size `{args.strip()}` may reach KOS wback_all (>= {KOS_THRESHOLD}): '
                           'bound it, or mark the line `cache-ok: <reason>`')
            for owner, pat in OWNERS.items():
                if rel == owner:
                    continue
                for m in pat.finditer(code):
                    bad.append(f'{rel}:{line(m.start())}: {m.group(0).strip("( ")} outside {owner} (no write-back / purge of its range)')
    for b in bad:
        print('CACHE-MAINT:', b)
    print(f'check_cache_maint: {len(bad)} violation(s)')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
