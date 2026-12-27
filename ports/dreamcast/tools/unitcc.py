"""Unit compiles for tools/gamelink.py: precompiled system headers for mips2c units and Steam Deck compile slots.

Every mips2c unit starts with mips2c.PRELUDE, whose first lines include <stdint.h> <string.h> <math.h>; in C++ that
is libstdc++'s <cmath> (17.4k preprocessed lines): ~70% of a median unit's compile (laptop: 0.50 s -> 0.15 s).
- PCH: those include lines, precompiled once per flag set (build/game/pch/<key>/), are -include'd ahead of the unit;
  the unit's own #includes are then no-ops (include guards). Same object bytes: GCC restores the parser state after the
  headers. The unit key (gamelink.unit_key) stays on the command line without the PCH; a missing / stale / rejected
  PCH only costs time (GCC parses the header text instead).
- Deck slots: a laptop gamelink also compiles mips2c units on the Steam Deck (ssh alias dcdeck, docs/BUILD_PERF.md):
  one ssh session runs a small compile server (SERVER below, sent over stdin: no Deck tree needed); a unit's text goes
  out, the object comes back and the usual post-processing (nm, objcopy, store) runs here. Used only when the Deck's
  toolchain fingerprint equals this host's (same compiler, same system headers) and the unit reads nothing but those
  system headers (its #includes are exactly the PRELUDE's and their dependency closure lies in the toolchain): the -I
  directories are then irrelevant and the object is the one this host would produce. Local slots are taken first;
  the Deck takes the overflow. A dropped link or any remote error compiles the unit here (no unit is lost).
"""
import hashlib, json, os, re, shutil, subprocess, threading, time

DECK = os.environ.get('DECK', 'dcdeck')
INC_RE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)

def sys_includes(prelude):
    """The leading #include lines of the mips2c prelude (after its comment line), or None when the prelude includes
    anything later (the PCH must be exactly the unit's first tokens)."""
    lines = prelude.splitlines(True); k = 0
    while k < len(lines) and lines[k].lstrip().startswith('/*') and lines[k].rstrip().endswith('*/'): k += 1
    head = []
    while k < len(lines) and INC_RE.match(lines[k]): head.append(lines[k]); k += 1
    if not head or INC_RE.search(''.join(lines[k:])): return None
    return ''.join(head)

def tool_id(root):
    """Toolchain fingerprint (file names, sizes, mtimes; tools/deck/deck.sh deps copies with rsync -a)."""
    p = subprocess.Popen(f'cd {root} && find . -type f -printf "%P %s %Ts\\n" | LC_ALL=C sort | sha1sum', shell=True,
                         stdout=subprocess.PIPE, text=True)
    o = p.communicate()[0]
    return o.split()[0] if p.returncode == 0 and o else None

# compile server (Deck side): JSON header line + payload per message, replies likewise; jobs run in parallel
SERVER = r'''
import json, os, shutil, subprocess, sys, tempfile, threading, time
from concurrent.futures import ThreadPoolExecutor
inp, out = sys.stdin.buffer, sys.stdout.buffer; wl = threading.Lock(); T = tempfile.mkdtemp(prefix='dcport-rcc-'); PCH = {}
def reply(h, data=b''):
    h['n'] = len(data)
    with wl: out.write(json.dumps(h).encode() + b'\n' + data); out.flush()
def mem_ok():
    try: return int(next(l for l in open('/proc/meminfo') if l.startswith('MemAvailable:')).split()[1]) > 700 * 1024
    except Exception: return True
def job(h, data):
    d = os.path.join(T, str(h['id'])); os.makedirs(d)
    try:
        src = os.path.join(d, h['name']); open(src, 'wb').write(data)
        while not mem_ok(): time.sleep(0.5)
        if h['op'] == 'pch':
            r = subprocess.run([h['cc']] + h['argv'] + ['-x', 'c++-header', src, '-o', src + '.gch'], capture_output=True)
            if r.returncode == 0: PCH[h['key']] = src
            return reply({'id': h['id'], 'rc': r.returncode, 'err': r.stderr.decode(errors='replace')[-2000:]})
        pch = ['-include', PCH[h['pch']]] if h.get('pch') in PCH else []
        r = subprocess.run([h['cc']] + h['argv'] + pch + [src, '-o', src + '.o'], capture_output=True)
        reply({'id': h['id'], 'rc': r.returncode, 'err': r.stderr.decode(errors='replace')[-2000:]},
              open(src + '.o', 'rb').read() if r.returncode == 0 else b'')
    except Exception as e: reply({'id': h['id'], 'rc': -1, 'err': 'rcc: %r' % e})
    finally:
        if h['op'] != 'pch': shutil.rmtree(d, ignore_errors=True)
ex = None
try:
    while True:
        l = inp.readline()
        if not l: break
        h = json.loads(l); data = inp.read(h.get('n', 0))
        if h['op'] == 'hello':
            r = subprocess.run('cd %s && find . -type f -printf "%%P %%s %%Ts\\n" | LC_ALL=C sort | sha1sum' % h['root'], shell=True, capture_output=True, text=True)
            j = max(1, min(h['jobs'], (os.cpu_count() or 4) - 2)); ex = ThreadPoolExecutor(j)
            reply({'id': h['id'], 'tid': r.stdout.split()[0] if r.stdout else None, 'jobs': j}); continue
        ex.submit(job, h, data)
finally:
    shutil.rmtree(T, ignore_errors=True); os._exit(0)
'''

class Remote:
    """One ssh session to the Deck's compile server. call() blocks until the reply; None = link lost / not usable."""
    BOOT = 'import sys; exec(sys.stdin.buffer.read(int(sys.stdin.buffer.readline())))'
    def __init__(self, root, jobs, argv=None):   # argv: the server command (tests: a local python3)
        argv = argv or ['ssh', '-T', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', '-o', 'ServerAliveInterval=10',
                        '-o', 'ServerAliveCountMax=3', DECK, f"nice -n 10 python3 -u -c '{self.BOOT}'"]
        self.p = subprocess.Popen(argv, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        code = SERVER.encode(); self.p.stdin.write(b'%d\n' % len(code) + code); self.p.stdin.flush()
        self.wl = threading.Lock(); self.pend = {}; self.n = 0; self.alive = True; self.free = 0
        threading.Thread(target=self._read, daemon=True).start()
        h, _ = self.call({'op': 'hello', 'root': root, 'jobs': jobs}, timeout=60) or ({}, b'')
        self.tid, self.jobs = h.get('tid'), h.get('jobs', 0)
    def _read(self):
        try:
            while True:
                l = self.p.stdout.readline()
                if not l: break
                h = json.loads(l); data = self.p.stdout.read(h['n'])
                if len(data) != h['n']: break
                e = self.pend.pop(h['id'], None)
                if e: e[1].append((h, data)); e[0].set()
        except Exception: pass
        self.alive = False
        for e in list(self.pend.values()): e[0].set()
    def call(self, h, data=b'', timeout=None):
        if not self.alive: return None
        ev = threading.Event(); res = []
        with self.wl:
            self.n += 1; h = dict(h, id=self.n, n=len(data)); self.pend[self.n] = (ev, res)
            try: self.p.stdin.write(json.dumps(h).encode() + b'\n' + data); self.p.stdin.flush()
            except OSError: self.alive = False; self.pend.pop(self.n, None); return None
        ev.wait(timeout)
        return res[0] if res else None
    def close(self):
        self.alive = False
        try: self.p.stdin.close(); self.p.wait(10)
        except Exception: self.p.kill()

class Done:   # subprocess.CompletedProcess subset compile_one reads
    def __init__(self, rc, err): self.returncode, self.stderr = rc, err

class UnitCC:
    """compile(cmd, txt): run a gamelink unit compile (cmd = [CXX] + flags + [src, '-o', obj]) on a free slot."""
    def __init__(self, out, jobs, cxx, inc_dirs, prelude, stat, remote_jobs=6, server_argv=None, run=None):   # run(cmd) -> (exit status, stderr): how a local compile is started
        self.run = run or (lambda cmd: (lambda r: (r.returncode, r.stderr))(subprocess.run(cmd, capture_output=True, text=True)))
        self.out, self.cxx, self.inc_dirs, self.stat = out, cxx, [os.path.realpath(d) for d in inc_dirs], stat
        self.hdr = sys_includes(prelude) if prelude else None; self.prelude = prelude
        self.hdr_names = sorted(set(INC_RE.findall(self.hdr))) if self.hdr else []
        self.cv = threading.Condition(); self.lfree = jobs; self.remote = None; self.tid = None
        self.pch = {}; self.pch_lock = threading.Lock(); self.rpch = {}
        self.cc = shutil.which(cxx) or cxx; self.root = os.path.dirname(os.path.dirname(os.path.realpath(self.cc)))
        self.max_remote = remote_jobs; self.connecting = False; self.last_try = 0.0; self.server_argv = server_argv
        self.deck = bool(self.hdr and remote_jobs and (server_argv or self._deck_configured()))
        if self.deck: self._reconnect()
    def _deck_configured(self):   # an ssh alias for the Deck exists on this host (not on the Deck itself)
        try:
            r = subprocess.run(['ssh', '-G', DECK], capture_output=True, text=True, timeout=10)
            return r.returncode == 0 and ('hostname ' + DECK) not in r.stdout.splitlines()
        except Exception: return False
    def _reconnect(self):   # under self.cv or at init; the wired link / WSL portproxy drops now and then
        if self.connecting or time.time() - self.last_try < 30: return
        self.connecting = True; self.last_try = time.time()
        threading.Thread(target=self._connect, daemon=True).start()
    def _connect(self):
        t = time.time(); rem = None
        try:
            if self.tid is None: self.tid = tool_id(self.root)
            rem = Remote(self.root, self.max_remote, self.server_argv)
            if not rem.tid or rem.jobs < 1: self.stat('cc: Deck connect failed (no answer)'); rem.close(); rem = None
            elif rem.tid != self.tid:   # another toolchain: never in this run
                self.stat(f'cc: Deck slots off (toolchain {rem.tid} vs {self.tid})'); rem.close(); rem = None; self.deck = False
        except Exception as e: self.stat(f'cc: Deck connect failed ({type(e).__name__})'); rem = None
        with self.cv:
            if rem is not None:
                old, self.remote = self.remote, rem; rem.free = rem.jobs
                if old: old.close()
                self.stat(f'cc: Deck slots on ({rem.jobs})', time.time() - t)
            self.connecting = False; self.cv.notify_all()
    def extra_threads(self): return self.max_remote if self.deck else 0   # workers that wait on Deck slots
    def _flags(self, cmd):   # PCH flags: the unit's without -c and -D (no system header reads FAMILY_INSTANCE; GCC
        return [c for c in cmd[1:-3] if c != '-c' and not c.startswith(('-D', '-fplugin'))]   # rejects a PCH a -D macro would change; blkpack.so acts on RTL only)
    def _pch_key(self, flags): return hashlib.sha1(('\0'.join([self.cc] + flags) + '\0' + self.hdr).encode()).hexdigest()[:16]
    def _local_pch(self, flags):
        """-> header path whose .gch matches these flags, or None (built once per run per flag set)."""
        k = self._pch_key(flags)
        with self.pch_lock:
            if k in self.pch: return self.pch[k]
            d = os.path.join(self.out, 'pch', k); h = os.path.join(d, 'm2c_sys.h'); ok = None
            try:
                if os.path.isdir(os.path.dirname(d)):
                    for o in os.listdir(os.path.dirname(d)):   # other flag sets / older headers
                        if o != k and o not in self.pch: shutil.rmtree(os.path.join(os.path.dirname(d), o), ignore_errors=True)
                if not os.path.exists(h + '.gch'):
                    os.makedirs(d, exist_ok=True); open(h, 'w').write(self.hdr)
                    t = time.time()
                    r = subprocess.run([self.cc] + flags + ['-x', 'c++-header', h, '-o', h + '.gch.tmp'], capture_output=True, text=True)
                    if r.returncode == 0: os.replace(h + '.gch.tmp', h + '.gch')
                    self.stat('cc: PCH built', time.time() - t)
                if os.path.exists(h + '.gch') and self._sys_only(flags, h): ok = h
            except OSError: ok = None
            self.pch[k] = ok
            return ok
    def _sys_only(self, flags, h):
        """The header's dependency closure lies in the toolchain (no -I directory supplies any of it)."""
        r = subprocess.run([self.cc] + flags + ['-M', '-x', 'c++', h], capture_output=True, text=True)
        if r.returncode: return False
        deps = [os.path.realpath(p) for p in r.stdout.replace('\\\n', ' ').split()[1:] if not p.endswith(':')]
        deps = [p for p in deps if p != os.path.realpath(h)]
        return bool(deps) and all(p.startswith(self.root + os.sep) for p in deps) \
            and not any(p.startswith(d + os.sep) for p in deps for d in self.inc_dirs)
    def _remote_pch(self, rem, flags):   # per connection (a new server has no PCH)
        k = self._pch_key(flags)
        with self.pch_lock:
            if (rem, k) not in self.rpch:
                r = rem.call({'op': 'pch', 'cc': self.cc, 'argv': flags, 'name': 'm2c_sys.h', 'key': k}, self.hdr.encode(), timeout=300)
                self.rpch[(rem, k)] = bool(r and r[0].get('rc') == 0)
            return k if self.rpch[(rem, k)] else None
    def eligible(self, cmd, txt):
        """mips2c unit whose only #includes are the prelude's leading system includes."""
        return bool(self.hdr) and '/mips2c/' in cmd[-3] and txt.startswith(self.prelude) \
            and sorted(set(INC_RE.findall(txt))) == self.hdr_names
    def _take(self, deck_ok):   # -> 'local' or the Remote whose slot was taken
        with self.cv:
            while True:
                if self.lfree: self.lfree -= 1; return 'local'
                if deck_ok and self.deck:
                    rem = self.remote
                    if rem is not None and rem.alive and rem.free: rem.free -= 1; return rem
                    if rem is None or not rem.alive: self._reconnect()
                self.cv.wait(1.0)
    def _give(self, where):
        with self.cv:
            if where == 'local': self.lfree += 1
            else: where.free += 1
            self.cv.notify_all()
    def compile(self, cmd, txt):
        ok = self.eligible(cmd, txt); where = self._take(ok and not any(c.startswith('-fplugin') for c in cmd))   # no plugins on the Deck side
        if where != 'local':
            try: r = self._deck(where, cmd, txt)
            finally: self._give(where)
            if r is not None: return r
            where = self._take(False)   # link lost / remote error: compile here
        try:
            h = self._local_pch(self._flags(cmd)) if ok else None
            run = cmd[:-3] + ['-include', h] + cmd[-3:] if h else cmd
            t = time.time(); r = self.run(run)
            self.stat('cc: local' + (' (PCH)' if h else ''), time.time() - t)
            return Done(*r)
        finally: self._give('local')
    def _deck(self, rem, cmd, txt):
        if self._local_pch(self._flags(cmd)) is None: return None   # dependency closure not proven system-only
        rargv = [c for c in cmd[1:-3] if not c.startswith('-I')]   # -I dirs: not read by these units (_sys_only)
        k = self._remote_pch(rem, [c for c in rargv if c != '-c' and not c.startswith('-D')])
        t = time.time()
        r = rem.call({'op': 'cc', 'cc': self.cc, 'argv': rargv, 'name': os.path.basename(cmd[-3]), 'pch': k},
                     open(cmd[-3], 'rb').read(), timeout=900)   # the file's bytes (gamelink's txt may be a lossy decode)
        if r is None or r[0].get('rc') != 0:
            self.stat('cc: Deck failed -> local'); return None
        obj = cmd[-1]; tmp = f'{obj}.{threading.get_ident()}.rcc.tmp'
        with open(tmp, 'wb') as f: f.write(r[1])
        os.replace(tmp, obj); self.stat('cc: Deck' + (' (PCH)' if k else ''), time.time() - t)
        return Done(0, r[0].get('err', ''))
    def close(self):
        self.deck = False
        if self.remote: self.remote.close()
