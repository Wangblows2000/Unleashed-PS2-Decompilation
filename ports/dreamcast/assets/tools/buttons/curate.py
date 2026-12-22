#!/usr/bin/env python3
"""Turn the content survey (build-buttons/survey: textures.csv, glyphs.csv, cells.csv) into the reviewed replacement
list tools/buttons/prompts.csv that gen_buttons.py consumes (run from ports/dreamcast/assets; dev tool, not a build
stage: prompts.csv is the reviewed artifact and holds only sha1s, rectangles and button names).

Review decisions (contact sheets build-buttons/probe/crops_*.png, survey/tex_sheet_*.png, survey/glyph_sheet.png):
- UI_TEX: textures that really show PS2 prompts. The survey's other face hits are stage/enemy/effect art whose colours
  and round shapes resemble the icons (rocks, plants, barrels, effects, letters) and are not touched.
  In these textures every icon-sized component is classified again with relaxed thresholds (quantised 4-bit copies,
  cracked QTE icons) and the non-face icons are matched by alpha shape against the ui_key references.
- STICK_TEX: PS2 left-stick ("L" marked dome) animation frames -> DC analogue stick with the frame's tilt.
- every font-atlas glyph that matches a PS2 symbol, and every baked white symbol in a non-atlas texture (mono_*),
  if listed in MONO_TEX by texture name.
- text: L1 / R1 in .fco cells -> L / R (digit code removed). L2/R2/L3/R3/SELECT have no stock DC pad equivalent:
  reported, not edited (the game's pad layer tables use none of them). 'left analog stick' -> 'analog stick' (WORD_DEL)."""
import csv, hashlib, os, sys, collections
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import survey, svrio, fcofte

SURV = sys.argv[1] if len(sys.argv) > 1 else '../build-buttons/survey'
UI_TEX = {'ui_key_00', 'ui_key_01', 'ui_key_04', 'ui_key01_ps2', 'ui_ml_navi', 'ui_option_key', 'ui_cap_talk_bottun',
          'ctrl_info_icon2', 'cp_ev_result2_key', 'cp_ev_qte_ps2', 'cp_ps2_qte00', 'cp_qte_ps2icon', 'bcp_sso_aa01',
          'bcp_sso_aa02'}
CRACK_TEX = {'cp_ps2_qte01', 'cp_ev_qte_ps2_02'}          # silver-ringed cracked QTE icons: DC icon + cracks kept
STICK_TEX = {'bcp_sso_08', 'bcp_sso_10'}
# action-announce sheets of the stages (Werehog cp_ev_ath_ps2, Sonic cp_so_qte / cp_so_ath): large L1 / R1 caps and small
# stick tilt frames, found by the scale-tolerant detectors survey.caps / survey.icons_any (2026-12-22)
AA_TEX = {'cp_ev_aa01', 'cp_so_aa01', 'cp_ev_aa_ps201', 'cp_ev_aa_ps202'}
CRACK_LAYOUT = {(7, 6): 'circle', (71, 6): 'cross', (7, 71): 'triangle', (71, 71): 'square'}   # as cp_ps2_qte00
MONO_TEX = {'cp_ps2_qte00'}                               # baked white outline legend (QTE)
# reviewed single decisions (original sha1 -> rows): the white PS2 left-stick cap marked "L" in the main-menu
# rotate-stick legend (ui_key_04, entry 4776); the gate ring around it and the unmarked frames are kept
# the PS2 D-pad (four separate dark keys, as ui_key_01) left of the 'Select' legend in the options key sheet
# ui_option_key02 (entries 4719 EU / 4720 US): not pixel-identical to the ui_key_01 reference, so the survey's exact
# search missed it; found by audit_afs.py (shape match, distance 5.9) on the DC AFS. The two white outline D-pads
# after it are the Wii / GC variants (kept, like ui_key_02/03).
EXTRA = {'00d9bdfd7b3df75a7b1421fe9104e0b8b46b0899': [dict(kind='glyph', x=41, y=7, w=18, h=18, ps2='LSTICK', dc='STICK', style='mono')],
         'a9bd3a414e873cf379de1539180c86ad47a5d253': [dict(kind='tex', x=10, y=104, w=21, h=21, ps2='DPAD', dc='DPAD', style='icon')]}
# DualShock wording: 'left analog stick' -> 'analog stick' (the DC pad has one analogue stick). Found by reading
# every original .fco with audit_afs.py's letter references (all 3,395 tables; English only: the other languages are
# not stored in the DC AFS, see Open issues): (fco sha1, group, cell, code position of 'left', codes removed =
# 'left' + the following space codes, path)
WORD_DEL = [
    ('33bd25d49320a179877cb64a1444041f0bcb992c', 0, 1, 0, 6, '4680_sonic_start_timetable_stage075.one/start_sonic_boss.one.d/boss_ps2.one.d/boss_ps2_text.fco'),
    ('33bd25d49320a179877cb64a1444041f0bcb992c', 0, 1, 40, 6, '4680_sonic_start_timetable_stage075.one/start_sonic_boss.one.d/boss_ps2.one.d/boss_ps2_text.fco'),
    ('33bd25d49320a179877cb64a1444041f0bcb992c', 0, 1, 82, 6, '4680_sonic_start_timetable_stage075.one/start_sonic_boss.one.d/boss_ps2.one.d/boss_ps2_text.fco'),
    ('ed76fb2bea8a5abda76b3fb14d62808146d3b2ed', 7, 0, 12, 7, '4686_stg031.one/stg031.one.d/stg031_converse.one.d/Chip_Talk_stg031_Sheet1.fco'),
    ('694088b1f001f48c3b00137d16b6e58045f18587', 91, 0, 13, 7, '4689_stg111.one/stg111.one.d/stg111_converse.one.d/Chip_Talk_stg111_Sheet1.fco'),
    ('36e77eba0f5144af96a3df71ce3d54c33dec138f', 12, 2, 13, 7, '4706_stg175.one/stg175.one.d/stg175_converse.one.d/Chip_Talk_stg175_Sheet1.fco'),
    ('36e77eba0f5144af96a3df71ce3d54c33dec138f', 14, 0, 13, 7, '4706_stg175.one/stg175.one.d/stg175_converse.one.d/Chip_Talk_stg175_Sheet1.fco'),
]
DC = {'circle': 'B', 'cross': 'A', 'square': 'X', 'triangle': 'Y', 'L1': 'L', 'R1': 'R', 'START': 'START',
      'DPAD': 'DPAD', 'LSTICK': 'STICK'}

def lum(c):
    """premultiplied luminance of an RGBA crop (the L1/R1 letters and stick markings live here, not in alpha)"""
    c = c.astype(np.float32)
    return ((c[..., 0] * 0.299 + c[..., 1] * 0.587 + c[..., 2] * 0.114) * c[..., 3] / 255).astype(np.uint8)

def icons_in(a, refs, crack=False):
    """relaxed per-component classification inside a reviewed UI texture: face icons by symbol hue (cracked QTE
    icons by their fixed 2x2 layout), other icons by luminance shape against the ui_key references"""
    lab = survey.label(a[..., 3] > 96)
    h, s, v = survey.hsv(a); out = []
    for i in np.unique(lab[lab > 0]):
        m = lab == i; n = int(m.sum())
        ys, xs = np.nonzero(m); x0, y0, x1, y1 = int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1
        bw, bh = x1 - x0, y1 - y0
        if n < 60 or not (14 <= bw <= 64 and 12 <= bh <= 64): continue
        if crack:
            k = min(CRACK_LAYOUT, key=lambda p: abs(p[0] - x0) + abs(p[1] - y0))
            if abs(k[0] - x0) + abs(k[1] - y0) <= 4: out.append((x0, y0, bw, bh, CRACK_LAYOUT[k]))
            continue
        vv = survey.norm(lum(a[y0:y1, x0:x1]))
        best, bs = None, 0.0
        for k, (rv, rw, rh) in refs.items():
            if not (0.85 <= bw / rw <= 1.18 and 0.85 <= bh / rh <= 1.18) or vv is None: continue
            sc = float(vv @ rv)
            if sc > bs: best, bs = k, sc
        if best and bs >= 0.90: out.append((x0, y0, bw, bh, best)); continue
        if 0.75 <= bw / bh <= 1.33:
            dark = (m & (v < 0.35)).sum() / n
            sym = m & (s > 0.3) & (v > 0.3)
            if dark >= 0.2 and sym.sum() >= 8:
                hh = h[sym]
                k, d = min(((k, np.median(np.minimum(np.abs(hh - c), 360 - np.abs(hh - c)))) for k, c in survey.SYM.items()),
                           key=lambda kv: kv[1])
                if d <= 35: out.append((x0, y0, bw, bh, k)); continue
            if dark >= 0.4: out.append((x0, y0, bw, bh, '?'))   # dark disc/dome without a usable symbol colour
    return out

def stick_tilt(a, x, y, w, h):
    """horizontal offset of the lit cap relative to the frame centre, as a fraction of the frame size"""
    c = a[y:y + h, x:x + w]; _, _, v = survey.hsv(c)
    m = (c[..., 3] > 96) & (v > 0.25)
    if not m.any(): return 0.0
    xs = np.nonzero(m)[1]
    return float(np.clip((xs.mean() - (w - 1) / 2) / min(w, h), -0.2, 0.2))

def stick_tilt_v(a, x, y, w, h):
    """vertical offset of the lit cap from its rest place (a dome seen from the front rests above the frame centre)"""
    c = a[y:y + h, x:x + w]; _, _, v = survey.hsv(c)
    m = (c[..., 3] > 96) & (v > 0.25)
    if not m.any(): return 0.0
    return float(np.clip((np.nonzero(m)[0].mean() - 0.36 * h) / min(w, h), -0.2, 0.2))

def main():
    idx = collections.defaultdict(list)
    for ln in open('converted/svr_index.tsv').read().splitlines()[1:]:
        s, p = ln.split('\t'); idx[s].append(p)
    name = {s: os.path.splitext(os.path.basename(p[0]))[0] for s, p in idx.items()}
    # non-face reference shapes from the base ui_key sheets
    refs = {}
    for k, (pre, x, y, w, h) in survey.REF_TEX.items():
        sha = next(s for s in idx if s.startswith(pre))
        a = svrio.rgba(svrio.read(open(survey.UNP + idx[sha][0], 'rb').read()))
        refs[k] = (survey.norm(lum(a[y:y + h, x:x + w])), w, h)
    rows, stat = [], collections.Counter()
    def add(**r):
        rows.append({f: r.get(f, '') for f in ['kind', 'key', 'x', 'y', 'w', 'h', 'ps2', 'dc', 'style', 'path']})
    tex_hits = list(csv.DictReader(open(os.path.join(SURV, 'textures.csv'))))
    pending, inh = [], [0]
    for sha in sorted(idx):
        nm = name[sha]
        if nm not in UI_TEX | CRACK_TEX | STICK_TEX | MONO_TEX | AA_TEX: continue
        a = svrio.rgba(svrio.read(open(survey.UNP + idx[sha][0], 'rb').read()))
        if nm in AA_TEX:
            for x, y, w, h, k, _ in survey.caps(a):
                add(kind='tex', key=sha, x=x, y=y, w=w, h=h, ps2=k, dc=k[0], style='icon')
            for x, y, w, h, k, _ in survey.icons_any(a, 0.74):       # reviewed sheets: every frame of the strips
                add(kind='tex', key=sha, x=x, y=y, w=w, h=h, ps2=k,
                    dc='STICK:%+.2f/%+.2f' % (stick_tilt(a, x, y, w, h), stick_tilt_v(a, x, y, w, h)), style='icon')
            continue
        if nm in STICK_TEX:
            lab = survey.label(a[..., 3] > 96)
            for i in np.unique(lab[lab > 0]):
                ys, xs = np.nonzero(lab == i)
                x0, y0, w, h = int(xs.min()), int(ys.min()), int(xs.max() - xs.min() + 1), int(ys.max() - ys.min() + 1)
                if w < 40 or h < 40: continue                  # the arrow under the frames is generic: kept
                add(kind='tex', key=sha, x=x0, y=y0, w=w, h=h, ps2='LSTICK', dc='STICK:%+.2f' % stick_tilt(a, x0, y0, w, h), style='icon')
            continue
        mono = [(int(r['x']), int(r['y']), int(r['cw']), int(r['ch']), r['ps2_button'])
                for r in tex_hits if r['sha1'] == sha and r['ps2_button'].startswith('mono_')] if nm in MONO_TEX else []
        exact = [(int(r['x']), int(r['y']), int(r['cw']), int(r['ch']), r['ps2_button'])     # survey pixel matches
                 for r in tex_hits if r['sha1'] == sha and r['ps2_button'] in survey.REF_TEX]
        comp = icons_in(a, refs, nm in CRACK_TEX) if nm in UI_TEX | CRACK_TEX and not mono else []
        ov = lambda p, q: p[0] < q[0] + q[2] and q[0] < p[0] + p[2] and p[1] < q[1] + q[3] and q[1] < p[1] + p[3]
        found = mono + exact + [c for c in comp if not any(ov(c, e) for e in exact)]
        pending.append((sha, nm, found))
    known = collections.defaultdict(list)            # texture name -> [(x, y, w, h, kind)] over all its variants
    for sha, nm, found in pending:
        known[nm] += [f for f in found if f[4] != '?']
    for sha, nm, found in pending:
        for x, y, w, h, k in found:
            if k == '?':                               # 4-bit/8-bit re-quantised copies: same rect in a sibling variant
                sib = [f[4] for f in known[nm] if abs(f[0] - x) <= 2 and abs(f[1] - y) <= 2 and abs(f[2] - w) <= 2 and abs(f[3] - h) <= 2]
                if not sib: continue
                k = collections.Counter(sib).most_common(1)[0][0]; inh[0] += 1
            mono = k.startswith('mono_'); k = k[5:] if mono else k
            add(kind='tex', key=sha, x=x, y=y, w=w, h=h, ps2=k, dc=DC[k],
                style='mono' if mono else 'crack' if nm in CRACK_TEX else 'icon')
    for sha, rs in EXTRA.items():
        for r in rs: add(key=sha, **r)
    # font glyphs
    seen = set()
    for g in csv.DictReader(open(os.path.join(SURV, 'glyphs.csv'))):
        if g['kind'] not in survey.SYMBOLS: continue
        fp = survey.UNP + g['fte']
        fte = fcofte.read_fte(open(fp, 'rb').read())
        ap = survey.ci(os.path.dirname(fp), fte['tex'][int(g['tex'])][0] + '.svr')
        sha = hashlib.sha1(open(ap, 'rb').read()).hexdigest()
        x0, y0, x1, y1 = (int(g[k]) for k in ('x0', 'y0', 'x1', 'y1'))
        if (sha, x0, y0) in seen: continue
        seen.add((sha, x0, y0))
        add(kind='glyph', key=sha, x=x0, y=y0, w=x1 - x0, h=y1 - y0, ps2=g['kind'], dc=DC[g['kind']], style='mono', path=g['fte'])
    # text: L1/R1 -> L/R
    seen = set(); other = collections.Counter()
    for c in csv.DictReader(open(os.path.join(SURV, 'cells.csv'))):
        p = survey.UNP + c['fco']; sha = hashlib.sha1(open(p, 'rb').read()).hexdigest()
        for h in c['hits'].split():
            pos, k = h.split(':')
            if k in survey.SYMBOLS: continue
            if k not in ('L1', 'R1'): other[k] += 1; continue
            if (sha, c['group'], c['cell'], pos) in seen: continue
            seen.add((sha, c['group'], c['cell'], pos))
            add(kind='text', key=sha, x=c['group'], y=c['cell'], w=pos, ps2=k, dc=k[0], path=c['fco'])
    for sha, g, c, pos, k, path in WORD_DEL:
        add(kind='text', key=sha, x=g, y=c, w=pos, h=k, ps2='WORD', dc='left', path=path)
    with open(os.path.join(HERE, 'prompts.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=['kind', 'key', 'x', 'y', 'w', 'h', 'ps2', 'dc', 'style', 'path'])
        w.writeheader(); w.writerows(rows)
    for r in rows: stat[(r['kind'], r['ps2'], r['dc'].split(':')[0], r['style'])] += 1
    for k in sorted(stat): print(k, stat[k])
    have = {r['key'] for r in rows}
    for r in tex_hits:                     # prompts the survey found in a texture that no name list above covers: add it
        if r['ps2_button'].startswith('any_') and r['sha1'] not in have: print('UNLISTED', r['sha1'][:10], r['example_path'], r['ps2_button'], r['score'])
    print('rows', len(rows), 'svr', len({r['key'] for r in rows if r['kind'] != 'text'}),
          'fco', len({r['key'] for r in rows if r['kind'] == 'text'}), 'unedited text pairs', dict(other), 'inherited from variants', inh[0])

if __name__ == '__main__':
    main()
