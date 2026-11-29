"""Retarget a matched single to a masked twin (same code, different addresses) and verify it.

Usage (repo root): python3 -I tools/session/retarget.py MODA ADDRA MODB ADDRB [--record]
Reads A's evidence (relocations + symbol addresses), computes the address each relocation resolves to in
B's original bytes, rewrites 8-hex-digit address names in A's source (identifier suffixes only), writes
src/twins/t_<B module stem>_func_<B>.cpp and runs match_function.py on B. Exit 0 iff B matches.
Batch: python3 -I tools/session/retarget.py --batch PAIRS.json [--record]  (list of [modB,addrB,size,modA,addrA])
"""
import glob, json, re, struct, subprocess, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools' / 'scripts'))
import mwmatch
GP = 0x00877F70
EV = {}


def evidence_index():
    if EV:
        return EV
    for p in glob.glob(str(R / 'analysis/matches/*.json')):
        e = json.load(open(p))
        if 'results' in e or not e.get('counts_as_match'):
            continue
        EV[(e.get('module', 'SLUS_218.46'), int(e['function'], 16))] = e
    return EV


def sx(v):
    return v - 0x10000 if v & 0x8000 else v


def resolve(code, relocs):
    """value of each relocation in code; HI16 paired with the next LO16 of the same symbol."""
    w = lambda o: struct.unpack_from('<I', code, o)[0]
    out = {}
    pend = {}
    for r in relocs:
        o = int(r['offset'], 16); t = r['type']; s = r['symbol']
        if t == 'R_MIPS_26':
            out.setdefault(s, set()).add(('26', (w(o) & 0x3FFFFFF) << 2))
        elif t == 'R_MIPS_HI16':
            pend[s] = w(o) & 0xFFFF
        elif t == 'R_MIPS_LO16':
            if s in pend:
                out.setdefault(s, set()).add(('hl', ((pend[s] << 16) + sx(w(o) & 0xFFFF)) & 0xFFFFFFFF))
        elif t == 'R_MIPS_GPREL16':
            out.setdefault(s, set()).add(('gp', (GP + sx(w(o) & 0xFFFF)) & 0xFFFFFFFF))
        else:
            return None
    return out


def run(moda, a, modb, b, size, record):
    e = evidence_index().get((moda, a))
    if not e:
        return 'noev'
    ca = mwmatch.original_bytes(R / 'orig' / moda, a, e['size'])
    cb = mwmatch.original_bytes(R / 'orig' / modb, b, size)
    va, vb = resolve(ca, e['relocations']), resolve(cb, e['relocations'])
    if va is None or vb is None:
        return 'reloc'
    m = {a: b}
    for s, vals in va.items():
        if s not in e['symbols']:
            continue
        sa = int(e['symbols'][s], 16)
        da = {k: v for k, v in vals}; db = {k: v for k, v in vb.get(s, set())}
        for k in da:
            if k in db:
                nb = sa + (db[k] - da[k])
                if m.get(sa, nb) != nb:
                    return 'conflict'
                m[sa] = nb
    src = (R / e['inputs']['source']).read_text()
    def sub(t):
        return re.sub(r'(?<=_)([0-9A-Fa-f]{8})(?![0-9A-Fa-f])',
                      lambda x: '%08X' % m[int(x.group(1), 16)] if int(x.group(1), 16) in m else x.group(1), t)
    out = R / 'src' / 'twins' / ('t_%s_func_%08X.cpp' % (Path(modb).stem.replace('.', '_'), b))
    out.parent.mkdir(exist_ok=True)
    out.write_text(sub(src))
    sym = e.get('symbol') or ''
    cmd = [sys.executable, str(R / 'tools/scripts/match_function.py'), str(out.relative_to(R)), '0x%08X' % b, str(size),
           '--module', modb, '--flags=' + e['inputs']['flags'], '--compiler', e['inputs']['compiler']]
    if sym and not sym.startswith('func_'):
        cmd += ['--symbol', sub(sym)]
    if record:
        cmd.append('--record')
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=R)
    if r.returncode != 0:
        out.unlink()
        return 'fail'
    return 'ok'


if __name__ == '__main__':
    rec = '--record' in sys.argv
    args = [x for x in sys.argv[1:] if x != '--record']
    if args[0] == '--batch':
        res = {}
        for modb, b, size, moda, a in json.load(open(args[1])):
            k = run(moda, int(a, 16), modb, int(b, 16), size, rec)
            res[k] = res.get(k, 0) + 1
            print(k, modb, b, flush=True)
        print(res)
    else:
        moda, a, modb, b = args[:4]
        print(run(moda, int(a, 16), modb, int(b, 16), int(args[4]) if len(args) > 4 else
                  evidence_index()[(moda, int(a, 16))]['size'], rec))
