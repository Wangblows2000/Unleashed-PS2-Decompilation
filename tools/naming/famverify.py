#!/usr/bin/env python3
"""Re-verify a recorded family (analysis/matches/family_*.json) after its generated source was edited (renames).

Recompiles the generated source exactly as match_family.py step 4-5 does (one object, or one per instance with
-DFAMILY_INSTANCE=k for separate_tu families), compares every recorded instance against its original bytes with
the full symbol map (rule R6), and rewrites the evidence only if every instance that counted as a match still
does. Instance symbols are mapped through the applied names.
Usage: python3 tools/naming/famverify.py analysis/matches/family_X.json [...]
"""
import json, re, sys, tempfile
from pathlib import Path

R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools/scripts'))
import mwmatch                     # noqa: E402
import match_function as mf        # noqa: E402
import match_family as fam         # noqa: E402


_OVL = (None, {})


def overlay_names():
    """(module stem, func_<ADDR>) -> name, from config/symbols.txt lines written by tools/naming/apply_overlays.py."""
    global _OVL
    mt = mf.SYMBOLS.stat().st_mtime_ns
    if _OVL[0] == mt:
        return _OVL[1]
    out = {}
    for line in mf.SYMBOLS.read_text().splitlines():
        m = re.match(r'\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]{8});.*overlay naming \((\w+)\)', line)
        if m:
            out[(m.group(3), 'func_' + m.group(2).upper())] = m.group(1)
    _OVL = (mt, out)
    return out


def reverify(evp: Path) -> tuple[bool, str]:
    ev = json.loads(evp.read_text())
    src = R / ev['generated_source']
    symmap = mwmatch.load_symbol_map(mf.SYMBOLS)
    if getattr(fam, '_SYMS_MTIME', None) != mf.SYMBOLS.stat().st_mtime_ns:   # symbols.txt and class_map change together
        fam._NAMES = None
        fam._CLASSES = None
        fam._CDCC = None
        fam._SYMS_MTIME = mf.SYMBOLS.stat().st_mtime_ns
    results, bad = [], []
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        if not ev.get('separate_tu'):
            ok, log = mf.compile_to_object(src.resolve(), ev['compiler'], ev['flags'], td / 'f.o')
            if not ok:
                return False, 'compile failed: ' + log[:300]
        for it in ev['results']:
            obj = td / 'f.o'
            if ev.get('separate_tu'):
                obj = td / 'i.o'
                ok, log = mf.compile_to_object(src.resolve(), ev['compiler'],
                                               '%s -DFAMILY_INSTANCE=%d' % (ev['flags'], it['instance']), obj)
                if not ok:
                    return False, 'instance %d compile failed: %s' % (it['instance'], log[:300])
            base = it.get('symbol_addr', it.get('symbol'))       # address-based symbol as first recorded
            sym = fam.apply_names(base) if base else base
            if base and it['module'] != 'SLUS_218.46':
                sym = overlay_names().get((Path(it['module']).stem, base), sym)
            mod, addr, size = it['module'], int(it['function'], 16), it['size']
            try:
                comp = mwmatch.read_object(obj, sym)
            except ValueError as e:
                bad.append('%s %s' % (it['function'], e)); continue
            orig = fam.orig_bytes(mod, addr, size)
            r = mwmatch.compare(orig, comp, addr, symmap,
                                read_mem=lambda x, n, m=mod: mwmatch.read_image(R / 'orig' / m, x, n))
            if it['counts_as_match'] and not r.is_match:
                bad.append('%s %s %s' % (it['function'], r.category, (r.reasons or [''])[0]))
            n = dict(it)
            n.update({'symbol': sym, 'symbol_addr': base, 'category': r.category, 'symbols_verified': r.symbols_verified,
                      'counts_as_match': r.is_match,
                      'symbols': {k: '0x%08X' % v for k, v in sorted(r.symbols.items())},
                      'compiled_function_sha256': mwmatch.sha256(comp.code), 'reasons': r.reasons})
            results.append(n)
    if bad:
        return False, '; '.join(bad[:3])
    ev['results'] = results
    ev['generated_source_sha256'] = mwmatch.sha256(src.read_bytes())
    if (R / ev['template']).exists():           # some templates were never committed (generated source only)
        ev['template_sha256'] = mwmatch.sha256((R / ev['template']).read_bytes())
    ev['renamed_by'] = 'tools/naming/apply.py (re-verified by tools/naming/famverify.py)'
    evp.write_text(json.dumps(ev, indent=1) + '\n')
    return True, '%d instances' % len(results)


if __name__ == '__main__':
    rc = 0
    for a in sys.argv[1:]:
        ok, msg = reverify(Path(a))
        print(('ok ' if ok else 'FAIL ') + a + ' ' + msg)
        rc |= not ok
    sys.exit(rc)
