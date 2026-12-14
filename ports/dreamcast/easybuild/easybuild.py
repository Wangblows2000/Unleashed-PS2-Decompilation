#!/usr/bin/env python3
"""Sonic Unleashed Dreamcast easy builder. You supply YOUR OWN PS2 disc (ISO) or its folder; you get a GDI or a CDI.

GUI:  python3 easybuild.py
CLI:  python3 easybuild.py --iso game.iso --gdi        (or --folder DIR, --cdi)
      --dry-run      print the exact commands, run nothing (ISO is not extracted)
      --extract-only extract the ISO into the work folder and stop
      --mode native|docker|bundle   force the build mode (default: bundle when run from the self-contained builder zip,
                     else native when the local toolchain is complete, else docker)
      --work DIR  --out DIR  --jobs N
No game data is bundled or downloaded; python standard library only.
"""
import argparse, os, platform, queue, re, shutil, subprocess, sys, threading, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import isoread  # noqa: E402

REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
DC = os.path.join(REPO, 'ports', 'dreamcast')
IMAGE = 'unleashed-dc-easybuild'
VOLUME = 'unleashed-dc-work'
HOME = os.path.expanduser('~')
WIN = platform.system() == 'Windows'
DEF_WORK = os.path.join(HOME, 'UnleashedDC-work')
DEF_OUT = os.path.join(HOME, 'UnleashedDC-disc')
NEED_GAME = [('SLUS_218.46',), ('PS2ROOT', 'ONEPS2.AFS'), ('PS2ROOT', 'BIN'), ('PS2ROOT', 'ADX'), ('PS2ROOT', 'MODULES', 'SNDFI.IRX')]
# self-contained builder zip (easybuild/package.sh): easybuild/ sits next to sonicdc-run.sh, which runs the build in the
# bundled rootfs (toolchain, python, tools); the host only needs python3 + tkinter for this window
BUNDLE_RUN = os.path.join(os.path.dirname(HERE), 'sonicdc-run.sh')
BUNDLED = os.path.exists(BUNDLE_RUN) and not WIN
HINT_DOCKER = ('Docker is needed but not found/running. Windows: install "Docker Desktop" (free, needs WSL2: run '
               '"wsl --install" in an admin PowerShell, reboot), start it, then run this again. '
               'Linux: install docker or podman.')


# ---------------------------------------------------------------- game data
def find_game_root(path):
    """folder holding SLUS_218.46 + PS2ROOT (the given folder, a child, or its parent)"""
    cands = [path]
    try:
        cands += [os.path.join(path, d) for d in sorted(os.listdir(path))]
    except OSError:
        pass
    cands.append(os.path.dirname(os.path.abspath(path)))
    for c in cands:
        if os.path.isdir(c) and all(os.path.exists(os.path.join(c, *p)) for p in NEED_GAME):
            return os.path.abspath(c)
    return None


def missing_parts(path):
    return ['/'.join(p) for p in NEED_GAME if not os.path.exists(os.path.join(path, *p))]


def prepare_game(src, is_iso, work, log, progress=None, dry=False):
    """returns the game folder (extracted from the ISO into work/game when needed)"""
    if not is_iso:
        g = find_game_root(src)
        if not g:
            raise SystemExit('This folder does not look like the Sonic Unleashed PS2 disc. It must contain '
                             'SLUS_218.46 and a PS2ROOT folder (missing: %s).' % ', '.join(missing_parts(src)))
        log('Using game folder %s' % g)
        return g
    dest = os.path.join(work, 'game')
    if dry:
        log('[dry-run] would extract %s -> %s' % (src, dest))
        return dest
    free = shutil.disk_usage(os.path.dirname(os.path.abspath(work)) if not os.path.isdir(work) else work).free
    if free < 12 * 2**30:
        log('WARNING: only %.1f GB free here; the build needs about 40 GB.' % (free / 2**30))
    if os.path.isdir(dest):
        shutil.rmtree(dest)
    log('Reading the disc image (this takes a few minutes)...')
    files = isoread.extract(src, dest, progress)
    log('Extracted %d files.' % len(files))
    g = find_game_root(dest)
    if not g:
        raise SystemExit('The ISO does not look like Sonic Unleashed (PS2). Missing: %s' % ', '.join(missing_parts(dest)))
    return g


# ---------------------------------------------------------------- build plan
def cdi4dc_path():
    for c in (os.environ.get('CDI4DC'), shutil.which('cdi4dc'), os.path.join(HOME, 'Desktop/srdc_kit/bin/cdi4dc')):
        if c and os.path.exists(c):
            return c
    return None


def native_missing():
    """what is absent for a native build (empty list = native possible)"""
    if WIN:
        return ['native builds are Linux-only']
    m = []
    for label, p in (('KOS toolchain (/opt/toolchains/kos/environ.sh)', '/opt/toolchains/kos/environ.sh'),
                     ('sh-elf compiler (/opt/toolchains/sh-elf)', '/opt/toolchains/sh-elf/bin/sh-elf-objcopy'),
                     ('ffmpeg (~/src/ffmpeg/inst/bin/ffmpeg)', os.path.join(HOME, 'src/ffmpeg/inst/bin/ffmpeg')),
                     ('vgmstream (~/src/vgmstream/build/cli/vgmstream-cli)', os.path.join(HOME, 'src/vgmstream/build/cli/vgmstream-cli')),
                     ('pvrtex (~/src/pvrtex/pvrtex)', os.path.join(HOME, 'src/pvrtex/pvrtex')),
                     ('python venv with rabbitizer (~/src/venv)', os.path.join(HOME, 'src/venv/bin/python'))):
        if not os.path.exists(p):
            m.append(label)
    for t in ('make', 'mkisofs'):
        if not shutil.which(t):
            m.append(t)
    if not cdi4dc_path():
        m.append('cdi4dc ($CDI4DC)')
    return m


def container_tool():
    for t in ('docker', 'podman'):
        exe = shutil.which(t)
        if exe:
            try:
                if subprocess.run([exe, 'info'], capture_output=True, timeout=60).returncode == 0:
                    return exe
            except (OSError, subprocess.SubprocessError):
                pass
    return None


def default_jobs():
    return max(1, min(4, os.cpu_count() or 2))


def make_target(kind, dev=False):
    # release (default): the dist profile, every debug switch off + NOSTATS=1, explicit PROF=0 so config left by an
    # earlier dev build cannot leak in. dev (--debug-tools): the plain dev profile of the same disc (dev GDI / CDI: dummy movies; release GDI / CDI: real movies).
    if dev:
        return 'gdi' if kind == 'gdi' else 'MOVIES=0 cdi'
    return 'PROF=0 dist' if kind == 'gdi' else 'PROF=0 dist-cdi'


def plan(kind, game, out, mode, jobs, tool=None, dev=False):
    """-> (steps, result_path_or_None). steps = list of (title, argv, env, cwd)"""
    steps = []
    if mode == 'bundle':
        argv = [BUNDLE_RUN, '--folder' if os.path.isdir(game) else '--iso', game, '--' + kind, '--out', out, '--jobs', str(jobs)]
        if WORK_ARG[0]:
            argv += ['--work', WORK_ARG[0]]
        steps.append(('Build with the bundled tools (takes hours)', argv + (['--debug-tools'] if dev else []), {}, None))
        return steps, out
    if mode == 'native':
        env = {'CDI4DC': cdi4dc_path() or ''}
        # tools read the original executable at REPO/orig/SLUS_218.46 (vu1_extract, gamelink, overlays, ...): a fresh
        # source tree (bundle snapshot, clean checkout) has no orig/, so it links to the user's disc
        orig = os.path.join(REPO, 'orig')
        if not os.path.exists(os.path.join(orig, 'SLUS_218.46')):
            steps.append(('Link the game executable into the source tree', ['@origlink', game, orig], {}, None))
        script = '. ./env.sh && unset PROF && make -j%d GAME=%s %s' % (jobs, shell_q(game), make_target(kind, dev))
        steps.append(('Build (takes hours)', ['bash', '-c', script], env, DC))
        src = os.path.join(DC, 'build', 'gdi' if dev else 'dist') if kind == 'gdi' else os.path.join(DC, 'build', 'unleashed.cdi')
        steps.append(('Copy disc to the output folder', ['@copy', src, out], {}, None))
        return steps, out
    tool = tool or 'docker'
    steps.append(('Prepare the build image (first time: hours)',
                  [tool, 'build', '-t', IMAGE, '-f', os.path.join(HERE, 'Dockerfile'), HERE], {}, None))
    steps.append(('Build (takes hours)',
                  [tool, 'run', '--rm', '-e', 'JOBS=%d' % jobs, '-e', 'HOST_UID=%d' % (os.getuid() if hasattr(os, 'getuid') else 0),
                   '-v', '%s:/work' % VOLUME, '-v', '%s:/src:ro' % REPO, '-v', '%s:/game:ro' % game,
                   '-v', '%s:/out' % out, IMAGE, '/usr/local/bin/easybuild-inner.sh', kind] + (['dev'] if dev else []), {}, None))
    return steps, out


WORK_ARG = [None]   # bundle mode: --work passed through when not the default


def shell_q(s):
    return "'" + s.replace("'", "'\\''") + "'"


# ---------------------------------------------------------------- running
def run_steps(steps, log, dry=False, tick=None):
    for i, (title, argv, env, cwd) in enumerate(steps, 1):
        log('== Step %d/%d: %s' % (i, len(steps), title))
        shown = ' '.join(argv)
        if argv[0] == '@origlink':
            log('$ link %s/{SLUS_218.46,SYSTEM.CNF,PS2ROOT/BIN,PS2ROOT/MODULES} -> %s' % (argv[1], argv[2]))
            if not dry:
                link_orig(argv[1], argv[2])
            continue
        if argv[0] == '@copy':
            log('$ copy %s -> %s' % (argv[1], argv[2]))
            if dry:
                continue
            copy_result(argv[1], argv[2])
            continue
        log('$ ' + ('cd %s && ' % cwd if cwd else '') + ''.join('%s=%s ' % kv for kv in env.items()) + shown)
        if dry:
            continue
        e = dict(os.environ, **env)
        p = subprocess.Popen(argv, cwd=cwd, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                             universal_newlines=True, errors='replace')
        for line in p.stdout:
            log(line.rstrip())
            if tick:
                tick()
        if p.wait():
            raise RuntimeError('Step "%s" failed (exit %d). Scroll up in the log for the first error.' % (title, p.returncode))


def link_orig(game, orig):
    os.makedirs(os.path.join(orig, 'PS2ROOT'), exist_ok=True)
    for rel in ('SLUS_218.46', 'SYSTEM.CNF', 'PS2ROOT/BIN', 'PS2ROOT/MODULES'):
        d, s = os.path.join(orig, rel), os.path.join(game, rel)
        if os.path.exists(s) and not os.path.exists(d):
            if os.path.lexists(d):
                os.remove(d)
            os.symlink(s, d)


def copy_result(src, out):
    os.makedirs(out, exist_ok=True)
    if not os.path.exists(src):
        raise RuntimeError('The build finished but %s is missing.' % src)
    if os.path.isdir(src):
        for n in os.listdir(src):
            shutil.copy2(os.path.join(src, n), os.path.join(out, n))
    else:
        shutil.copy2(src, out)


def open_folder(p):
    try:
        if WIN:
            os.startfile(p)  # noqa
        elif platform.system() == 'Darwin':
            subprocess.Popen(['open', p])
        else:
            subprocess.Popen(['xdg-open', p])
    except OSError:
        pass


def choose_mode(forced, log):
    if forced in ('native', 'docker', 'bundle'):
        return forced
    if BUNDLED:
        return 'bundle'
    miss = native_missing()
    if not miss:
        log('Local Dreamcast toolchain found: building natively.')
        return 'native'
    log('No complete local toolchain (%s): using a container.' % '; '.join(miss[:3]) + ('...' if len(miss) > 3 else ''))
    return 'docker'


def execute(src, is_iso, kind, work, out, mode, jobs, dry, extract_only, log, progress=None, tick=None, dev=False):
    """whole job; returns the output folder"""
    mode = choose_mode(mode, log)
    if mode == 'bundle':   # the bundled builder extracts the ISO itself (its python); the host only checks a folder
        if extract_only:
            raise SystemExit('--extract-only: run sonicdc-run.sh --extract-only instead')
        if not is_iso and not find_game_root(src):
            raise SystemExit('This folder does not look like the Sonic Unleashed PS2 disc (missing: %s).' % ', '.join(missing_parts(src)))
        WORK_ARG[0] = work if work != DEF_WORK else None
        steps, res = plan(kind, src, out, mode, jobs, None, dev)
        run_steps(steps, log, dry, tick)
        return res
    os.makedirs(work, exist_ok=True) if not dry else None
    game = prepare_game(src, is_iso, work, log, progress, dry)
    if extract_only:
        return game
    tool = None
    if mode == 'docker':
        tool = container_tool()
        if not tool and not dry:
            raise SystemExit(HINT_DOCKER)
        tool = tool or 'docker'
    steps, res = plan(kind, game, out, mode, jobs, tool, dev)
    if not dry:
        os.makedirs(out, exist_ok=True)
    run_steps(steps, log, dry, tick)
    return res


# ---------------------------------------------------------------- GUI
def gui():
    import tkinter as tk
    from tkinter import filedialog, messagebox, ttk
    root = tk.Tk()
    root.title('Sonic Unleashed for Dreamcast - Easy Builder')
    root.geometry('760x600')
    q = queue.Queue()
    st = {'src': None, 'iso': False, 'busy': False}
    big = ('TkDefaultFont', 14, 'bold')

    tk.Label(root, text='Step 1: pick YOUR Sonic Unleashed PS2 game', font=big).pack(pady=(12, 4))
    f1 = tk.Frame(root); f1.pack()
    sel = tk.Label(root, text='Nothing picked yet', fg='#555'); sel.pack()

    def pick(iso):
        if st['busy']:
            return
        p = (filedialog.askopenfilename(title='Pick the ISO file', filetypes=[('PS2 disc image', '*.iso'), ('All files', '*')])
             if iso else filedialog.askdirectory(title='Pick the game folder'))
        if not p:
            return
        if not iso and not find_game_root(p):
            messagebox.showerror('Wrong folder', 'That folder is not the Sonic Unleashed PS2 disc.\nIt must contain SLUS_218.46 and a PS2ROOT folder.')
            return
        st['src'], st['iso'] = p, iso
        sel.config(text=p, fg='black')
        b1.config(state='normal'); b2.config(state='normal')

    tk.Button(f1, text='Pick ISO file', font=big, width=18, command=lambda: pick(True)).pack(side='left', padx=8)
    tk.Button(f1, text='Pick game folder', font=big, width=18, command=lambda: pick(False)).pack(side='left', padx=8)
    tk.Label(root, text='Step 2: choose your disc type', font=big).pack(pady=(14, 4))
    f2 = tk.Frame(root); f2.pack()
    b1 = tk.Button(f2, text='Make GDI\n(best for emulators / GDEMU)', font=big, width=26, height=3, state='disabled', command=lambda: go('gdi'))
    b2 = tk.Button(f2, text='Make CDI\n(burn a CD-R)', font=big, width=26, height=3, state='disabled', command=lambda: go('cdi'))
    b1.pack(side='left', padx=8); b2.pack(side='left', padx=8)
    devvar = tk.BooleanVar(value=False)
    tk.Checkbutton(root, text='Include developer debug tools (slower)', variable=devvar).pack(pady=(8, 0))
    tk.Label(root, text='Step 3: wait. The first build takes many hours. You can leave the computer on.').pack(pady=(10, 2))
    bar = ttk.Progressbar(root, mode='determinate', length=700, maximum=100); bar.pack()
    status = tk.Label(root, text=''); status.pack()
    txt = tk.Text(root, height=14, state='disabled', wrap='none'); txt.pack(fill='both', expand=True, padx=8, pady=4)
    done = tk.Frame(root)
    dlabel = tk.Label(done, font=big, fg='#060'); dlabel.pack(side='left', padx=8)
    obtn = tk.Button(done, text='Open folder', font=big); obtn.pack(side='left')
    t0 = [0]

    def log(s):
        q.put(('log', s))

    def poll():
        try:
            while True:
                k, v = q.get_nowait()
                if k == 'log':
                    txt.config(state='normal'); txt.insert('end', v + '\n'); txt.see('end'); txt.config(state='disabled')
                    status.config(text=v[:100])
                elif k == 'pct':
                    if str(bar['mode']) != 'determinate':
                        bar.stop(); bar.config(mode='determinate')
                    bar['value'] = v
                elif k == 'busy':
                    bar.config(mode='indeterminate'); bar.start(40)
                elif k == 'done':
                    bar.stop(); bar.config(mode='determinate', value=100)
                    st['busy'] = False
                    dlabel.config(text='Done! Your disc is in: %s' % v, fg='#060')
                    obtn.config(command=lambda: open_folder(v)); done.pack(pady=6)
                elif k == 'fail':
                    bar.stop(); st['busy'] = False
                    b1.config(state='normal'); b2.config(state='normal')
                    messagebox.showerror('Build failed', v)
        except queue.Empty:
            pass
        root.after(150, poll)

    def go(kind):
        if st['busy']:
            return
        miss = [] if BUNDLED else native_missing()
        if miss and not container_tool():
            messagebox.showerror('Docker needed', HINT_DOCKER)
            return
        if not messagebox.askyesno('Start?', 'Build a %s now?\nIt needs about 40 GB free disk space and many hours.' % kind.upper()):
            return
        st['busy'] = True
        dev = bool(devvar.get())
        b1.config(state='disabled'); b2.config(state='disabled'); done.pack_forget()
        q.put(('busy', 0))

        def work():
            try:
                def prog(d, t, rel):
                    q.put(('pct', 100.0 * d / max(t, 1)))
                def after_extract_log(s):
                    log(s)
                    m = re.match(r'\s*extracting\s+(\d+)%', s)   # bundled builder: its ISO extraction progress
                    if m:
                        q.put(('pct', float(m.group(1))))
                    elif s.startswith('== Step') or (BUNDLED and s.startswith('Extracted ')):
                        q.put(('busy', 0))
                res = execute(st['src'], st['iso'], kind, DEF_WORK, DEF_OUT, None, default_jobs(), False, False, after_extract_log, prog, None, dev)
                q.put(('done', res))
            except SystemExit as e:
                q.put(('fail', str(e.code if e.code is not None else e)))
            except Exception as e:  # noqa
                q.put(('fail', str(e)))
        threading.Thread(target=work, daemon=True).start()

    poll()
    root.mainloop()


# ---------------------------------------------------------------- CLI
def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = ap.add_mutually_exclusive_group()
    s.add_argument('--iso'); s.add_argument('--folder')
    k = ap.add_mutually_exclusive_group()
    k.add_argument('--gdi', action='store_true'); k.add_argument('--cdi', action='store_true')
    ap.add_argument('--work', default=DEF_WORK); ap.add_argument('--out', default=DEF_OUT)
    ap.add_argument('--mode', choices=('native', 'docker', 'bundle')); ap.add_argument('--jobs', type=int, default=default_jobs())
    ap.add_argument('--dry-run', action='store_true'); ap.add_argument('--extract-only', action='store_true')
    ap.add_argument('--gui', action='store_true')
    ap.add_argument('--debug-tools', action='store_true', help='include developer debug tools (dev profile, slower)')
    a = ap.parse_args(argv)
    if a.gui or not (a.iso or a.folder):
        return gui()
    if not (a.gdi or a.cdi or a.extract_only):
        ap.error('pick --gdi or --cdi')
    src = a.iso or a.folder
    if not os.path.exists(src):
        sys.exit('Not found: ' + src)
    last = [0.0]

    def prog(d, t, rel):
        if time.time() - last[0] > 2:
            last[0] = time.time(); print('  extracting %3d%%  %s' % (100 * d // max(t, 1), rel), flush=True)
    try:
        res = execute(os.path.abspath(src), bool(a.iso), 'gdi' if a.gdi else 'cdi', os.path.abspath(a.work), os.path.abspath(a.out),
                      a.mode, a.jobs, a.dry_run, a.extract_only, lambda s: print(s, flush=True), prog, None, a.debug_tools)
    except (SystemExit, RuntimeError) as e:
        sys.exit(str(e.code if isinstance(e, SystemExit) else e))
    print(('Done! Your disc is in: ' if not (a.dry_run or a.extract_only) else 'Finished (nothing built): ') + res)


if __name__ == '__main__':
    main(sys.argv[1:])
