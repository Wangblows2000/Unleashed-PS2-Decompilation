#!/usr/bin/env python3
"""The game's mission table, decoded from the original compiled Squirrel script mission.nut (AFS entry 1 =
ONE_PS2\\STARTUP_DUMP.ONE, entry 1; loaded at boot by StartupDump_UpdateLoad func_0010D020 into CGameSetting +0xD4,
read by StartMission func_0010D8D0 / func_0010DC50). docs/STAGE_SWEEP.md "Missions".

usage: mission_table.py [MISSION_NUT]   (default: assets/extracted/oneps2/unpacked/0001_sonic_icon.gif/mission.nut of
this checkout or the main one)
Prints one line per mission: UniqId StageType StageNo MissionId MissionType LimitTime ...

The script is one closure: NEWARRAY, then per mission NEWTABLE + (LOAD key literal, LOADINT value [, NEG],
NEWSLOTA) x fields + APPENDARRAY. Decoded by register tracking (Squirrel 2 opcodes 1 LOAD, 2 LOADINT, 3 LOADFLOAT,
0x1E NEWTABLE, 0x1F NEWARRAY, 0x20 APPENDARRAY, 0x2D NEG, 0x3C NEWSLOTA); anything else is an error."""
import os, struct, subprocess, sys

REL = os.path.join('ports', 'dreamcast', 'assets', 'extracted', 'oneps2', 'unpacked', '0001_sonic_icon.gif', 'mission.nut')
HERE = os.path.dirname(os.path.abspath(__file__))


def default_path():
    """this checkout's extracted assets, else the main checkout's (worktrees have no assets/extracted)"""
    roots = [os.path.join(HERE, '..', '..', '..', '..')]
    try:
        roots.append(os.path.dirname(subprocess.check_output(['git', '-C', HERE, 'rev-parse', '--path-format=absolute',
                                                              '--git-common-dir'], text=True).strip()))
    except (OSError, subprocess.CalledProcessError): pass
    for r in roots:
        if os.path.exists(os.path.join(r, REL)): return os.path.join(r, REL)
    raise SystemExit('mission_table: no extracted mission.nut (run the asset extraction)')


def missions(path=None):
    d = open(path or default_path(), 'rb').read()
    assert d[:6] == b'\xfa\xfaRIQS', 'not compiled Squirrel'
    p = d.index(b'mainTRAP') + 8
    nlit, npar, nout, nloc, nline, ninst, nfunc = struct.unpack_from('<7I', d, p); p += 28
    assert d[p:p + 4] == b'TRAP'; p += 4
    lits = []
    for _ in range(nlit):
        t, n = struct.unpack_from('<II', d, p); p += 8
        assert t == 0x08000010, 'literal type %x' % t
        lits.append(d[p:p + n].decode('latin-1')); p += n
    # instructions: the last ninst * 8 bytes before the closing 'TRAP' + functions + 'LIAT'
    end = d.rindex(b'TRAP', 0, d.rindex(b'LIAT'))
    i0 = end - 8 * ninst
    regs, tabs, arr = {}, {}, []
    for k in range(ninst):
        a1, op, a0, a2, a3 = struct.unpack_from('<iBBBB', d, i0 + 8 * k)
        if op == 0x01: regs[a0] = lits[a1]
        elif op == 0x02: regs[a0] = a1
        elif op == 0x03: regs[a0] = struct.unpack('<f', struct.pack('<i', a1))[0]
        elif op == 0x2D: regs[a0] = -regs[a1]
        elif op == 0x1E: tabs[a0] = {}; regs[a0] = tabs[a0]
        elif op == 0x3C: tabs[a1][regs[a2]] = regs[a3]
        elif op == 0x20: arr.append(regs[a1])
        elif op in (0x1F, 0x13, 0x0B): pass   # NEWARRAY, RETURN, NEWSLOT (array -> root table)
        else: raise ValueError('mission.nut: unexpected opcode 0x%x at %d' % (op, k))
    return arr


def main():
    ms = missions(sys.argv[1] if len(sys.argv) > 1 else None)
    keys = ['UniqId', 'StageType', 'StageNo', 'MissionId', 'MissionType', 'LimitTime', 'ClearNum', 'StartArea', 'EndArea']
    print('# %d missions; ' % len(ms) + ' '.join(keys) + ' (+ other fields)')
    for m in ms:
        rest = {k: v for k, v in m.items() if k not in keys}
        print(' '.join(str(m.get(k, '-')) for k in keys), rest if rest else '')


if __name__ == '__main__':
    main()
