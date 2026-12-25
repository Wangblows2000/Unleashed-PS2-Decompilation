#!/usr/bin/env python3
"""Stage sweep pad: boot -> title -> start ONE unit -> generic play pattern. docs/STAGE_SWEEP.md.

usage: sweep_pad.py UNIT[,UNIT...] [-o OUT.pad] [--play-fields N]
  UNIT  stage id 0x00-0x59 (same pokes as tests/stage/stage_pad.py), or mode:N (title -> mode N with the default
        profile: mode:14 MWorld, mode:6 MAdventure), or mis:N (mission UniqId N of the game's mission table,
        tests/stage/mission_table.py: started like StartMission func_0010D8D0 does)
  --play-fields  length of the play pattern (default 7200 = 2 emulated minutes)

Differences from stage_pad.py: "loaded" is the MActionSonic state word (+0x1C) reaching 8 (in-stage), not a stage BGM
name, so boss / entrance / special stages with other BGMs (BOSS/, TWN/ENT, STG_E/BTL_*) need no per-stage table; the run
is a generic pattern (forward + jump + boost (X) + turns + B/Y) instead of a straight forward hold. Marks bench:poke /
bench:loaded / bench:run_start / bench:run_end stay, so tests/stage/bench.py and sweep_check.py read the run.
A comma list is a chain: one boot, then each unit is started by the same pokes from the previous unit (mode 4 -> 4
teardown + rebuild; a fault in a later unit is re-run alone before it is reported). Marks carry the unit tag
(bench:poke u0A ...). Classification: tests/stage/sweep_check.py RUN --elf ELF (per unit)."""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from stage_pad import stage, AREAS
STAGE_ID = {stage(i)[0]: i for i in range(0x5A)}   # stage number (stgNNN) -> stage id


def mission(n):
    from mission_table import missions
    return next(m for m in missions() if m['UniqId'] == n)

ABSENT = ['"HEAP EXHAUSTED"', '"is not IOP memory"', '"FATAL out of ANON frames"', '"zram: full"',
          '"psmem: static TLB map failed"', '/^GAME: MISSING/', '/^GAME: computed call to PS2 code .* not linked/',
          '/^GAME: PS2 instruction/', '/^GAME: null (virtual slot|computed call)/', '/^GAME: (abort|Exit)/',
          '/^FAULT:/', '"UNLEASHED-DC: exit -> halted"', '/^AICA MISS stream/']
TRACES = ['0x0087099C mode', '0x00874524 updates', '0x00874520 action_time', '0x0087F7B0 stage', '0x0087F874 modereq',
          '0x00872CAC,0 ms_vptr', '0x00872CAC,0x1C ms_state', '0x00872CAC,0x20 ms_sub', '0x00872CAC,0x24 ms_load',
          '0x008CEA04 ovl_id', '0x00872C98 heap_sp', '0x0087F878 mission', '0x0087F7BC section']
BOOT = '''wait_serial "psmem: mapped" 1800
mark boot: waiting for MAttract
wait_mode attract 9000
wait_mode autoload 5400
wait 1950
press LEFT
wait 20
press A
wait 60
press_until A mode attract|title every 30 timeout 1800
press_until START mode title every 60 timeout 9000
mark title: entered
wait_serial /AICA-ADXT: ADXT .*TITLE\\.ADX go/ 900
wait 1500
png title_menu'''


def play(fields, tag):
    """generic pattern, 600-field blocks: forward, jump, boost (X held), turn left/right, double jump, B, Y"""
    L = ['mark bench:run_start %s' % tag, 'stick 0 -128']
    blk = ['wait 90', 'press A 6 30', 'hold X', 'wait 90', 'release X', 'stick -110 -90', 'wait 60', 'press A 6 10',
           'press A 6 40', 'stick 110 -90', 'wait 60', 'stick 0 -128', 'press B 6 30', 'press Y 6 30', 'wait 60',
           'stick 0 127', 'wait 30', 'stick 0 -128']   # 600 fields with the press holds/gaps
    used = 90 + 36 + 90 + 60 + 16 + 46 + 60 + 36 + 36 + 60 + 30
    blk.append('wait %d' % (600 - used))
    for i in range(max(1, fields // 600)):
        L += blk
        if i % 2 == 1: L.append('png %s_run_%03ds' % (tag, (i + 1) * 10))
    L += ['mark bench:run_end %s' % tag, 'release', 'wait 30', 'png %s_end' % tag]
    return L


PLACES = ['world', 'title', 'myk_day', 'myk_night', 'eu_day', 'eu_night', 'afr_day', 'afr_night', 'tun_day', 'tun_night',
          'chi_day', 'chi_night', 'pet_day', 'pet_night', 'bea_day', 'bea_night', 'egg_day', 'egg_night', 'none']
# sce_list.nut ar_def_start_ names (19, the range D_007605C0..C4 = 0..18 checked when the save is read); the index order
# is not proven: the town BGM (TWN/<AREA>_DAY|NIG.ADX) a run requests names the place


def town_play(fields, tag):
    """town (MAdventure capital screens): free cursor moves, A to pick, B to back out"""
    L = ['mark bench:run_start %s' % tag]
    blk = ['stick 0 -128', 'wait 40', 'stick 127 0', 'wait 40', 'press A 6 60', 'stick -128 0', 'wait 60', 'press A 6 60',
           'press A 6 60', 'stick 0 127', 'wait 40', 'release', 'press B 6 60', 'press A 6 60', 'stick 90 90', 'wait 30',
           'release', 'press A 6 60']
    used = 40 + 40 + 66 + 60 + 66 + 66 + 40 + 66 + 66 + 30 + 66
    blk.append('wait %d' % (600 - used))
    for i in range(max(1, fields // 600)):
        L += blk
        if i % 2 == 1: L.append('png %s_run_%03ds' % (tag, (i + 1) * 10))
    L += ['mark bench:run_end %s' % tag, 'release', 'wait 30', 'png %s_end' % tag]
    return L


def unit_name(u):
    if u.startswith('mis:'):
        m = mission(int(u[4:], 0)); sid = STAGE_ID.get(m['StageNo'])
        return 'mission %d: stg%03d (id %s) StageType %d MissionId %d MissionType %d limit %s s areas %s-%s' % (
            m['UniqId'], m['StageNo'], '0x%02X' % sid if sid is not None else '?', m['StageType'], m['MissionId'],
            m['MissionType'], m['LimitTime'], chr(m['StartArea']), chr(m['EndArea']))
    if u.startswith('mode:'): return 'mode %d (default profile)' % int(u[5:], 0)
    if u.startswith('town:'): k = int(u[5:], 0); return 'MAdventure, save default start %d (%s?)' % (k, PLACES[k])
    sid = int(u, 0); no, area, night, typ = stage(sid)
    return 'stg%03d (id 0x%02X, area %d %s, %s, type %d)' % (no, sid, area, AREAS[area], 'night' if night else 'day', typ)


def segment(u, first, fields):
    """one unit: poke, load, play. Not first: the previous unit is torn down by the same mode-change request."""
    tag = 'q%03d' % int(u[4:], 0) if u.startswith('mis:') else u.replace('mode:', 'm').replace('town:', 't').replace('0x', 'u')
    L = []; o = L.append
    # the metric is ms per game update with frame skip Off: every build boots the release default Auto and the title
    # reads the settings byte once, so the chain sets Off explicitly before its first unit (as dragon_road_a1.pad does)
    if first: o('poke &dc_fskip_mode 0')
    if u.startswith('town:'):
        # save object func_00420340() = 0x008922F0; +0x3EA0 = default start (CScenarioManager::GetDefaultStart
        # func_0036F600, read by world.nut CheckDefaultStart); then mode 6 MAdventure
        k = int(u[5:], 0)
        o('mark bench:poke %s %s' % (tag, unit_name(u)))
        o('poke 0x00896190 %d\npoke 0x0087452C 6\npoke 0x0087F874 1' % k)
        o('wait_mem 0x0087F874 == 0 600\nwait_mode adventure 900')
        o('mark bench:load_start %s\npng %s_load_00\nwait 600\npng %s_load_10s\nwait 1200' % (tag, tag, tag))
        o('mark bench:loaded %s\npng %s_loaded' % (tag, tag))
        return L + town_play(fields, tag)
    if u.startswith('mis:'):
        # StartMission func_0010D8D0: CGameSetting +0xC8 = UniqId, then the mode-4 request (event 0x1F,4 = next mode
        # 0x0087452C, request flag +0xC4). Stage init (func_000E73C0 area, 0x000E7674) keeps the mission while the
        # section word +0x0C < 6 and func_0010DC50 copies the entry, SetStage(entry stage) and section = entry area.
        o('mark bench:poke %s %s + mode request 4' % (tag, unit_name(u)))
        for addr, v in [(0x0087F878, int(u[4:], 0)), (0x0087F7BC, 0), (0x0087452C, 4), (0x0087F874, 1)]:
            o('poke 0x%08X %d' % (addr, v))
        if first: o('wait_mode actionsonic 600')
        else: o('wait_mem 0x0087F874 == 0 600\nwait_mem 0x00872CAC,0x1C <= 7 1200')
        o('mark bench:load_start %s\npng %s_load_00\nwait 600\npng %s_load_10s' % (tag, tag, tag))
        # A taps while loading: a mission title card (start_mission.one) may wait for a button
        o('press_until A mem 0x00872CAC,0x1C >= 8 every 60 timeout 7200\nmark bench:loaded %s\npng %s_loaded\nwait 300\npng %s_countdown_5s' % (tag, tag, tag))
        return L + play(fields, tag)
    if u.startswith('mode:'):
        m = int(u[5:], 0)
        o('mark bench:poke %s %s' % (tag, unit_name(u)))
        o('poke 0x0087452C %d\npoke 0x0087F874 1' % m)
        o('wait_mode %d 900\nmark bench:load_start %s\npng %s_load_00\nwait 600\npng %s_load_10s\nwait 1200' % (m, tag, tag, tag))
        o('mark bench:loaded %s\npng %s_loaded' % (tag, tag))
    else:
        sid = int(u, 0); no, area, night, typ = stage(sid)
        o('mark bench:poke %s %s + mode request 4' % (tag, unit_name(u)))
        # CGameSetting +0x88..+0xC3 = the entry of the mission played last. Stage init (func_0010DC50) drops it only on
        # an entrance stage, so after a mis: unit it has to go here as func_0010D640 does it: with a mission number left,
        # func_000EA460 looks for mission%03d.one in a stage that has none and func_001F7830 faults on entry -1.
        for off in range(0x88, 0xC4, 4):
            o('poke 0x%08X %d' % (0x0087F7B0 + off, {0x90: 0xFFFFFFFF, 0xC0: 0x5A}.get(off, 0)))
        for addr, v in [(0x0087F7B0, sid), (0x0087F7B4, area), (0x0087F7B8, no), (0x0087F7BC, 0), (0x0087F7C0, 0),
                        (0x0087F7C4, night), (0x0087F7C8, typ), (0x0087F7D4, 0), (0x0087452C, 4), (0x0087F874, 1)]:
            o('poke 0x%08X %d' % (addr, v))
        if first: o('wait_mode actionsonic 600')
        else: o('wait_mem 0x0087F874 == 0 600\nwait_mem 0x00872CAC,0x1C <= 7 1200')
        o('mark bench:load_start %s\npng %s_load_00\nwait 600\npng %s_load_10s' % (tag, tag, tag))
        o('wait_mem 0x00872CAC,0x1C >= 8 7200\nmark bench:loaded %s\npng %s_loaded\nwait 300\npng %s_countdown_5s' % (tag, tag, tag))
    return L + play(fields, tag)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('units', help='UNIT[,UNIT...]: a chain, each unit started from the previous one by the mode request')
    ap.add_argument('-o', '--out')
    ap.add_argument('--play-fields', type=int, default=7200)
    a = ap.parse_args()
    us = a.units.split(',')
    L = []; o = L.append
    o('# GENERATED by tests/stage/sweep_pad.py %s --play-fields %d - %s' % (a.units, a.play_fields, '; '.join(unit_name(u) for u in us)))
    o('#   python3 tools/input/run_script.py THIS.pad <GDI> --out RUN --wall 7200 --png-every 600')
    o('#   python3 tests/stage/sweep_check.py RUN --elf <ELF>')
    o('set timeout 3600')
    for e in ABSENT: o('expect_absent ' + e)
    o('expect "MMU check ok"\nexpect /VMU: close +-> 0,/')
    for t in TRACES: o('trace ' + t)
    o(BOOT)
    for i, u in enumerate(us): L += segment(u, i == 0, a.play_fields)
    L.append('end')
    text = '\n'.join(L) + '\n'
    if a.out: open(a.out, 'w').write(text)
    else: sys.stdout.write(text)


if __name__ == '__main__':
    main()
