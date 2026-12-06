#!/usr/bin/env python3
"""Name family instances from per-template naming patterns (deterministic given analysis/naming/template_patterns.csv).

template_patterns.csv (template, pattern, confidence, evidence) holds one reviewed pattern per family template
whose instances are plain functions (`// SYMBOL: func_@SELF@`). A pattern is identifier text with {Ak} fields =
the identifier an instance uses for placeholder @Ak@ (a class or function name). Each instance block of the
generated source is matched against the template (placeholders, address names and integers as wildcards) to
recover its {Ak} identifiers; instances whose needed identifiers are still address-based are skipped. Several
instances that yield the same name are numbered by address (_2, _3, ...).
Output: analysis/naming/template_names.csv (module, addr, proposed_name, evidence, confidence, source=template).
"""
import csv, json, re
from collections import defaultdict
from pathlib import Path

R = Path(__file__).resolve().parents[2]
HDR = re.compile(r'^/\* (\S+) 0x([0-9A-F]{8}) \(\d+ bytes\) \*/\n', re.M)
ADDRNAME = re.compile(r'(?:func|sym|C|CC|CD|CO|D|Unk|UnkVirt)_[0-9A-F]{8}')


def template_regex(tpl):
    """Comment lines are wildcards (instances may carry filled-in names there); code is matched token by token."""
    lines = tpl.split('\n')
    tpl = '\n'.join('\x00' if l.lstrip().startswith('//') else l for l in lines)
    parts, pos, seen = [], 0, set()
    tokre = re.compile(r'(func_|C_|D_|CC_|CD_)?@(A\d+|SELF)@|@N\d+@|\b(?:func|C|CC|CD|D)_[0-9A-F]{8}\b')
    for m in tokre.finditer(tpl):
        parts.append(re.escape(tpl[pos:m.start()]))
        t = m.group(0)
        if t.startswith('@N'):
            parts.append(r'-?\w+')
        elif m.group(2):
            k, pre = m.group(2), m.group(1) or ''
            if pre in ('func_', 'C_'):
                g = '%s_id' % k
                parts.append('(?P=%s)' % g if g in seen else r'(?P<%s>\w+)' % g)
                seen.add(g)
            else:
                parts.append(re.escape(pre) + r'[0-9A-F]{8}')
        else:
            parts.append(r'\w+')               # literal address name, possibly renamed since
        pos = m.end()
    parts.append(re.escape(tpl[pos:]))
    return re.compile(''.join(parts).replace(re.escape('\x00'), r'[^\n]*'), re.S)


def main():
    pats = {r['template']: r for r in csv.DictReader(open(R / 'analysis/naming/template_patterns.csv'))}
    rows = []
    for evp in sorted((R / 'analysis/matches').glob('family_*.json')):
        e = json.load(open(evp))
        pr = pats.get(e['template'])
        if not pr or not (R / e['template']).exists():
            continue
        tpl = (R / e['template']).read_text()
        if not re.search(r'^//\s*SYMBOL:\s*func_@SELF@\s*$', tpl, re.M):
            continue
        rx = template_regex(tpl)
        gen = (R / e['generated_source']).read_text()
        hs = list(HDR.finditer(gen))
        for i, h in enumerate(hs):
            body = gen[h.end(): hs[i + 1].start() if i + 1 < len(hs) else len(gen)]
            body = re.sub(r'^#if FAMILY_INSTANCE == \d+\n', '', body)
            body = re.sub(r'#endif\n\n?$', '', body.rstrip('\n') + '\n')
            m = rx.match(body)
            if not m:
                continue
            ids = {k[:-3]: v for k, v in m.groupdict().items()}
            need = re.findall(r'\{(A\d+)\}', pr['pattern'])
            if any(n not in ids or ADDRNAME.fullmatch(ids[n]) for n in need):
                continue
            name = re.sub(r'\{(A\d+)\}', lambda x: ids[x.group(1)], pr['pattern'])
            name = re.sub(r'^boost_detail_sp_counted_impl_p_(\w+)_MakeSharedPtr$', r'\1_MakeSharedPtr', name)  # T of sp_counted_impl_p<T>
            if not re.fullmatch(r'[A-Za-z_]\w*', name):
                continue
            mod = 'MAIN' if h.group(1) == 'SLUS_218.46' else Path(h.group(1)).stem
            rows.append([mod, '0x' + h.group(2), name, 'S8 family %s, pattern %s (%s); %s' % (
                Path(e['template']).stem, pr['pattern'], ', '.join('%s=%s' % (n, ids[n]) for n in need),
                pr['evidence'][:120]), pr['confidence'], 'template'])
    count = defaultdict(int)
    for r in sorted(rows, key=lambda r: (r[0], r[1])):
        count[(r[0], r[2])] += 1
        if count[(r[0], r[2])] > 1:
            r[2] = '%s_%d' % (r[2], count[(r[0], r[2])])
        if r[0] != 'MAIN':
            r[2] = '%s_%s' % (r[2], r[0])
    with open(R / 'analysis/naming/template_names.csv', 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['module', 'addr', 'proposed_name', 'evidence', 'confidence', 'source'])
        w.writerows(sorted(rows, key=lambda r: (r[0] != 'MAIN', r[0], r[1])))
    print('template instance names %d' % len(rows))


if __name__ == '__main__':
    main()
