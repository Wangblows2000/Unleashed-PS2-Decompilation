#!/usr/bin/env python3
"""Compose the easy builder's self-contained x86_64 rootfs from files already on this (Debian 13) machine.

usage: rootfs.py ROOT SNAPSHOT_LIST [--list]
  ROOT           output tree (created; must not exist)
  SNAPSHOT_LIST  NUL-separated repo-relative file list (package.sh: tracked working-tree files) -> /opt/sonicdc/src
  --list         print every planned source path (host path -> rootfs path), copy nothing (tests/easybuild)

Contents: the Debian packages below (dpkg -L, docs/man/locales dropped), the shared-library closure of every x86_64 ELF
(ldd), /opt/toolchains/{kos,sh-elf,dc}, ~/src/{ffmpeg/inst/bin,vgmstream cli,pvrtex,venv,gmpdev headers} at /root/src,
the user site-packages (capstone, pyelftools) at /root/.local, libclang for tools/mwabi.py, cdi4dc, the port source.
Paths inside equal the dev machine's (HOME=/root), so env.sh, KOS environ.sh and the ~/src lookups work unpatched.
Never copied: game data, build outputs, tools/local (Metrowerks compiler, wibo). No downloads.
"""
import os, re, shutil, stat, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HOME = os.path.expanduser('~')
PKGS = ('bash dash coreutils findutils grep sed mawk diffutils tar gzip bzip2 xz-utils util-linux debianutils make '
        'libc6 libc6-dev linux-libc-dev libcrypt-dev '
        'gcc gcc-14 gcc-14-x86-64-linux-gnu g++ g++-14 g++-14-x86-64-linux-gnu cpp cpp-14 cpp-14-x86-64-linux-gnu '
        'libgcc-14-dev libstdc++-14-dev binutils binutils-x86-64-linux-gnu binutils-common libbinutils '
        'cmake cmake-data genisoimage '
        'python3 python3-minimal python3.13 python3.13-minimal libpython3.13-minimal libpython3.13-stdlib '
        'python3-numpy python3-pil').split()
DROP = re.compile(r'^/usr/share/(doc|doc-base|man|info|locale|lintian|bug|menu|bash-completion|zsh|fish|emacs|vim)(/|$)'
                  r'|^/usr/lib/python3\.13/(test|idlelib|turtledemo|tkinter|ensurepip)(/|$)|/__pycache__(/|$)')
# (host path, rootfs path); directories are copied whole
TREES = [('/opt/toolchains/kos', '/opt/toolchains/kos'), ('/opt/toolchains/sh-elf', '/opt/toolchains/sh-elf'),
         ('/opt/toolchains/dc', '/opt/toolchains/dc'),
         (HOME + '/src/ffmpeg/inst/bin', '/root/src/ffmpeg/inst/bin'),
         (HOME + '/src/vgmstream/build/cli/vgmstream-cli', '/root/src/vgmstream/build/cli/vgmstream-cli'),
         (HOME + '/src/pvrtex/pvrtex', '/root/src/pvrtex/pvrtex'),
         (HOME + '/src/venv', '/root/src/venv'),
         (HOME + '/src/gmpdev/root/usr/include', '/root/src/gmpdev/root/usr/include'),
         (HOME + '/.local/lib/python3.13/site-packages', '/root/.local/lib/python3.13/site-packages'),
         ('/usr/lib/llvm-19/lib/libclang-19.so', '/usr/lib/llvm-19/lib/libclang-19.so'),
         ('/usr/lib/llvm-19/lib/clang/19/include', '/usr/lib/llvm-19/lib/clang/19/include'),
         ('/usr/lib/locale/C.utf8', '/usr/lib/locale/C.utf8'),   # LANG/LC_ALL=C.UTF-8 (libc-bin)
         (os.environ.get('CDI4DC', HOME + '/Desktop/srdc_kit/bin/cdi4dc'), '/usr/local/bin/cdi4dc')]
FORBID = re.compile(r'^orig/|(^|/)tools/local/|mwcps2|(^|/)wibo(/|$)|^ports/dreamcast/build(-[^/]*)?/'
                    r'|^ports/dreamcast/assets/(extracted|converted)/|\.(iso|afs|adx|aix|sfd|irx|img)$|(^|/)SLUS_|(^|/)SYSTEM\.CNF$', re.I)


def canon(p):
    """merged-/usr spelling (/lib/x -> /usr/lib/x)"""
    for a in ('/bin/', '/sbin/', '/lib/', '/lib64/'):
        if p.startswith(a):
            return '/usr' + p
    return p


def dpkg_files(pkg):
    for q in (pkg, pkg + ':amd64'):
        r = subprocess.run(['dpkg-query', '-L', q], capture_output=True, text=True)
        if r.returncode == 0:
            return [l for l in r.stdout.splitlines() if l.startswith('/')]
    print('rootfs: package %s not installed, skipped' % pkg, file=sys.stderr)
    return []


def plan(snapshot):
    """[(host path, rootfs path)]"""
    out = []
    for pkg in PKGS:
        for f in dpkg_files(pkg):
            if DROP.search(f) or os.path.isdir(f) and not os.path.islink(f):
                continue
            if os.path.lexists(f):
                out.append((f, canon(f)))
    for h, r in TREES:
        if not os.path.lexists(h):
            sys.exit('rootfs: missing on this machine: %s' % h)
        out.append((h, r))
    for f in snapshot:
        if FORBID.search(f):
            sys.exit('rootfs: refusing to bundle %s (game data / build output / proprietary tool)' % f)
        out.append((f, '/opt/sonicdc/src/' + f))
    return out


def copy1(src, dst):
    """one file or symlink (and a symlink's target chain when it is absolute or leaves the copied set)"""
    if os.path.lexists(dst):
        return
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.islink(src):
        os.symlink(os.readlink(src), dst)
    else:
        shutil.copy2(src, dst)
        st = os.stat(dst)
        os.chmod(dst, st.st_mode | stat.S_IRUSR | stat.S_IWUSR | (stat.S_IXUSR if st.st_mode & 0o111 else 0))


def copy_any(root, src, rel):
    dst = root + rel
    if os.path.isdir(src) and not os.path.islink(src):
        for d, dirs, files in os.walk(src):
            if '__pycache__' in dirs:
                dirs.remove('__pycache__')
            for n in dirs + files:
                s = os.path.join(d, n)
                if os.path.isdir(s) and not os.path.islink(s):
                    os.makedirs(dst + s[len(src):], exist_ok=True)
                else:
                    copy1(s, dst + s[len(src):])
        return
    copy1(src, dst)
    if os.path.islink(src):   # keep the chain inside the rootfs
        t = os.path.join(os.path.dirname(src), os.readlink(src))
        tr = canon(os.path.normpath(t)) if os.readlink(src).startswith('/') else os.path.normpath(os.path.join(os.path.dirname(rel), os.readlink(src)))
        if not os.path.lexists(root + tr):
            copy_any(root, os.path.normpath(t), tr)


def is_x86_elf(p):
    try:
        with open(p, 'rb') as f:
            h = f.read(20)
    except OSError:
        return False
    return len(h) == 20 and h[:4] == b'\x7fELF' and h[4] == 2 and h[18] == 62 and h[16] in (2, 3)


def ldd_closure(root):
    elfs = []
    for d, dirs, files in os.walk(root):
        if d.startswith(root + '/opt/sonicdc') or d.startswith(root + '/proc'):
            dirs[:] = []
            continue
        for n in files:
            p = os.path.join(d, n)
            if not os.path.islink(p) and is_x86_elf(p):
                elfs.append(p)

    def deps(p):
        r = subprocess.run(['ldd', p], capture_output=True, text=True)
        return re.findall(r'=> (/\S+) \(', r.stdout) + re.findall(r'^\s+(/\S+) \(', r.stdout, re.M)
    need = set()
    with ThreadPoolExecutor(8) as ex:
        for ds in ex.map(deps, elfs):
            need.update(ds)
    added = 0
    for h in sorted(need):
        if not os.path.lexists(root + canon(h)):
            copy_any(root, h, canon(h)); added += 1
            if is_x86_elf(os.path.realpath(h)):
                for d2 in deps(os.path.realpath(h)):
                    if not os.path.lexists(root + canon(d2)):
                        copy_any(root, d2, canon(d2)); added += 1
    return len(elfs), added


ETC = {
    'passwd': 'root:x:0:0:root:/root:/bin/bash\nnobody:x:65534:65534:nobody:/nonexistent:/usr/sbin/nologin\n',
    'group': 'root:x:0:\nnogroup:x:65534:\n',
    'hosts': '127.0.0.1 localhost\n::1 localhost\n',
    'nsswitch.conf': 'passwd: files\ngroup: files\nhosts: files dns\n',
    'ld.so.conf': '/usr/local/lib\n/usr/lib/x86_64-linux-gnu\n',
    'os-release': 'PRETTY_NAME="Sonic Unleashed DC builder"\nNAME="SonicDCBuilder"\nID=sonicdcbuilder\nID_LIKE=debian\n',
    # WSL (Windows package): root user, no Windows PATH entries (spaces, slow /mnt lookups), no systemd
    'wsl.conf': '[user]\ndefault=root\n[interop]\nappendWindowsPath=false\n[boot]\nsystemd=false\n[automount]\nenabled=true\n',
    'profile': 'export PATH=/usr/local/bin:/usr/bin:/bin\nexport HOME=/root LANG=C.UTF-8\n',
}


def main(argv):
    root, lst = argv[0], argv[1]
    snapshot = [f for f in open(lst, 'rb').read().decode().split('\0') if f]
    items = plan(snapshot)
    if '--list' in argv:
        for h, r in items:
            print('%s\t%s' % (h, r))
        return
    if os.path.exists(root):
        sys.exit('rootfs: %s exists' % root)
    os.makedirs(root + '/usr/bin'); os.makedirs(root + '/usr/sbin'); os.makedirs(root + '/usr/lib64')
    for a, b in (('bin', 'usr/bin'), ('sbin', 'usr/sbin'), ('lib', 'usr/lib'), ('lib64', 'usr/lib64')):
        os.symlink(b, os.path.join(root, a))
    repo = os.environ['EB_REPO']
    for h, r in items:
        copy_any(root, os.path.join(repo, h) if not h.startswith('/') else h, r)
    n, added = ldd_closure(root)
    for d in ('dev', 'proc', 'sys', 'run', 'mnt', 'media', 'home', 'srv', 'var/tmp', 'root/UnleashedDC-work', 'etc'):
        os.makedirs(os.path.join(root, d), exist_ok=True)
    os.makedirs(root + '/tmp', exist_ok=True); os.chmod(root + '/tmp', 0o1777); os.chmod(root + '/var/tmp', 0o1777)
    for k, v in ETC.items():
        open(os.path.join(root, 'etc', k), 'w').write(v)
    if not os.path.lexists(root + '/usr/bin/sh'):
        os.symlink('dash', root + '/usr/bin/sh')
    # Debian alternatives (/etc/alternatives links) are in no package file list
    for t, s in (('python3', 'python3.13'), ('cc', 'x86_64-linux-gnu-gcc-14'), ('c++', 'x86_64-linux-gnu-g++-14'),
                 ('mkisofs', 'genisoimage'), ('awk', 'mawk'), ('which', 'which.debianutils')):
        if not os.path.lexists(root + '/usr/bin/' + t):
            os.symlink(s, root + '/usr/bin/' + t)
    print('rootfs: %d entries, %d x86_64 ELF checked, %d shared libraries added' % (len(items), n, added))


if __name__ == '__main__':
    main(sys.argv[1:])
