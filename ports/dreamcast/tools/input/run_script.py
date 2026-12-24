#!/usr/bin/env python3
"""Run a scripted-controller test in flycast and check it. Builds nothing of the game: give it an ELF or a GDI.

usage: run_script.py SCRIPT CONTENT(.gdi|.elf) [--out DIR] [--fields N] [--wall S] [--tmo S] [--ram32]
                     [--system DIR] [--png-every N] [--until-serial TEXT] [--opt key=value ...] [--mem MiB]
                     [--fast LABEL] [--save-state FILE@LABEL [--save-only]] [--load-state FILE] [--compile-only]
  --out DIR      output directory (default build-input/run_<script name>); wiped first
  --system DIR   keep the flycast system dir (VMU image vmu_save_A1.bin) here between runs; default OUT/system (fresh)
  --ram32        DISABLED (2026-12-09): every run uses the stock 16 MiB console
  --fast LABEL   skip the boot: start from a save state taken at the pad's `mark` or `png` step LABEL (stage pads:
                 title_menu). The first run of a disc makes it on its way (a full run); later ones, also of other pads that
                 begin with the same steps, start there. Several pads in a row: tools/input/fastpads.sh.
  --save-state FILE@LABEL, --load-state FILE   the same by hand; LABEL may be field:N; --save-only stops there
Exit status: 0 pass, 1 fail, 2 usage / infrastructure error. Output in OUT: serial.txt, input.log, input.steps,
harness.txt, frames.csv, audio.wav, PNGs, result.txt.

Emulator: one instance per call, through tools/memguard.sh (FLYCAST_MEM MiB, default 1400) and the same machine-wide
emulator slots as tools/run_flycast.sh (FLYCAST_SLOTS, default 4); framebuffer emulation always on; analogue stick and
trigger deadzones 0% so script values reach the game exactly. Frontend: build-input/flycast-headless-state
(tools/input/mkfrontend.py; built here if missing or older than its sources: a host tool, not part of the game build).
Drawing: the core (~/src/flycast branch fast-draw, core/hw/pvr/lazydraw.cpp) draws only what a PNG can show (`png` steps,
--png-every, last.png); emulated timing, serial output, sound and PNGs are those of a full run. FLYCAST_DRAW=full draws
every scene: for a program that reads the PVR's framebuffer back, or to check the emulator itself. frames.csv 'changed'
is 1 once per new picture, as in a full run; it compares what the pictures are made of and, while they stand still, their
pixels (a change that shows nothing may count within 60 fields of real ones: 0-3 in 1000 on fades and black screens).
The core writes the PNGs; last.png is read-only.
Core: ~/Downloads/saturncast-linux-x64/flycast-keep, else flycast. Same emulated time and output, bit for bit, but finished
blocks stay when the recompiler's 10 MB are full (98 % of all compiles made the same block again): 3-8 times faster in play,
390 MB a run (flycast: 330). Cache model: FLYCAST_DIR=.../flycast-model-keep in place of flycast-model, 380 MB (1,600).

Save states (tools/input/state.c), OFF at the moment (a mission end was not equal; STATE_TEST=1 to work on them): a run from a state equals the full run bit for bit: serial output with its fields, game
memory, PNGs, sound, frames.csv, cache model (2026-12-23, plain and model core, two stages). A state is taken only with the
same core file, disc (path, size, date), program, ELF, core options, controller and FLYCAST_GDLAT / FULLMMU / ..; else the
run stops with the reason (--fast makes another state). It needs the cores flycast-state / flycast-model-state (--fast takes
the -state neighbour of FLYCAST_DIR; same emulated time as the ones without: Flycast alone forgets its TLB table, the drive
head and what the recompiler has seen, which moves the clock from the second field on). OUT is that of a full run, with the
old field numbers, but: audio.wav is silent and wall_ms 0 before the state; PNGs from before it are missing and one at LABEL
itself is not right (nothing drawn yet); a `trace` the pad that made the state did not have starts at the state; no `option` step, --png-every or own VMU image (--system) before it; a FLYCAST_CACHESIM or
FLYCAST_PVRMS mark must come after it (--fast then does a full run). The host clock in the state is that of the run that
made it. States: $FLYCAST_STATES (/tmp/dcport-states), 11 MB each, removed a day after their last use.

Script (one command per line, # comments; NAMES = buttons joined by + or spaces):
  wait N                        let N fields (1/59.94 s) pass
  press NAMES [HOLD [GAP]]      hold NAMES for HOLD fields, release them, wait GAP fields (defaults: set hold/gap)
  hold NAMES / release [NAMES]  keep pressed / release (no names: everything, stick centred, triggers 0)
  stick X Y                     left stick, Dreamcast units -128..127 (0 0 = centre)
  trigger L|R V                 analogue trigger 0..255 (LT/RT buttons = 255)
  repeat N COMMAND...           the command N times
  wait_serial TEXT|"TEXT"|/RE/ [TIMEOUT]    serial line containing TEXT / matching RE (after the last match)
  wait_rumble PORT LO HI [TIMEOUT]          vibration strength in [LO, HI] (0..65535 = 65535 * level / 7)
  wait_mem ADDR[,OFF...] OP VALUE [TIMEOUT] emulated RAM word (PS2 or DC address; OP == != >= <= & !& in; in: the
                                word is a bit index set in VALUE); ADDR,OFF..: follow pointers (word at ADDR, +OFF)
  wait_mode NAME|ID[|NAME..] [TIMEOUT]      game mode id (word 0x0087099C) becomes one of the NAMEs (title, attract,
                                savemain, option, ...)
  press_until NAMES COND [every N] [timeout T] [soft]   tap NAMES (N/2 fields down, N/2 up; default every 2*hold) until
                                COND holds: mode NAME|ID[|..] / serial TEXT|/RE/ / mem ADDR[,OFF..] OP VALUE. soft: a
                                timeout is logged and the script goes on (blind play segments)
  png NAME                      PNG of the current picture -> OUT/NAME.png
  poke ADDR[,OFF...] VALUE      write a 32-bit word to emulated RAM (addressing as wait_mem; ,OFF: target = word(target)
                                + OFF). Test-only state setup (tests/stage/); unmapped address -> the run fails.
                                ADDR &SYMBOL: a port variable by name, from the content's ELF (CONTENT.elf, or the
                                unleashed.elf beside the GDI's directory: build/gdi -> build/unleashed.elf; RUN_ELF= overrides)
  dump NAME                     whole emulated main RAM -> OUT/NAME.ram (phys 0x0C000000.., post-mortem analysis)
  trace ADDR[,OFF...] NAME      log the word to OUT/memtrace.csv (field,name,value) at every change from now on
  option KEY=VALUE              change a flycast core option now (reicast_device_port1_slot1=None: pull the VMU)
  mark TEXT                     label in input.log
  expect TEXT|/RE/              after the run: some serial line must match
  expect_absent TEXT|/RE/       after the run: no serial line may match
  set hold|gap|timeout N        defaults (hold 6, gap 8, timeout 1800 fields)
  set device stock|full|arcade|twin   controller type in port A for the whole run (default stock Dreamcast pad;
                                full = flycast "Full Controller" with C/D/Z, the only way to reach Z/C/D -> Select/L2/R2)
  include FILE                  another script (path relative to this one)
  end                           stop the emulator: the run passed if every step ran and every expect holds
Buttons: Dreamcast A B X Y START UP DOWN LEFT RIGHT C Z D LT RT; aliases with the PS2 names the game uses
(src/platform/dc_rpc_pad.c map): CROSS=A CIRCLE=B SQUARE=X TRIANGLE=Y L1=LT R1=RT SELECT=Z L2=C R2=D."""
import fcntl, os, re, shutil, subprocess, sys, time

PORT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
RETRO = {'A': 0x001, 'X': 0x002, 'D': 0x004, 'START': 0x008, 'UP': 0x010, 'DOWN': 0x020, 'LEFT': 0x040,
         'RIGHT': 0x080, 'B': 0x100, 'Y': 0x200, 'C': 0x400, 'Z': 0x800}   # DC button -> RetroPad bit (flycast map)
ALIAS = {'CROSS': 'A', 'CIRCLE': 'B', 'SQUARE': 'X', 'TRIANGLE': 'Y', 'L1': 'LT', 'R1': 'RT', 'SELECT': 'Z',
         'L2': 'C', 'R2': 'D'}
# game mode ids (factory func_000D8640; current id at 0x0087099C), docs/INPUT_TEST.md
MODES = {'debugselect': 1, 'actionsonic': 4, 'adventure': 6, 'option': 8, 'title': 9, 'load': 10, 'save': 11,
         'attract': 12, 'movie': 13, 'world': 14, 'scenario': 15, 'savemain': 17, 'autoload': 18, 'autosave': 19,
         'optionsave': 20, 'gallery': 23, 'screenmode': 31}
MODE_ADDR = 0x0087099C
# libretro device ids for port A (flycast libretro.cpp RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_JOYPAD, n))
DEVICES = {'stock': 0x001, 'twin': 0x201, 'arcade': 0x401, 'full': 0xA01}

class ScriptError(Exception): pass

SEG_MAX = 7200   # user 2026-12-09: in-game testing lasts no longer than 2 minutes a segment: every wait / press_until
                 # step is capped at 7200 fields (2 emulated minutes); a step that needs longer fails the run
def seg(t): return min(int(t), SEG_MAX)

def parse_arg(rest):
    """TEXT, "TEXT" or /RE/ followed by optional words -> (kind, text, remaining words)"""
    rest = rest.strip()
    if rest.startswith('/'):
        j = rest.rfind('/')
        if j == 0: raise ScriptError('unterminated /regex/')
        return 'r', rest[1:j], rest[j + 1:].split()
    if rest.startswith('"'):
        j = rest.find('"', 1)
        if j < 0: raise ScriptError('unterminated "string"')
        return 's', rest[1:j], rest[j + 1:].split()
    w = rest.split()
    if not w: raise ScriptError('missing argument')
    return 's', w[0], w[1:]

class Compiler:
    def __init__(self):
        self.out, self.expect, self.absent = [], [], []
        self.mask = 0; self.lx = self.ly = self.lt = self.rt = 0
        self.hold, self.gap, self.timeout = 6, 8, 1800
        self.depth = 0
        self.device = None
    def names(self, words):
        m, lt, rt = 0, None, None
        for w in ' '.join(words).replace('+', ' ').split():
            n = ALIAS.get(w.upper(), w.upper())
            if n == 'LT': lt = 255
            elif n == 'RT': rt = 255
            elif n in RETRO: m |= RETRO[n]
            else: raise ScriptError('unknown button %r' % w)
        return m, lt, rt
    def pad(self): self.out.append('B %x %d %d %d %d' % (self.mask, self.lx, self.ly, self.lt, self.rt))
    def wait(self, n):
        if n > 0: self.out.append('F %d' % n)
    def mode_step(self, spec, tmo):
        ids = [MODES[x.lower()] if x.lower() in MODES else int(x, 0) for x in spec.split('|')]
        if len(ids) == 1: return 'M %d 0x%08X == %x' % (tmo, MODE_ADDR, ids[0])
        if max(ids) > 31: raise ScriptError('mode set: ids 0..31')
        return 'M %d 0x%08X in %x' % (tmo, MODE_ADDR, sum(1 << i for i in set(ids)))
    def mem_step(self, a, tmo):
        if a[1] not in ('==', '!=', '>=', '<=', '&', '!&', 'in'): raise ScriptError('bad operator %r' % a[1])
        return 'M %d %s %s %x' % (tmo, a[0], a[1], int(a[2], 0))
    def cmd(self, line, where):
        w = line.split()
        c, a = w[0].lower(), w[1:]
        rest = line[len(w[0]):]
        if c == 'wait': self.wait(int(a[0]))
        elif c in ('hold', 'press'):
            nm = [x for x in a if not x.isdigit()]; nums = [int(x) for x in a if x.isdigit()]
            m, lt, rt = self.names(nm)
            self.mask |= m
            if lt is not None: self.lt = lt
            if rt is not None: self.rt = rt
            self.pad()
            if c == 'press':
                self.wait(nums[0] if nums else self.hold)
                self.mask &= ~m
                if lt is not None: self.lt = 0
                if rt is not None: self.rt = 0
                self.pad()
                self.wait(nums[1] if len(nums) > 1 else self.gap)
        elif c == 'release':
            if not a: self.mask = 0; self.lx = self.ly = self.lt = self.rt = 0
            else:
                m, lt, rt = self.names(a); self.mask &= ~m
                if lt is not None: self.lt = 0
                if rt is not None: self.rt = 0
            self.pad()
        elif c == 'stick':
            self.lx, self.ly = int(a[0]), int(a[1])
            if not (-128 <= self.lx <= 127 and -128 <= self.ly <= 127): raise ScriptError('stick range -128..127')
            self.pad()
        elif c == 'trigger':
            v = int(a[1])
            if not 0 <= v <= 255: raise ScriptError('trigger range 0..255')
            if a[0].upper() in ('L', 'LT', 'L1'): self.lt = v
            elif a[0].upper() in ('R', 'RT', 'R1'): self.rt = v
            else: raise ScriptError('trigger L|R')
            self.pad()
        elif c == 'repeat':
            for _ in range(int(a[0])): self.cmd(' '.join(a[1:]), where)
        elif c == 'wait_serial':
            k, t, more = parse_arg(rest)
            if k == 'r': re.compile(t)
            self.out.append('S %d %s %s' % (seg(int(more[0]) if more else self.timeout), k, t))
        elif c == 'wait_rumble':
            self.out.append('R %d %d %d %d' % (seg(int(a[3]) if len(a) > 3 else self.timeout), int(a[0]), int(a[1]), int(a[2])))
        elif c == 'wait_mem': self.out.append(self.mem_step(a, seg(int(a[3]) if len(a) > 3 else self.timeout)))
        elif c == 'wait_mode': self.out.append(self.mode_step(a[0], seg(int(a[1]) if len(a) > 1 else self.timeout)))
        elif c == 'press_until':
            kinds = ('mode', 'serial', 'mem')
            ki = next((i for i, x in enumerate(a) if x.lower() in kinds), None)
            if ki is None or ki == 0: raise ScriptError('press_until NAMES mode|serial|mem ...')
            m, lt, rt = self.names(a[:ki])
            if lt is not None or rt is not None: raise ScriptError('press_until: digital buttons only')
            kind, crest = a[ki].lower(), line.split(None, 1)[1]
            crest = crest[crest.index(a[ki]) + len(a[ki]):]
            every, tmo = 2 * self.hold, self.timeout
            mm = re.search(r'\s+every\s+(\d+)', crest)
            if mm: every = int(mm.group(1)); crest = crest[:mm.start()] + crest[mm.end():]
            mm = re.search(r'\s+timeout\s+(\d+)', crest)
            if mm: tmo = int(mm.group(1)); crest = crest[:mm.start()] + crest[mm.end():]
            mm = re.search(r'\s+soft\s*$', crest)
            soft = bool(mm)
            if mm: crest = crest[:mm.start()]
            if every < 4: raise ScriptError('every >= 4 (2 fields down, 2 up)')
            if kind == 'mode': sub = self.mode_step(crest.split()[0], 0)
            elif kind == 'mem': sub = self.mem_step(crest.split(), 0)
            else:
                k, t, more = parse_arg(crest)
                if k == 'r': re.compile(t)
                sub = 'S 0 %s %s' % (k, t)
            self.out.append('%s %d %d %x %s' % ('V' if soft else 'U', seg(tmo), every, m, sub))
        elif c == 'png':
            if not re.fullmatch(r'[A-Za-z0-9_.-]+', a[0]): raise ScriptError('png name: letters, digits, _ . -')
            self.out.append('P ' + a[0])
        elif c == 'dump':
            if not re.fullmatch(r'[A-Za-z0-9_.-]+', a[0]): raise ScriptError('dump name: letters, digits, _ . -')
            self.out.append('D ' + a[0])
        elif c == 'option':
            if '=' not in a[0]: raise ScriptError('option KEY=VALUE')
            self.out.append('O ' + a[0])
        elif c == 'mark': self.out.append('L ' + rest.strip())
        elif c == 'poke':
            if len(a) != 2: raise ScriptError('poke ADDR[,OFF..] VALUE')
            for x in a[0].split(','):
                if not re.fullmatch(r'&[A-Za-z_][A-Za-z0-9_]*', x): int(x, 0)
            self.out.append('W %s %x' % (a[0], int(a[1], 0) & 0xFFFFFFFF))
        elif c == 'trace':
            if len(a) != 2 or not re.fullmatch(r'[A-Za-z0-9_.-]+', a[1]): raise ScriptError('trace ADDR[,OFF..] NAME')
            for x in a[0].split(','): int(x, 0)
            self.out.append('T %s %s' % (a[0], a[1]))
        elif c in ('expect', 'expect_absent'):
            k, t, _ = parse_arg(rest)
            if k == 'r': re.compile(t)
            (self.expect if c == 'expect' else self.absent).append((k, t, where))
        elif c == 'set' and a and a[0] == 'device':
            if a[1].lower() not in DEVICES: raise ScriptError('set device ' + '|'.join(DEVICES))
            self.device = DEVICES[a[1].lower()]
        elif c == 'set':
            if a[0] not in ('hold', 'gap', 'timeout'): raise ScriptError('set hold|gap|timeout|device')
            setattr(self, a[0], int(a[1]))
        elif c == 'include': self.file(os.path.join(os.path.dirname(where.split(':')[0]), a[0]))
        elif c == 'end': self.out.append('X')
        else: raise ScriptError('unknown command %r' % c)
    def file(self, path):
        self.depth += 1
        if self.depth > 8: raise ScriptError('include depth')
        for i, line in enumerate(open(path), 1):
            s = line.strip()
            if not s or s.startswith('#'): continue
            where = '%s:%d' % (path, i)
            self.out.append('L %s' % where)
            try: self.cmd(s, where)
            except ScriptError as e: raise ScriptError('%s: %s' % (where, e))
            except (IndexError, ValueError, KeyError) as e: raise ScriptError('%s: bad arguments (%s)' % (where, e))
        self.depth -= 1

def elf_symbols(path):
    """ELF32 little-endian .symtab -> {name: value} (the SH-4 link; no binutils needed)."""
    import struct
    d = open(path, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1: raise ScriptError('%s: not an ELF32 file' % path)
    shoff, shentsize, shnum = struct.unpack_from('<I', d, 0x20)[0], struct.unpack_from('<H', d, 0x2E)[0], struct.unpack_from('<H', d, 0x30)[0]
    sh = [struct.unpack_from('<IIIIIIIIII', d, shoff + k * shentsize) for k in range(shnum)]
    out = {}
    for h in sh:
        if h[1] != 2: continue                                   # SHT_SYMTAB
        strtab = sh[h[6]]; so = strtab[4]
        for k in range(h[5] // 16):
            nm, val = struct.unpack_from('<II', d, h[4] + k * 16)
            if nm:
                e = d.index(b'\0', so + nm); out[d[so + nm:e].decode('latin-1')] = val
    return out

def resolve_symbols(lines, content):
    """'W &name ...' steps -> the symbol's address (the content's ELF)."""
    if not any(' &' in l for l in lines): return lines
    elf = os.environ.get('RUN_ELF') or (content if content.endswith('.elf') else
                                        os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(content))), 'unleashed.elf'))
    if not os.path.exists(elf): raise ScriptError('poke &SYMBOL: no ELF for %s (%s; set RUN_ELF=)' % (content, elf))
    syms = elf_symbols(elf)
    def one(m):   # C names carry the SH ELF's leading underscore
        v = syms.get('_' + m.group(1), syms.get(m.group(1)))
        if v is None: raise ScriptError('poke &%s: no such symbol in %s' % (m.group(1), elf))
        return '0x%08X' % v
    return [re.sub(r'&([A-Za-z_][A-Za-z0-9_]*)', one, l) if l.startswith('W ') else l for l in lines]

ENV_ID = ('FLYCAST_GDLAT', 'FLYCAST_FULLMMU', 'FLYCAST_CODECACHE', 'FLYCAST_WGUARD', 'FLYCAST_NORENDER', 'FLYCAST_DRAW')   # they change the machine
ACT = 'FBSRMUVWOX'   # compiled steps that act on the machine or on time; the others (L T P D) only look

def boot_file(track):
    """the disc's 1ST_READ.BIN, read through ISO 9660 (data track at LBA 45000, 2048- or 2352-byte sectors)"""
    f = open(track, 'rb'); raw = f.read(12) == b'\0' + b'\xff' * 10 + b'\0'
    def rd(lba, n):
        out = b''
        for k in range((n + 2047) // 2048): f.seek((lba - 45000 + k) * (2352 if raw else 2048) + (16 if raw else 0)); out += f.read(2048)
        return out[:n]
    r = rd(45016, 2048)[156:]; d = rd(int.from_bytes(r[2:6], 'little'), int.from_bytes(r[10:14], 'little')); i = 0
    while i < len(d):
        if not d[i]: i = (i // 2048 + 1) * 2048; continue
        if d[i + 33:i + 33 + d[i + 32]].split(b';')[0] == b'1ST_READ.BIN': return rd(int.from_bytes(d[i + 2:i + 6], 'little'), int.from_bytes(d[i + 10:i + 14], 'little'))
        i += d[i]
    raise OSError('no 1ST_READ.BIN in ' + track)

def state_ident(core, content, opts, device, env):
    """What a save state belongs to: core file, disc (path, size and date of every track), the program on it and its ELF,
    core options, the environment that changes the machine -> dict"""
    import hashlib
    def sha(p):
        with open(p, 'rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest()
    c = os.path.realpath(content); i = {'format': 1, 'core': sha(core), 'content': c}
    if c.endswith('.gdi'):
        t = [l.split() for l in open(c).read().splitlines()[1:] if l.strip()]
        files = [os.path.join(os.path.dirname(c), x[4].strip('"')) for x in t]
        i['tracks'] = [[os.path.basename(x), os.stat(x).st_size, os.stat(x).st_mtime_ns] for x in files]
        i['program'] = hashlib.sha256(boot_file(next(x for x, w in zip(files, t) if w[1] == '45000'))).hexdigest()
        elf = os.environ.get('RUN_ELF') or os.path.join(os.path.dirname(os.path.dirname(c)), 'unleashed.elf')
    else: elf = c
    i['elf'] = sha(elf) if os.path.exists(elf) else None
    i['options'] = sorted(opts); i['device0'] = device; i['env'] = {k: env[k] for k in ENV_ID if k in env}
    return i

def state_read(path):
    """a state file's ident (dict) and the acting steps that ran before it was saved"""
    import json, struct
    with open(path, 'rb') as f:
        if f.readline() != b'DCFLYST1\n': raise ScriptError('%s is not a state file' % path)
        ident = json.loads(f.readline())
        while True:
            h = f.read(16)
            if len(h) < 16: raise ScriptError('%s is cut short' % path)
            n = struct.unpack('<Q', h[8:])[0]
            if h[:4] == b'STEP': return ident, [l.split('\t', 1)[1] for l in f.read(n).decode().splitlines()]
            f.seek(n, 1)

def early_window(steps, env):
    """the cache model and the PVR times start at a mark (a text in input.log): None, or the one that `steps` hold"""
    marks = [('FLYCAST_CACHESIM', m) for m in re.findall(r'mark=([^;@]+)', env.get('FLYCAST_CACHESIM', ''))]
    marks += [('FLYCAST_PVRMS', x.rpartition('@')[0]) for x in env.get('FLYCAST_PVRMS', '').split(';') if '@' in x]
    for v, m in marks:
        if any(l[0] == 'L' and m in l for l in steps): return '%s, which starts at mark %r before the state' % (v, m)

def state_check(path, ident, steps, env):
    """None, or why this run cannot start from the state"""
    old, ran = state_read(path)
    bad = [k for k in sorted(set(old) | set(ident)) if old.get(k) != ident.get(k)]
    if bad: return 'made with another %s' % ', '.join('%s (%s, now %s)' % (k, str(old.get(k))[:90], str(ident.get(k))[:90]) for k in bad)
    i = 0
    for want in ran:
        while i < len(steps) and steps[i][0] not in ACT: i += 1
        if i == len(steps) or steps[i] != want: return 'the pad must begin like the one that made it: step %d is %r, there %r' % (i + 1, steps[i] if i < len(steps) else 'end', want)
        i += 1
    return early_window(steps[:i], env)

def matches(kind, text, line): return re.search(text, line) is not None if kind == 'r' else text in line

def gpu_env():
    """Host GPU for the emulator's renderer (Mesa) -> environment additions. Emulated behaviour does not depend on the
    host renderer (serial / memtrace / audio.wav byte-identical; ~0.1% of frames.csv 'changed' flags differ).
    - a native DRM driver this user may open: laptop HD 4000 (i915), b50 DR 598 s vs 1,003 s on llvmpipe.
    - else llvmpipe (frontend.c's default). Steam Deck WSL2: /dev/dri is a faux node; Mesa's d3d12 driver reaches the
      GPU through /dev/dxg (GALLIUM_DRIVER=d3d12: "D3D12 (AMD Custom GPU 0405)", GL 4.2), but Flycast dies with SIGSEGV
      right after renderer init on it (Mesa 26.0.8, 2026-12-13); no Vulkan ICD for zink. The Deck stays on llvmpipe.
    An explicit LIBGL_ALWAYS_SOFTWARE / GALLIUM_DRIVER in the environment wins."""
    if 'LIBGL_ALWAYS_SOFTWARE' in os.environ or 'GALLIUM_DRIVER' in os.environ: return {}
    drv = os.path.basename(os.path.realpath('/sys/class/drm/renderD128/device/driver'))
    if drv in ('i915', 'xe', 'amdgpu') and os.access('/dev/dri/renderD128', os.R_OK | os.W_OK): return {'LIBGL_ALWAYS_SOFTWARE': '0'}
    return {'LIBGL_ALWAYS_SOFTWARE': '1'}

def emu_mem_ok(core='', keep=600):
    """Room for one more emulator (MiB): it grows to about 1.2 GB over minutes (-keep cores: 0.4 GB, 0.6 reserved), so the growth still to come of the ones
    running is reserved too. With none running the answer is always yes. (Six at once took the Deck down, 2026-12-22.)"""
    full = lambda c: 600 if '-keep/' in c else 1250
    late = n = 0
    for p in os.listdir('/proc'):
        if not p.isdigit(): continue
        try:
            if not open('/proc/%s/comm' % p).read().startswith('flycast-headles'): continue
            need = full(open('/proc/%s/cmdline' % p).read())
            kb = sum(int(l.split()[1]) for l in open('/proc/%s/status' % p) if l.startswith(('VmRSS', 'VmSwap')))
        except (OSError, ValueError): continue
        n += 1; late += max(0, need - kb // 1024)
    avail = next(int(l.split()[1]) for l in open('/proc/meminfo') if l.startswith('MemAvailable')) // 1024
    return n == 0 or avail - late >= full(core) + keep


def main(argv):
    if len(argv) < 2 or argv[0] in ('-h', '--help'): print(__doc__); return 2
    script, content = argv[0], argv[1]
    opt = {'--out': None, '--fields': '216000', '--wall': '1800', '--tmo': None, '--system': None, '--png-every': '0',
           '--until-serial': None, '--save-state': None, '--load-state': None, '--fast': None, '--mem': os.environ.get('FLYCAST_MEM', '1400')}
    core_opts, ram32, compile_only, save_only, i = [], False, False, False, 2
    while i < len(argv):
        a = argv[i]
        if a == '--ram32':   # user rule 2026-12-09: stock 16 MiB only; no 32 MiB runs of any kind
            print('run_script: --ram32 is disabled: all testing runs on the stock 16 MiB Dreamcast', file=sys.stderr); return 2
        elif a == '--compile-only': compile_only = True
        elif a == '--save-only': save_only = True
        elif a == '--opt':
            if '32mb' in argv[i + 1]: print('run_script: 32 MiB core option refused (stock 16 MiB only)', file=sys.stderr); return 2
            core_opts.append(argv[i + 1]); i += 1
        elif a in opt: opt[a] = argv[i + 1]; i += 1
        else: print('unknown option', a); return 2
        i += 1
    if (opt['--fast'] or opt['--save-state'] or opt['--load-state']) and not os.environ.get('STATE_TEST'):
        print('run_script: save states (--fast, --save-state, --load-state) are off: a mission end ran a few us off after a restore (2026-12-24). '
              'Run without the option; the default core flycast-keep makes full runs fast', file=sys.stderr); return 2
    comp = Compiler()
    try: comp.file(script)
    except (ScriptError, OSError, re.error) as e: print('script error:', e); return 2
    name = os.path.splitext(os.path.basename(script))[0]
    out = opt['--out'] or os.path.join(PORT, 'build-input', 'run_' + name)
    if compile_only:
        sys.stdout.write('\n'.join(comp.out) + '\n'); return 0
    if not os.path.exists(content): print('no such content', content); return 2
    try: comp.out = resolve_symbols(comp.out, content)
    except (ScriptError, OSError) as e: print('script error:', e); return 2
    fe = os.environ.get('FLYCAST_INPUT_FE') or os.path.join(PORT, 'build-input', 'flycast-headless-state')
    std = os.path.expanduser('~/Downloads/saturncast-linux-x64/flycast'); fdir = os.environ.get('FLYCAST_DIR') or std + '-keep' * os.path.isdir(std + '-keep')
    if opt['--fast'] and os.path.exists(fdir.rstrip('/') + '-state/flycast_libretro.so'): fdir = fdir.rstrip('/') + '-state'
    here = os.path.dirname(os.path.abspath(__file__))
    srcs = [os.path.join(here, f) for f in ('mkfrontend.py', 'input_engine.c', 'state.c')]
    if not os.path.exists(fe) or any(os.path.getmtime(x) > os.path.getmtime(fe) for x in srcs):
        print('building', fe)
        os.makedirs(os.path.dirname(fe), exist_ok=True)   # fresh checkout / Deck tree: build-input/ does not exist yet
        subprocess.check_call([os.path.join(PORT, 'tools/memguard.sh'), '1200', sys.executable, srcs[0],
                               os.environ.get('FLYCAST_SRC', os.path.expanduser('~/src/flycast')),
                               os.environ.get('FRONTEND_C', os.path.expanduser('~/Downloads/saturncast-linux-x64/tools/flycast/frontend.c')), fe])
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    sysdir = opt['--system'] or os.path.join(out, 'system')
    os.makedirs(os.path.join(sysdir, 'dc'), exist_ok=True)
    steps = os.path.join(out, 'input.steps')
    open(steps, 'w').write('\n'.join(comp.out) + '\n')
    opts = ['reicast_hle_bios=enabled', 'reicast_threaded_rendering=disabled', 'reicast_emulate_framebuffer=enabled',
            'reicast_internal_resolution=640x480', 'reicast_analog_stick_deadzone=0%', 'reicast_trigger_deadzone=0%']
    if ram32: opts.append('reicast_dc_32mb_mod=enabled')
    opts += core_opts
    env = dict(os.environ, FLYCAST_SERIAL_CONSOLE='1')
    env.setdefault('FLYCAST_GDLAT', '1')     # GD-ROM seek/rotation/CAV transfer model (fork branch hw-gdlat); 0 = stock HLE
    env.setdefault('FLYCAST_FULLMMU', '1')   # forced full MMU (tools/run_flycast.sh); 0 = stock Flycast 2.7 behaviour
    cmd = [os.path.join(PORT, 'tools/memguard.sh'), opt['--mem'], fe, '--core', os.path.join(fdir, 'flycast_libretro.so'),
           '--content', os.path.abspath(content), '--out', os.path.abspath(out), '--system', os.path.abspath(sysdir),
           '--fields', opt['--fields'], '--wall-limit', opt['--wall'], '--input', os.path.abspath(steps)]
    if comp.device is not None: cmd += ['--device0', hex(comp.device)]
    # periodic PNGs at most every 600 fields (user 2026-12-13: screenshots froze the machine; named `png` steps stay)
    if int(opt['--png-every']): cmd += ['--png-every', str(max(600, int(opt['--png-every'])))]
    if opt['--until-serial']: cmd += ['--until-serial', opt['--until-serial']]
    for o in opts:
        if 'emulate_framebuffer' in o and not o.endswith('=enabled'): print('framebuffer emulation must stay enabled'); return 2
        cmd += ['--opt', o]
    fast = None                          # --fast: (state file, FE options that make it)
    if opt['--save-state'] or opt['--load-state'] or opt['--fast']:
        import hashlib, json
        try:
            core = os.path.join(fdir, 'flycast_libretro.so')
            with open(core, 'rb') as f:
                if b'DCPORT_STATE1' not in f.read(): raise ScriptError('the core in %s does not save all that its clock depends on; FLYCAST_DIR=~/Downloads/saturncast-linux-x64/flycast-state or flycast-model-state does' % fdir)
            ident = state_ident(core, content, opts, comp.device, env)
            vmu = os.path.exists(os.path.join(sysdir, 'dc', 'vmu_save_A1.bin'))
            def label_step(label):
                if label.startswith('field:'): int(label[6:]); return len(comp.out)
                k = next((k for k, l in enumerate(comp.out) if l in ('L ' + label, 'P ' + label)), None)
                if k is None: raise ScriptError('the script has no `mark` or `png` step %r' % label)
                if any(l[0] == 'O' for l in comp.out[:k]): raise ScriptError('no state after an `option` step')
                return k
            if opt['--save-state']:
                sf, at, label = opt['--save-state'].rpartition('@')
                if not at: raise ScriptError('--save-state FILE@LABEL')
                label_step(label)
                cmd += ['--save-state', os.path.abspath(sf), '--save-label', label] + ['--save-only'] * save_only
            if opt['--load-state']:
                if int(opt['--png-every']): raise ScriptError('--load-state: use `png` steps, not --png-every')
                if vmu: raise ScriptError('--load-state brings its own VMU image; %s has one' % sysdir)
                why = state_check(opt['--load-state'], ident, comp.out, env)
                if why: raise ScriptError('%s refused: %s' % (opt['--load-state'], why))
                cmd += ['--load-state', os.path.abspath(opt['--load-state'])]
            if opt['--fast'] and not (opt['--save-state'] or opt['--load-state']):
                label = opt['--fast']; k = label_step(label)
                why = ('--png-every' if int(opt['--png-every']) else 'the VMU image in ' + sysdir if vmu else 'a `field:` label' if label.startswith('field:')
                       else early_window(comp.out[:k], env))
                if why: print('--fast: a full run, because of', why)
                else:
                    key = json.dumps([ident, [l for l in comp.out[:k] if l[0] in ACT]], sort_keys=True)
                    d = os.environ.get('FLYCAST_STATES', '/tmp/dcport-states'); os.makedirs(d, exist_ok=True)
                    fast = (os.path.join(d, hashlib.sha256(key.encode()).hexdigest()[:20] + '.state'), label)
            cmd += ['--state-ident', json.dumps(ident, sort_keys=True)]
        except (ScriptError, OSError, ValueError, StopIteration) as e: print('state error:', e); return 2
    tmo = int(opt['--tmo'] or int(float(opt['--wall'])) + 120)
    # the machine-wide emulator slots of tools/run_flycast.sh
    # (FIFO: queue dcport-flycast.q/<prio><ns>.<pid>, only the oldest live waiter takes a slot; FLYCAST_PRIO=0 first).
    # The last slot is the gates' (tools/gates.sh runs at FLYCAST_PRIO=0): other runs use slots 0..N-2, so a gate starts
    # at once even when validation runs hold every other slot (g57 waited 6 min behind 4 of them, 2026-12-13)
    lockdir = os.environ.get('XDG_RUNTIME_DIR', '/tmp'); slots = int(os.environ.get('FLYCAST_SLOTS', '4')); fd = None; told = False
    qd = os.path.join(lockdir, 'dcport-flycast.q'); os.makedirs(qd, exist_ok=True)
    me = '%s%d.%d' % (os.environ.get('FLYCAST_PRIO', '1'), time.time_ns(), os.getpid()); open(os.path.join(qd, me), 'w').close()
    while fd is None:
        try: slots = int(open(os.path.join(lockdir, 'dcport-flycast.slots')).read())   # live override (raise / lower caps
        except (OSError, ValueError): pass                                              # without restarting waiters)
        head = None
        for f in sorted(os.listdir(qd)):
            try: os.kill(int(f.rsplit('.', 1)[1]), 0); head = f; break
            except PermissionError: head = f; break
            except (ProcessLookupError, ValueError):
                try: os.remove(os.path.join(qd, f))
                except OSError: pass
        if head is not None and head.rsplit('.', 1)[1] == str(os.getpid()) and emu_mem_ok(fdir + '/'):   # by pid: entries may be renamed
            for k in range(slots if me[0] == '0' or slots < 2 else slots - 1):
                f = open('%s/dcport-flycast.%d' % (lockdir, k), 'w')
                try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB); fd = f; break
                except OSError: f.close()
        if fd is None:
            if not told: print('waiting for a free emulator slot (or memory for one)', file=sys.stderr); told = True
            time.sleep(2)
    for f in os.listdir(qd):
        if f.endswith('.%d' % os.getpid()):
            try: os.remove(os.path.join(qd, f))
            except OSError: pass
    if fast:   # decided now, not before the queue: a run ahead in it may have made the state
        if os.path.exists(fast[0]):
            os.utime(fast[0]); mine = os.path.join(out, 'start.state')   # a link: the clean-up below cannot take it away
            try: os.link(fast[0], mine)
            except OSError: shutil.copy(fast[0], mine)
            cmd += ['--load-state', os.path.abspath(mine)]
        else: cmd += ['--save-state', fast[0], '--save-label', fast[1]]
        print('--fast:', 'starts from' if '--load-state' in cmd else 'a full run that makes', fast[0], flush=True)
        for f in os.listdir(os.path.dirname(fast[0])):   # 11 MB each: gone a day after their last use
            f = os.path.join(os.path.dirname(fast[0]), f)
            try:
                if time.time() - os.path.getmtime(f) > 86400: os.remove(f)
            except OSError: pass
    t0 = time.time()
    with open(os.path.join(out, 'stdout.txt'), 'w') as so, open(os.path.join(out, 'stderr.txt'), 'w') as se:
        print('GD-ROM latency model FLYCAST_GDLAT=%s (a core not built from hw-gdlat ignores it)' % env['FLYCAST_GDLAT'], flush=True)
        env.update(gpu_env())   # frontend.c defaults to llvmpipe
        if env['FLYCAST_FULLMMU'] == '0': del env['FLYCAST_FULLMMU']   # the core only tests that the variable exists
        # Early stop: a run whose serial already matched an expect_absent pattern has failed; it is stopped GRACE s after
        # the first hit (follow-on diagnostics still land) instead of burning its whole wall limit (a stage hang cost
        # 15-90 min of a shared emulator slot). RUN_SCRIPT_NO_ABORT=1 keeps the old behaviour.
        # cwd = this run's own directory: the core's RAM backing falls back to the CWD-relative file "dcnzorz_mem"
        # (O_TRUNC, no O_EXCL) when shm_open("/dcnzorz_mem", O_EXCL) meets another starting emulator's name; two
        # emulators falling back in one CWD share that inode = one guest RAM for both: both crash early in boot
        # (flycast core/linux/posix_vmem.cpp allocate_shared_filemem; 2026-12-13 pre-main boot crashes in pairs)
        p = subprocess.Popen(cmd, stdout=so, stderr=se, env=env, cwd=os.path.abspath(out))
        sp, pos, hit_t, rc = os.path.join(out, 'serial.txt'), 0, None, None
        absent = [] if os.environ.get('RUN_SCRIPT_NO_ABORT') == '1' else comp.absent
        grace = float(os.environ.get('RUN_SCRIPT_ABORT_GRACE', '30'))
        while rc is None:
            try: rc = p.wait(timeout=5)
            except subprocess.TimeoutExpired: pass
            if rc is not None: break
            if time.time() - t0 > tmo: p.kill(); p.wait(); rc = 'timeout'; break
            if hit_t is None and absent and os.path.exists(sp):
                with open(sp, 'rb') as f:
                    f.seek(pos); chunk = f.read(); cut = chunk.rfind(b'\n') + 1; pos += cut
                for line in chunk[:cut].decode('latin-1').splitlines():
                    if any(matches(k, t, line) for k, t, _ in absent):
                        hit_t = time.time(); print('early stop: %r (expect_absent), stopping in %.0f s' % (line[:120], grace), file=sys.stderr); break
            if hit_t is not None and time.time() - hit_t > grace: p.terminate()
    fd.close()
    if os.path.exists(os.path.join(out, 'start.state')): os.remove(os.path.join(out, 'start.state'))
    wall = time.time() - t0
    h = {}
    if os.path.exists(os.path.join(out, 'harness.txt')):
        for line in open(os.path.join(out, 'harness.txt')):
            if ' = ' in line: k, v = line.rstrip('\n').split(' = ', 1); h[k] = v
    serial = open(os.path.join(out, 'serial.txt'), errors='replace').read().splitlines() if os.path.exists(os.path.join(out, 'serial.txt')) else []
    res, fails = [], []
    ir = h.get('input_result', 'missing')
    res.append('input: result %s, steps %s/%s, fields %s (%s emulated s), wall %.0f s, stopped by %s, emulator rc %s' % (
        ir, h.get('input_steps_done', '?'), h.get('input_steps', '?'), h.get('fields', '?'), h.get('emulated_seconds', '?'),
        wall, h.get('stopped_by', '?'), rc))
    if ir not in ('end', 'done'):
        fs = h.get('input_fail_step', '-1')
        if fs in ('-1', '?') and h.get('input_steps_done', '?').isdigit():   # stopped from outside (serial/fields/wall)
            fs, ir = str(int(h['input_steps_done']) + 1), 'emulator stopped by %s' % h.get('stopped_by', '?')
        where = ''
        if fs.isdigit():
            for s in comp.out[:int(fs)][::-1]:
                if s.startswith('L ') and ':' in s: where = s[2:]; break
        fails.append('script did not complete (%s at step %s%s)' % (ir, fs, ', ' + where if where else ''))
    for k, t, where in comp.expect:
        ok = any(matches(k, t, l) for l in serial)
        res.append('expect %s %r: %s' % (where, t, 'ok' if ok else 'MISSING'))
        if not ok: fails.append('expect %r (%s)' % (t, where))
    for k, t, where in comp.absent:
        hit = next((l for l in serial if matches(k, t, l)), None)
        res.append('expect_absent %s %r: %s' % (where, t, 'ok' if hit is None else 'FOUND: ' + hit[:120]))
        if hit is not None: fails.append('absent %r found (%s)' % (t, where))
    try: eg = next((l.split(', ', 1)[1].split(', GL ')[0] for l in open(os.path.join(out, 'harness.log')) if '[harness] EGL ' in l), '?')
    except OSError: eg = '?'
    sw = env.get('LIBGL_ALWAYS_SOFTWARE') == '1'
    res.append('renderer: %s%s' % (eg, '' if sw or 'llvmpipe' not in eg else ' (WARNING: GPU chosen, Mesa fell back to llvmpipe)'))
    try: lazy = [l.strip() for l in open(os.path.join(out, 'stderr.txt'), errors='replace') if l.startswith('LAZYDRAW: ')]
    except OSError: lazy = []
    res.append('drawing: %s' % (lazy[-1][10:] if lazy else 'every scene'))
    res.append('rumble events %s; PNGs: %s' % (h.get('rumble_events', '0'),
               ' '.join(sorted(f for f in os.listdir(out) if f.endswith('.png'))) or 'none'))
    res.append('RESULT: %s%s' % ('PASS' if not fails else 'FAIL', '' if not fails else ' - ' + '; '.join(fails)))
    open(os.path.join(out, 'result.txt'), 'w').write('\n'.join(res) + '\n')
    print('\n'.join(res))
    print('output:', out)
    return 0 if not fails else 1

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
