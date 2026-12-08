#!/usr/bin/env python3
"""softfp_wret.py FILE.cpp ADDR...  -- give the listed translated functions a 64-bit return (test-local model of the
wide-return translation proposed in src/prof/patches/softfp_abi.md): their definition returns u64 r_v0, and every
call site to them keeps the full 64-bit v0 instead of sign-extending its low word."""
import re, sys

path, addrs = sys.argv[1], sys.argv[2:]
s = open(path).read()
for a in addrs:
    f = 'func_' + a
    m = re.search(r'extern "C" u32 %s\(' % f, s)
    if m:   # the definition in this file
        start = m.start()
        end = s.find('\n}\n', start)
        body = s[start:end].replace('extern "C" u32 %s(' % f, 'extern "C" u64 %s(' % f, 1)
        body = body.replace('return (u32)r_v0;', 'return r_v0;')
        s = s[:start] + body + s[end:]
    # call sites: r_v0 = (u64)(s64)(s32)((u32 (*)(...))&func_X)(...)
    s = re.sub(r'r_v0 = \(u64\)\(s64\)\(s32\)\(\(u32 \(\*\)(\([^)]*\))\)&%s\)' % f,
               lambda m: 'r_v0 = (u64)((u64 (*)%s)&%s)' % (m.group(1), f), s)
open(path, 'w').write(s)
