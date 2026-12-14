#!/usr/bin/env bash
# Self-contained builder (Linux): runs the build inside the bundled rootfs, so nothing but the kernel is used from the
# host. Arguments = easybuild.py CLI options, e.g.  ./sonicdc-run.sh --iso ~/game.iso --gdi   (or --folder DIR, --cdi)
# First run unpacks rootfs.tar.gz next to this script. Isolation, in order: unprivileged user + mount namespace with
# chroot (unshare -rm), bubblewrap, plain chroot when run as root. Host folders holding the given paths are bind-mounted
# at the same path inside, so every path means the same thing inside and outside.
set -e
export PATH=$PATH:/usr/sbin:/sbin   # chroot, mount (not on a normal user's PATH everywhere)
B=$(cd "$(dirname "$0")" && pwd)
R=$B/rootfs
if [ ! -x "$R/usr/local/bin/sonicdc-build" ] || [ "$B/rootfs.tar.gz" -nt "$R/.unpacked" ]; then
  echo "First run: unpacking the build tools into $R (a few minutes)..."
  rm -rf "$R.tmp" "$R"; mkdir -p "$R.tmp"
  tar -C "$R.tmp" -xzf "$B/rootfs.tar.gz" --no-same-owner 2>/dev/null || tar -C "$R.tmp" -xzf "$B/rootfs.tar.gz"
  mv "$R.tmp" "$R"; touch "$R/.unpacked"
fi
args=(); paths=(); work=; out=
while [ $# -gt 0 ]; do
  case "$1" in
    --iso|--folder|--work|--out)
      [ $# -ge 2 ] || { echo "$1 needs a path" >&2; exit 2; }
      p=$(realpath -m -- "$2"); args+=("$1" "$p")
      case "$1" in --work) work=$p;; --out) out=$p;; --iso) paths+=("$(dirname "$p")");; *) paths+=("$p");; esac
      shift 2;;
    *) args+=("$1"); shift;;
  esac
done
[ -n "$work" ] || { work=$HOME/UnleashedDC-work; args+=(--work "$work"); }
[ -n "$out" ] || { out=$HOME/UnleashedDC-disc; args+=(--out "$out"); }
mkdir -p "$work" "$out"
paths+=("$work" "$out")
# bind list: /home, /media, /mnt, /run/media, /srv when present, plus the folder of any path outside them
binds=()
for d in /home /media /mnt /run/media /srv; do [ -d "$d" ] && binds+=("$d"); done
for p in "${paths[@]}"; do
  case "$p" in /home/*|/media/*|/mnt/*|/run/media/*|/srv/*) continue;; esac
  case "$p" in /|/usr|/usr/*|/bin*|/sbin*|/lib*|/etc|/etc/*|/proc*|/sys*|/dev*|/opt|/opt/toolchains*|/opt/sonicdc*|/root|/root/src*)
    echo "Please move $p into your home folder (this location is used by the bundled tools)." >&2; exit 2;; esac
  binds+=("$p")
done
for b in "${binds[@]}"; do mkdir -p "$R$b"; done
ENVV=(env -i HOME=/root TERM="${TERM:-dumb}" PATH=/usr/local/bin:/usr/bin:/bin LANG=C.UTF-8)
inner() {   # $1 = rootfs, rest = sonicdc-build args; runs in a fresh mount namespace as (mapped) root
  local r=$1; shift
  for d in dev proc sys; do mount --rbind "/$d" "$r/$d"; done
  for b in "${binds[@]}"; do mount --rbind "$b" "$r$b"; done
  exec chroot "$r" "${ENVV[@]}" /usr/local/bin/sonicdc-build "$@"
}
export -f inner
probe() { "$@" sh -c "mount --rbind /dev '$R/dev' && chroot '$R' /bin/true" 2>/dev/null; }
if [ "$(id -u)" = 0 ] && probe unshare -m; then U=(unshare -m)
elif probe unshare -rm; then U=(unshare -rm)
else U=; fi
if [ -n "$U" ]; then
  exec "${U[@]}" bash -c "binds=($(printf '%q ' "${binds[@]}")); ENVV=($(printf '%q ' "${ENVV[@]}")); inner \"\$@\"" inner "$R" "${args[@]}"
fi
if command -v bwrap >/dev/null && bwrap --bind "$R" / --dev /dev --proc /proc /bin/true 2>/dev/null; then
  bw=(bwrap --bind "$R" / --dev-bind /dev /dev --proc /proc --ro-bind /sys /sys)
  for b in "${binds[@]}"; do bw+=(--bind "$b" "$b"); done
  exec "${bw[@]}" "${ENVV[@]}" /usr/local/bin/sonicdc-build "${args[@]}"
fi
cat >&2 <<'EOF'
This Linux does not let normal users start the bundled build environment (unprivileged user namespaces are off,
e.g. Ubuntu 24.04 AppArmor). Pick one:
  sudo apt install bubblewrap                                   (then run this again), or
  sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0  (until reboot), or
  run this script with sudo.
EOF
exit 1
