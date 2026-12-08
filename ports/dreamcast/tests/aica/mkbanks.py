#!/usr/bin/env python3
"""mkbanks.py OUT.S ROOT name=file.dat ...  -> .incbin assembly embedding SE banks (first match of ROOT/file,
ROOT/*/file, ROOT/*/*/file in sorted order; the extraction tree is too large to walk)."""
import glob, os, sys
out, root, pairs = sys.argv[1], sys.argv[2], sys.argv[3:]
with open(out, 'w') as o:
    o.write('.section .rodata\n')
    for p in pairs:
        name, f = p.split('=')
        hits = []
        for pat in (f, '*/' + f, '*/*/' + f):
            hits = sorted(glob.glob(os.path.join(root, pat)))
            if hits:
                break
        if not hits:
            sys.exit('mkbanks: %s not found under %s' % (f, root))
        o.write('.balign 32\n.global _%s\n_%s:\n.incbin "%s"\n.global _%s_end\n_%s_end:\n' % (name, name, os.path.abspath(hits[0]), name, name))
