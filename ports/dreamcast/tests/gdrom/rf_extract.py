#!/usr/bin/env python3
"""Extracts the Dreamcast-only page re-read block of src/platform/cri_adxf_dc.c (RF_* constants, rf_read .. rf_tc_fill
and refill_page) for the host test tests/gdrom/host_rf.c, so the test runs the shipped code itself.
usage: rf_extract.py cri_adxf_dc.c OUT.inc"""
import sys
src = open(sys.argv[1]).read().split('\n')
def find(prefix, start=0):
    for i in range(start, len(src)):
        if src[i].startswith(prefix): return i
    raise SystemExit('rf_extract: %r not found' % prefix)
a = find('#define RF_RAW'); b = find('/* Re-read attribution', a)
c = find('static int refill_page(uint8_t *dst, uint32_t sa, uint32_t sb, uint32_t eoff, uint8_t *t1, uint8_t *t2) {', b)
d = find('}', c)
body = [l for l in src[a:b] if not l.startswith('#ifdef') and not l.startswith('#endif') and not l.startswith('#else')
        and not l.startswith('typedef char rf_ctx_fits')]
# host pointers make dc_inflate_ctx larger than the SH-4's 8 KiB slot: the host test puts it after the page (t2 is
# RF_PAGE + sizeof(dc_inflate_ctx) there); offsets of everything else unchanged
body = [('#define RF_CTX  RF_PAGE' if l.startswith('#define RF_CTX') else l) for l in body]
open(sys.argv[2], 'w').write('\n'.join(body + src[c:d + 1]) + '\n')
