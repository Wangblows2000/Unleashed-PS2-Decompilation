#!/usr/bin/env python3
"""Convert a -fdump-tree-gimple dump of tests/audit/eediv/sem.cpp (compiled by sh-elf-g++ with the eediv plugin) into
host C, so the exact sequence the plugin produced runs on the host (tests/audit/eediv/host_main.c).
Handles the constructs the pass emits: VIEW_CONVERT_EXPR<T>(x), ABS_EXPR <x>, __builtin_expect, SSA temporaries
(_N, assigned once -> __auto_type), dotted temporaries (a.0, D.123, iftmp.4), <D.N> labels and gotos.
usage: gimple2c.py sem.gimple out.c"""
import re, sys

def convert(text):
    out = ['#include <math.h>', '#include <string.h>',
           '#define VC(T, x) ({ __typeof__(x) vc_v = (x); T vc_r; _Static_assert(sizeof vc_v == sizeof vc_r, "vc"); '
           'memcpy(&vc_r, &vc_v, sizeof vc_r); vc_r; })']
    dbl = False
    for line in text.splitlines():
        s = line
        if s.startswith(';;') or not s.strip(): out.append(''); continue
        if re.match(r'^[A-Za-z_]', s): dbl = s.startswith('double')   # function header: real constants are float unless double
        if not dbl: s = re.sub(r'(?<![\w.])(\d+\.\d+e[+-]\d+)(?![\w.])', r'\1f', s)
        s = re.sub(r'<D\.(\d+)>', r'L\1', s)
        s = re.sub(r'\b([A-Za-z_]\w*)\.(\d+)\b', r'\1_\2', s)
        s = re.sub(r'VIEW_CONVERT_EXPR<([^>]+)>\(', r'VC(\1, ', s)
        s = re.sub(r'ABS_EXPR <([^>]+)>', r'__builtin_fabsf(\1)', s)
        s = re.sub(r'(?<![\w.])(?<!e[+-])(\d{10,})(?![\w.])', lambda m: m.group(1) + ('u' if int(m.group(1)) > 0x7FFFFFFF else ''), s)
        m = re.match(r'^(\s*)(L\d+):\s*$', s)
        if m: s = f'{m.group(1)}{m.group(2)}:;'
        m = re.match(r'^(\s*)(_\d+) = (.*;)$', s)
        if m: s = f'{m.group(1)}__auto_type {m.group(2)} = {m.group(3)}'
        out.append(s)
    return '\n'.join(out) + '\n'

if __name__ == '__main__':
    open(sys.argv[2], 'w').write(convert(open(sys.argv[1]).read()))
