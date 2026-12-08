"""Original-binary call-site classifier for the ABI audit (needs rabbitizer: ~/src/venv/bin/python).

classify(F, G, regs) -> {reg: outcome} for every `jal G` (or `j G` tail call) inside function F's extent, merged over
sites and paths: what the ORIGINAL caller F holds in each argument register at the call:
  'set'       F writes the register before the call on some path (an argument the decomp call omits),
  'incoming'  F's own incoming value reaches the call unmodified on some path (true MIPS pass-through),
  'clobbered' every path crosses an earlier call (the register holds whatever that callee left: garbage in the
              original as well, so dropping it on SH-4 changes nothing observable),
  'nosite'    no jal/j to G in F (inlined differently, called through a thunk or pointer).
Priority when paths disagree: set > incoming > clobbered."""
import os, sys, bisect
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import argmask as A   # decode / use_def only (read-only import)

_FA = None; _DEC = {}
COND = A.COND


def funcs():
    global _FA
    if _FA is None:
        _FA = sorted(int(l, 16) for l in open(os.path.join(PORT, 'build-abi', 'funcaddrs.txt')) if l.strip())
    return _FA


def dec(pc):
    if pc not in _DEC:
        try: mn, ops, t = A.decode(pc)
        except Exception: mn, ops, t = '?', [], None
        u, d = A.use_def(mn, ops) if mn != '?' else (0, 0)
        _DEC[pc] = (mn, ops, t, d)
    return _DEC[pc]


def extent(f):
    fa = funcs(); k = bisect.bisect_right(fa, f)
    end = fa[k] if k < len(fa) else f + 0x400
    # a jr ra + delay slot before the next inventory start ends the function; fragments after it belong to F only
    # when F branches there (kept: inventory starts can split one MW function)
    return f, min(end, f + 0x10000, A.TEXT_END)


def cfg(f):
    lo, hi = extent(f)
    preds = {}   # node -> list of (pred node, is_return_edge)
    def add(a, b, ret=False):
        if lo <= b < hi: preds.setdefault(b, []).append((a, ret))
    pc = lo; calls = []
    while pc < hi:
        mn, ops, t, d = dec(pc)
        if mn in COND or mn in ('j', 'b', 'jal', 'jr', 'jalr') or t is not None:
            ds = pc + 4
            add(pc, ds)
            if mn in ('jal', 'jalr'):
                add(ds, pc + 8, ret=True); calls.append((pc, mn, t))
            elif mn in ('j', 'b'):
                if t is not None: add(ds, t)
                if mn == 'j': calls.append((pc, mn, t))
            elif mn == 'jr': pass
            else:
                if t is not None: add(ds, t)
                add(ds, pc + 8)
            pc += 8; continue
        add(pc, pc + 4); pc += 4
    return lo, hi, preds, calls


def writes(pc, reg):
    return bool(dec(pc)[3] & A.BIT.get(reg, 0))


def classify(f, g, regs):
    lo, hi, preds, calls = cfg(f)
    sites = [pc for pc, mn, t in calls if t == g]
    if not sites: return {r: 'nosite' for r in regs}
    out = {}
    rank = {'set': 3, 'incoming': 2, 'clobbered': 1}
    for r in regs:
        best = None
        for s in sites:
            res = set()
            if writes(s + 4, r): res.add('set')
            else:
                st = [(s, False)]; seen = set()
                while st:
                    x, _ = st.pop()
                    for p, ret in preds.get(x, ()):
                        if ret: res.add('clobbered'); continue   # value at x comes back from a callee
                        if (p, ret) in seen: continue
                        seen.add((p, ret))
                        if writes(p, r): res.add('set'); continue
                        st.append((p, ret))
                    if x == lo: res.add('incoming')
            o = max(res, key=lambda k: rank[k]) if res else 'clobbered'
            if best is None or rank[o] > rank[best]: best = o
        out[r] = best
    return out
