#!/usr/bin/env python3
"""Markdown unit table from sweep runs (docs/STAGE_SWEEP.md): one row per unit and build, newest run first.

usage: sweep_table.py RUNS_ROOT   (RUNS_ROOT/<build>/<run>/sweep.json, written by sweep_check.py)"""
import glob, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from stage_pad import stage, AREAS
from sweep_pad import PLACES


def describe(tag):
    if tag.startswith('u'):
        sid = int(tag[1:], 16); no, area, night, typ = stage(sid)
        return sid, 'stg%03d %s %s t%d' % (no, AREAS[area], 'night' if night else 'day', typ)
    if tag.startswith('t'): k = int(tag[1:]); return 0x100 + k, 'town start %d (%s?)' % (k, PLACES[k])
    if tag.startswith('m'): return 0x200 + int(tag[1:]), 'mode %s' % tag[1:]
    if tag.startswith('q'):
        n = int(tag[1:])
        try:
            from mission_table import missions
            m = next(x for x in missions() if x['UniqId'] == n)
            return 0x400 + n, 'mission %d stg%03d %s-%s type %d' % (n, m['StageNo'], chr(m['StartArea']), chr(m['EndArea']), m['MissionType'])
        except (Exception, SystemExit): return 0x400 + n, 'mission %d' % n
    return 0x300, tag


def main(root):
    rows = {}
    for p in sorted(glob.glob(os.path.join(root, '*', '*', 'sweep.json')), key=os.path.getmtime, reverse=True):
        R = json.load(open(p)); build = p.split(os.sep)[-3]; run = p.split(os.sep)[-2]
        for u in R['units']:
            tag = u['unit']
            if tag in ('stage', 'mode', '-'): tag = 'u%02X' % int(run, 16) if run.startswith('0x') else 'm' + run.split('_')[-1]
            rows.setdefault((tag, build), (u, run))
    print('| unit | what | BGM | build | verdict | load f | ms/update | stall f | pvr_mem | detail | run |')
    print('|---|---|---|---|---|---|---|---|---|---|---|')
    for (tag, build), (u, run) in sorted(rows.items(), key=lambda kv: (describe(kv[0][0])[0], kv[0][1])):
        det = (u.get('faults') or u.get('missing') or u.get('heap') or u.get('hang_report') or [''])[0]
        if not det and u.get('bad_pngs'): det = 'dark/flat PNGs %s/%s' % (u.get('pngs_black_or_flat'), u.get('pngs'))
        print('| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (
            tag, describe(tag)[1], ' '.join(u.get('bgm') or []), build, u['verdict'], u.get('load_fields', ''),
            u.get('ms_per_update', ''), u.get('max_update_stall', ''), u.get('pvr_mem', ''), det.replace('|', '/')[:120], run))


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else 'build-sweep/runs')
