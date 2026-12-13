#!/usr/bin/env python3
"""Array-cookie ABI audit: decomp units whose GCC `delete[]` / `new T[]` of a class with a non-trivial destructor
uses GCC's array cookie (element count in the word before the array, element size = the decomp's sizeof) on arrays
the game builds and frees with the MW runtime layout.

MW __construct_new_array 0x00539830 (block, ctor, dtor, size, n) stores {size, n, dtor} at block+0/+4/+8 and returns
block+16; __destroy_new_array 0x00539630 reads that header and frees block. GCC's delete[] p of such a class reads the
count at p-4 (= block+12, never written by MW: garbage) and destroys p[count-1]..p[0] with the decomp's (usually wrong)
sizeof, then frees p-4 (an interior pointer) through operator delete. Seen: CNutsScenario (0x0038DEE0), array from
__construct_new_array(cnt * 0x60 + 0x10, ..., 0x60, cnt) in CNutsScenario_vfunc00: block+12 garbage -> element
0x05FEED0C -> FAULT in CVector_Destruct75 at the night-stage scenario teardown (b58 n3c; latent since the decomp
was linked: b57a freed block+12 with a zero count). GCC new T[] the other way round (cookie at p-4, MW destroy reads
p-16) is the same class. POD element types have no cookie on either side and are not reported.

Source level (the unit's own declarations): delete[] EXPR -> the pointee type of EXPR's last identifier (declared
`T* name`; a template parameter -> every instantiation `Tmpl<Arg>` in the unit); new T[...] -> T. A type is
non-trivially destructible when its struct/class body declares a destructor, or a base / member type is (recursive,
types defined in the unit). Owners (the unit's public functions) go to src/game/force_bin.txt (translated from the
binary: the MW runtime calls are kept exactly).
Output: build-abi/array_cookie.tsv, build-abi/array_cookie.txt (owner addresses).
usage: ~/src/venv/bin/python tools/audit/array_cookie.py"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import abi_link as L

DEL = re.compile(r'\bdelete\s*\[\s*\]\s*([^;]+);')
NEW = re.compile(r'\bnew\s+([A-Za-z_][\w:]*)\s*\[')


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', t)


def bodies(t):
    """struct/class name -> (bases, body) for every definition in the unit (first wins)"""
    out = {}
    for m in re.finditer(r'\b(?:struct|class)\s+([A-Za-z_]\w*)\s*(?::\s*([^{;]+))?\{', t):
        i, depth = m.end(), 1
        while i < len(t) and depth:
            depth += {'{': 1, '}': -1}.get(t[i], 0); i += 1
        bases = [re.sub(r'\b(public|private|protected|virtual)\b', '', b).strip() for b in (m.group(2) or '').split(',') if b.strip()]
        out.setdefault(m.group(1), (bases, t[m.end():i - 1]))
    return out


def nontrivial(name, defs, seen=None):
    seen = seen or set()
    if name in seen or name not in defs: return False
    seen.add(name)
    bases, body = defs[name]
    if re.search(r'~\s*' + re.escape(name) + r'\s*\(', body) or re.search(r'virtual\s+~', body): return True
    if any(nontrivial(re.sub(r'<.*', '', b), defs, seen) for b in bases): return True
    for m in re.finditer(r'^\s*([A-Za-z_]\w*)(?:<[^;>]*>)?\s+[A-Za-z_]\w*\s*(?:\[[^\]]*\])?\s*;', body, re.M):   # by-value members
        if nontrivial(m.group(1), defs, seen): return True
    return False


def elem_types(expr, t, defs):
    """candidate element types of delete[] EXPR"""
    ids = re.findall(r'[A-Za-z_]\w*', expr)
    if not ids: return []
    name = ids[-1]
    out = []
    for m in re.finditer(r'\b([A-Za-z_][\w:]*)\s*\*\s*(?:&\s*)?' + re.escape(name) + r'\b', t):
        ty = m.group(1)
        if ty in ('const', 'return', 'delete'): continue
        tm = None
        for tp in re.finditer(r'template\s*<\s*(?:class|typename)\s+' + re.escape(ty) + r'\s*>\s*(?:struct|class)\s+(\w+)', t):
            tm = tp.group(1)
            out += re.findall(r'\b' + re.escape(tm) + r'\s*<\s*([A-Za-z_]\w*)\s*>', t)
        if not tm: out.append(ty)
    return sorted(set(out))


def main():
    lk = L.Link()
    rows, owners = [], set()
    for o in lk.objs:
        if lk.kind(o) != 'decomp': continue
        src = lk.units.get(o, (None,))[0]
        if not src or not os.path.exists(src): continue
        raw = open(src, errors='replace').read()
        if 'delete' not in raw and 'new' not in raw: continue
        t = strip_comments(raw)
        defs = bodies(t)
        hits = []
        for m in DEL.finditer(t):
            for ty in elem_types(m.group(1), t, defs):
                if nontrivial(ty, defs): hits.append(('delete[]', m.group(1).strip(), ty))
        for m in NEW.finditer(t):
            ty = m.group(1)
            if nontrivial(ty, defs): hits.append(('new[]', ty, ty))
        if not hits: continue
        addrs = sorted(lk.unit_addrs(o))
        for a in addrs: owners.add(a)
        for h in hits:
            rows.append((addrs, h, os.path.relpath(src, os.path.join(L.PORT, '..', '..', 'src'))))
    os.makedirs(os.path.join(L.PORT, 'build-abi'), exist_ok=True)
    with open(os.path.join(L.PORT, 'build-abi', 'array_cookie.tsv'), 'w') as f:
        f.write('owners\top\texpr\telement\tunit\n')
        for addrs, h, s in rows: f.write('%s\t%s\t%s\t%s\t%s\n' % (' '.join('%08X' % a for a in addrs), h[0], h[1], h[2], s))
    with open(os.path.join(L.PORT, 'build-abi', 'array_cookie.txt'), 'w') as f:
        for a in sorted(owners): f.write('%08X\n' % a)
    for addrs, h, s in rows: print('%s  %s %s (element %s, non-trivial destructor: GCC cookie)  %s' % (' '.join('%08X' % a for a in addrs), h[0], h[1], h[2], s))
    print('array_cookie: %d site(s), %d owner(s)' % (len(rows), len(owners)))


if __name__ == '__main__':
    main()
