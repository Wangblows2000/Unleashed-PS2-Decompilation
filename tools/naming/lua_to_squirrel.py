#!/usr/bin/env python3
"""One-off correction: the scripting VM is Squirrel 2.1.2 + SqPlus, not Lua/LuaPlus (evidence: strings
"Squirrel 2.1.2 stable" at 0x007AAF40 and "SquirrelPlus" at 0x007D2948; Squirrel object-type tags in the code).
Renames Lua-flavoured identifiers/comments and template/family/evidence file stems, then re-verifies every
changed source (match_function.py --record) and family (tools/naming/famverify.py). Code generation is unaffected:
lua_State is only a C struct tag (no compiled symbol contains it).
"""
import json, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import famverify                   # noqa: E402

R = Path(__file__).resolve().parents[2]
WORDS = [(r'\blua_State\b', 'SQVM'), (r'\blua_CFunction\b', 'SQFUNCTION'), (r'\blua_gettop-like', 'sq_gettop-like'),
         (r'\bluaL_error-like', 'sq_throwerror-like'), (r'\bLuaPlus LPCD\b', 'SqPlus'), (r'\bLuaPlus\b', 'SqPlus'),
         (r'\bLPCD\b', 'SqPlus dispatch'), (r'\bLua\b', 'Squirrel')]


def stem_new(stem):
    return stem.replace('lua2', 'sq2').replace('lua', 'sq').replace('lpcd', 'sqplus')


def main():
    moves = {}
    for d in ('src/templates', 'src/families'):
        for p in sorted((R / d).iterdir()):
            if re.search(r'lua|lpcd', p.stem):
                moves[p] = p.with_name(stem_new(p.stem) + p.suffix)
    for a, b in moves.items():
        assert not b.exists(), b
        subprocess.run(['git', 'mv', str(a.relative_to(R)), str(b.relative_to(R))], cwd=R, check=True)
    relmap = {str(a.relative_to(R)): str(b.relative_to(R)) for a, b in moves.items()}
    changed = set(moves.values())
    for p in (R / 'src').rglob('*'):
        if p.suffix not in ('.c', '.cpp', '.h'):
            continue
        t = p.read_text(errors='replace')
        s = t
        for a, b in relmap.items():
            s = s.replace(a, b)
        for rx, rep in WORDS:
            s = re.sub(rx, rep, s)
        if s != t:
            p.write_text(s)
            changed.add(p)
    fams, singles = [], []
    for evp in sorted((R / 'analysis/matches').glob('*.json')):
        e = json.loads(evp.read_text())
        if 'generated_source' in e:
            g = relmap.get(e['generated_source'], e['generated_source'])
            if g != e['generated_source'] or (R / g) in changed:
                e['generated_source'] = g
                e['template'] = relmap.get(e['template'], e['template'])
                new = evp.with_name('family_%s.json' % Path(e['template']).stem)
                if new != evp:
                    subprocess.run(['git', 'mv', str(evp.relative_to(R)), str(new.relative_to(R))], cwd=R, check=True)
                new.write_text(json.dumps(e, indent=1) + '\n')
                fams.append(new)
        elif R / e.get('inputs', {}).get('source', '-') in changed and e.get('counts_as_match'):
            singles.append(e)
    fails = []
    for f in fams:
        ok, msg = famverify.reverify(f)
        if not ok:
            fails.append('%s %s' % (f.name, msg))
    for e in singles:
        i = e['inputs']
        r = subprocess.run([sys.executable, 'tools/scripts/match_function.py', i['source'], e['function'], str(e['size']),
                            '--module', e.get('module', 'SLUS_218.46'), '--compiler', i['compiler'],
                            '--flags=' + i['flags'], '--record'] + (['--symbol', e['symbol']] if e.get('symbol') else []),
                           cwd=R, capture_output=True, text=True)
        if r.returncode:
            fails.append('%s %s' % (e['function'], (r.stdout + r.stderr).strip().splitlines()[-1:]))
    print('moved %d files, edited %d sources, re-verified %d families + %d functions, failures %d'
          % (len(moves), len(changed), len(fams), len(singles), len(fails)))
    for x in fails:
        print('FAIL', x)
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
