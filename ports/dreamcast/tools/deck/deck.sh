#!/bin/bash
# tools/deck/deck.sh -- the Steam Deck (Windows 10 + Ubuntu WSL2, wired link 10.42.0.0/24 shared by the laptop's
# NetworkManager; ssh alias `dcdeck` = WSL sshd behind a Windows portproxy on port 2222) as a second, independent GDI
# build and emulator host (docs/BUILD_PERF.md "Steam Deck").
# The laptop is the only source of truth. Every laptop tree (the main checkout, or an agent worktree via DECK_TREE) has
# its own Deck tree at the SAME absolute path (same user name, same $HOME), so every path in the Makefile and tools
# resolves unchanged. A Deck tree's build/, build-*/, assets/extracted|converted and job outputs are its own: a sync
# never sends or deletes them, and no two trees share a build directory. A new worktree tree is seeded once with a copy
# of the main Deck tree's build/ and converted assets (incremental builds from the first run).
#
#   deck.sh ping                      reachability, OS, CPUs, RAM, disk
#   deck.sh deps                      mirror toolchains (/opt/toolchains), host tools (~/src/...), flycast, game data
#                                     (read-only copy of ~/Desktop/game), repo orig/ links, python venv; idempotent
#   deck.sh sync                      mirror the tree's source (tracked + untracked-not-ignored files). Waits for the
#                                     tree's running build (the remote rsync holds the build lock).
#   deck.sh build TAG [make args...]  sync, then `make gdi` (default target) in the Deck tree in the background; one
#                                     build per tree at a time (lock); at most 3 Deck jobs (builds + runs) at once, the rest queue (user 2026-12-20). Make args e.g. `PROF=1`, `MOVIES=1 gdi`.
#   deck.sh run TAG -- CMD [ARGS...]  sync (build and run skip it with DECK_NOSYNC=1), then run CMD from the Deck port root in the background,
#                                     e.g. python3 tools/input/run_script.py tests/stage/dragon_road_a1.pad build/gdi/disc.gdi
#                                     --out build-deck-run/TAG
#   deck.sh reseed                    (DECK_TREE=worktree) refresh its converted assets + ASSET-stage stamps (not vu0/vu1/ovl: their generated sources are intermediates) from the main Deck tree
#   deck.sh push PATH...              copy laptop paths (relative to the port root; e.g. git-ignored snapshots or override
#                                     objects: build-snap/relink_b49p build-sched/ov) into the Deck tree
#   deck.sh wait TAG                  block until TAG ends; fetch its log (+ ELF for builds; GDI only with DECK_GDI=1)
#                                     into build-deck/TAG/ (exit status = the remote job's); after a build: deck.sh store, with DECK_STORE=1
#   deck.sh store                     copy new game objects of the Deck's object store (~/.cache/dcport/ocache, keyed by
#                                     content: tools/gamelink.py) into the laptop's, when both toolchains are identical:
#                                     after a recipe / flag / translator bump, build on the Deck, then the laptop build hits
#   deck.sh fetch REMOTE_PATH [DIR]   copy a Deck path (relative to the port root) to DIR (default build-deck/fetch/);
#                                     PNGs are skipped unless DECK_PNG=1 (screenshot load, user 2026-12-13)
#   deck.sh status                    jobs of this tree: running / rc and the last log line
# Env: DECK (ssh alias, default dcdeck), DECK_TREE (laptop repo root to mirror; default the checkout holding this script),
#      DECK_REF (sync that commit's tree via git archive instead of the working tree), DECK_JOBS (make -j, default nproc-2). Jobs run at nice 10 with LP_NUM_THREADS=2 (flycast's llvmpipe):
#      a saturated WSL VM starves the Windows portproxy and the ssh link drops.
set -e
DECK=${DECK:-dcdeck}
# one multiplexed ssh connection per laptop: repeated kex through the Windows portproxy drops when WSL is busy (2026-12-21)
DECK_SSHO="-o ConnectTimeout=120 -o ControlMaster=auto -o ControlPath=${XDG_RUNTIME_DIR:-/tmp}/dcdeck-%C -o ControlPersist=600 -o ServerAliveInterval=30"
MP=$(cd "$(dirname "$0")/../.." && pwd)          # main port root (the checkout holding this script)
MR=$(cd "$MP/../.." && pwd)                      # main repo root
R=$(cd "${DECK_TREE:-$MR}" && pwd)              # laptop repo root mirrored by this call
P=$R/ports/dreamcast                             # its port root = the Deck tree's port root
J=.deck-jobs                                     # job dir on the Deck under the port root (never synced)
# toolchain identity (object store entries cross hosts only between identical compilers + headers): file list with
# sizes and mtimes of /opt/toolchains/{sh-elf,kos} (deck.sh deps mirrors them with rsync -a)
TCID='cd /opt/toolchains 2>/dev/null && find sh-elf kos -type f -printf "%P %s %Ts\n" | LC_ALL=C sort | sha1sum | cut -c1-40'
store() {   # no --partial (rs): an interrupted copy must not leave a truncated object under its key; rsync renames on completion
  local l d i; l=$(sh -c "$TCID"); d=$(ssh_ "$TCID")
  if [ -z "$l" ] || [ "$l" != "$d" ]; then echo "deck: store not fetched: toolchains differ (laptop $l, Deck $d; deck.sh deps)" >&2; return 0; fi
  ssh_ 'test -d .cache/dcport/ocache' || { echo "deck: no object store on the Deck yet"; return 0; }
  mkdir -p ~/.cache/dcport/ocache
  for i in 1 2 3; do
    if out=$(ionice -c3 nice -n 10 rsync -a --ignore-existing --exclude='*.tmp' --info=stats1 -e "ssh $DECK_SSHO" "$DECK:.cache/dcport/ocache/" ~/.cache/dcport/ocache/); then
      echo "$out" | grep -E 'Number of regular files transferred' | sed 's/^/deck: store: /'; return 0; fi
    echo "deck: store rsync retry $i" >&2; sleep 3; done; return 1; }
ssh_() { local i rc; for i in 1 2 3 4; do ssh $DECK_SSHO "$DECK" "$@"; rc=$?; [ $rc != 255 ] && return $rc; sleep 5; done; return 255; }   # 255 = link/ssh failure (the wired link flaps briefly)
rs() { local i; for i in 1 2 3; do ionice -c3 nice -n 10 rsync -a --partial --info=stats1 -e "ssh $DECK_SSHO" "$@" && return 0; echo "deck: rsync retry $i" >&2; sleep 3; done; return 1; }   # the WSL portproxy drops links now and then

cmd=${1:-}; shift || true
case "$cmd" in
ping)
  ssh_ 'echo "deck: $(lsb_release -ds 2>/dev/null) $(uname -r) | $(nproc) CPUs | $(free -m | awk "/Mem:/{print \$2\" MiB RAM, \"\$7\" free\"}") | home $(df -h ~ | awk "NR==2{print \$4}") free | load $(cut -d" " -f1-3 /proc/loadavg)"' ;;
deps)
  # toolchains: the exact laptop binaries (gcc 15.3 sh-elf + KOS); needs /opt/toolchains owned by the Deck user
  if ssh_ '[ -w /opt/toolchains ]'; then rs --delete /opt/toolchains/sh-elf /opt/toolchains/kos /opt/toolchains/dc "$DECK:/opt/toolchains/"
  else echo "deck: /opt/toolchains missing or not writable: sudo mkdir -p /opt/toolchains && sudo chown \$USER: /opt/toolchains" >&2; fi
  # host tools used by asset conversion and the GCC plugin build (same paths as the laptop)
  ssh_ 'mkdir -p ~/src/ffmpeg ~/src/vgmstream/build ~/src/flycast/core/deps/SDL/src/video ~/Downloads/saturncast-linux-x64/tools/flycast ~/Desktop'
  rs --delete ~/src/gmpdev ~/src/pvrtex "$DECK:src/"
  rs --delete ~/src/ffmpeg/inst "$DECK:src/ffmpeg/"
  rs --delete ~/src/vgmstream/build/cli "$DECK:src/vgmstream/build/"
  [ -d ~/src/sh4zam ] && rs --delete --exclude build/ ~/src/sh4zam "$DECK:src/"
  # 7-Zip (assets/tools/build_dc_afs.py gzip -mx=9): the laptop's own binary, so compressed AFS bytes match across hosts
  ssh_ 'mkdir -p ~/src/7zip ~/.local/bin'; rs --delete /usr/lib/7zip/ "$DECK:src/7zip/"
  ssh_ 'printf "#!/bin/sh\nexec \$HOME/src/7zip/7z \"\$@\"\n" > ~/.local/bin/7z; chmod +x ~/.local/bin/7z'
  # flycast headless (emulator) + the headers/frontend source tools/input/mkfrontend.py compiles against
  rs --delete ~/Downloads/saturncast-linux-x64/flycast "$DECK:Downloads/saturncast-linux-x64/"
  rs ~/Downloads/saturncast-linux-x64/tools/flycast/frontend.c "$DECK:Downloads/saturncast-linux-x64/tools/flycast/"
  rs --delete ~/src/flycast/core/deps/libretro-common "$DECK:src/flycast/core/deps/" --include='*/' --include='include/***' --exclude='*' --prune-empty-dirs
  rs --delete ~/src/flycast/core/deps/SDL/src/video/khronos "$DECK:src/flycast/core/deps/SDL/src/video/"
  # original game data (read only on both machines; never committed) and repo/orig/ (links into it, git-ignored)
  rs --delete ~/Desktop/game "$DECK:Desktop/"
  ssh_ "mkdir -p '$MR'"; rs --delete "$MR/orig" "$DECK:$MR/"
  # python: system python3 -I needs python3-numpy/python3-pil (apt); venv with the laptop's pinned packages for
  # overlays.py (rabbitizer) and mwabi.py (clang bindings + /usr/lib/llvm-19/lib/libclang-19.so from libclang-19-dev)
  ssh_ 'set -e; [ -x ~/src/venv/bin/pip ] || { rm -rf ~/src/venv; python3 -m venv ~/src/venv; }; ~/src/venv/bin/pip -q install rabbitizer==1.16.2 clang==19.1.7
        python3 -I -c "import numpy, PIL" 2>/dev/null || echo "deck: MISSING system numpy/PIL (sudo apt-get install -y python3-numpy python3-pil)"
        [ -f /usr/lib/llvm-19/lib/libclang-19.so ] || echo "deck: MISSING libclang-19 (sudo apt-get install -y libclang-19-dev)"' ;;
sync)
  src=$R; how=()
  # a commit's files all come out of git archive with one new time: by time every asset stage ran again after each sync (extract .. AFS, 36 min on the Deck, 27 Dec 2026).
  # So they are compared by content; what is equal keeps its time there, what is not gets the time it arrives
  if [ -n "${DECK_REF:-}" ]; then src=$(mktemp -d "${TMPDIR:-/tmp}/deckref.XXXXXX"); trap 'rm -rf "$src"' EXIT
    git -C "$R" archive "$DECK_REF" | tar -x -C "$src"; cp "$R/.gitignore" "$src/" 2>/dev/null || true; how=(--checksum --no-times); fi
  ssh_ "mkdir -p '$P/$J'"
  if [ "$R" != "$MR" ]; then   # new worktree tree: seed build/, assets and orig/ from the main Deck tree
    # Detached on the Deck (a dropped ssh link must not kill the copy) and polled; mkdir = atomic start marker; the copy
    # runs under the main tree's build lock, then the target tree's lock is taken for the final rename.
    ssh_ "[ -d '$P/build' ] || ! mkdir '$P/$J/seeding' 2>/dev/null || { nohup setsid sh -c \"cd '$MP' && flock $J/build.lock sh -c 'rm -rf $P/.seed.build && cp -a build $P/.seed.build && mkdir -p $P/assets && rm -rf $P/assets/extracted $P/assets/converted && cp -a assets/extracted assets/converted $P/assets/ && cp -a $MR/orig $R/' && flock '$P/$J/build.lock' mv '$P/.seed.build' '$P/build' && echo seeded || { rm -rf '$P/.seed.build'; echo seed failed; }; rmdir '$P/$J/seeding'\" > '$P/$J/seed.log' 2>&1 < /dev/null & }"
    until ssh_ "test -d '$P/build' || { test ! -d '$P/$J/seeding' && grep -q 'seed failed' '$P/$J/seed.log' 2>/dev/null && exit 3; }"; rc=$?; [ $rc = 0 ] || [ $rc = 3 ]; do sleep 60; done
    [ $rc = 3 ] && { echo "deck: seeding $P failed (see $J/seed.log on the Deck)" >&2; exit 1; }
  fi
  # .gitignore rules as per-directory rsync filters: ignored paths are neither sent nor deleted (the Deck keeps its own
  # outputs). The remote rsync runs under the tree's build lock, so a sync never changes sources under a running build.
  exec 7>"${XDG_RUNTIME_DIR:-/tmp}/dcport-deck-sync.lock"; flock 7   # one laptop-side tree walk at a time (HDD)
  # --delete-after: deletions are decided with the .gitignore merge files just sent (a freshly seeded tree has none yet,
  # and with plain --delete its build/, build-*/ and converted assets were deleted)
  rs "${how[@]}" --delete-after --filter=':- .gitignore' --exclude=/.git --exclude=/.claude/ --exclude="/ports/dreamcast/$J/" \
     --exclude='__pycache__/' --rsync-path="flock '$P/$J/build.lock' rsync" "$src/" "$DECK:$R/" \
     | grep -E 'Number of regular files transferred' | tr '\n' ' '; rc=${PIPESTATUS[0]}; echo
  [ "$rc" = 0 ] || { echo "deck: sync FAILED (rsync rc $rc after retries)" >&2; exit 1; }
  [ -n "${DECK_REF:-}" ] && echo "deck: synced $(git -C "$R" rev-parse --short "$DECK_REF")" || true ;;
reseed)
  # worktree tree only: replace its converted assets + asset-stage stamps with the main Deck tree's (after an asset
  # pipeline fix lands in main), detached on the Deck and polled; both trees' build locks held for the copy
  [ "$R" != "$MR" ] || { echo "deck: reseed is for worktree trees (DECK_TREE=...)" >&2; exit 2; }
  ssh_ "rm -f '$P/$J/reseed.done'; nohup setsid sh -c \"cd '$MP' && flock $J/build.lock flock '$P/$J/build.lock' sh -c 'rsync -a --delete --exclude=/disc/COLD.BIN --exclude=/disc/BIN/*.SH4 assets/converted/ $P/assets/converted/ && rm -f $P/build/gdi/disc.gdi $P/build/stamps/ovl && cp -a assets/manifest.csv $P/assets/ && { cp -a build/stamps/extract build/stamps/svrindex build/stamps/textures build/stamps/buttons build/stamps/vmutext build/stamps/t4plan build/stamps/ramplan build/stamps/afs build/stamps/aica build/stamps/audio build/stamps/movie_dummy build/stamps/movies $P/build/stamps/ 2>/dev/null || true; }' && touch '$P/$J/reseed.done'\" > '$P/$J/reseed.log' 2>&1 < /dev/null &"
  until ssh_ "test -f '$P/$J/reseed.done'" 2>/dev/null; do sleep 60; done; echo "deck: reseeded $P" ;;
push)
  [ $# -gt 0 ] || { echo "deck: push PATH..." >&2; exit 2; }
  for p in "$@"; do d=$(dirname "$p"); ssh_ "mkdir -p '$P/$d'"; rs --delete "$P/$p" "$DECK:$P/$d/" >/dev/null; echo "deck: pushed $p"; done ;;
build|run)
  tag=${1:?TAG}; shift
  if [ "$cmd" = build ]; then [ $# = 0 ] && set -- gdi; line="make -j\${DECK_JOBS:-\$(nproc)} $*"; lock=build
  else [ "${1:-}" = -- ] && shift; line="$*"; lock=run.$tag; fi
  # job slots: runs 0-11, builds 12-15 first. A slot is taken by whoever polls first, so runs get enough of them to reach
  # the emulator queue at once: that one is first come, first served, and emu_slots.py gates it by memory (with 6 slots a
  # run waited 64 min while newer ones passed it). A job that compiles belongs in `build`, not in `run`.
  # deck_clean.sh holds all 16.
  if [ $lock = build ]; then slots='12 13 14 15'; else slots='0 1 2 3 4 5 6 7 8 9 10 11'; case $line in *FLYCAST_PRIO=0*) slots="$slots 15 14 13 12";; esac; fi   # a lead run: any slot
  # builds go first: a waiting build keeps a fresh ~/.deck-want.TAG marker and runs back off while one exists (user 2026-12-20)
  if [ $lock = build ]; then wpre='touch $HOME/.deck-want.'$tag';'; wchk=$wpre; wpost='rm -f $HOME/.deck-want.'$tag';'
  else wpre=; wchk='find $HOME -maxdepth 1 -name ".deck-want.*" -mmin -5 ! -newermt "10 seconds" | grep -q . && { sleep 10; continue; };'; wpost=; fi
  [ -n "${DECK_NOSYNC:-}" ] || DECK_TREE=$R "$0" sync
  b64=$(printf '%s\n' "$line" | base64 -w0)   # the command travels encoded: no premature expansion on either side
  nonce=$$.$(date +%s%N)   # a retried ssh (rc 255 after the remote side already ran) must not start a second job
  ssh_ "cd '$P' && mkdir -p $J && { [ \"\$(cat $J/$tag.nonce 2>/dev/null)\" = $nonce ] && exit 0; echo $nonce > $J/$tag.nonce; } && rm -f $J/$tag.rc && echo $b64 | base64 -d > $J/$tag.cmd && nohup setsid bash -c '
          exec 9>$J/$lock.lock; flock 9; $wpre while :; do $wchk for k in $slots; do exec 8>\$HOME/.deck-build-slot.\$k; flock -n 8 && break 2; exec 8>&-; done; sleep 10; done; $wpost . ./env.sh >/dev/null 2>&1; export PATH=\$HOME/.local/bin:\$PATH DECK_JOBS=${DECK_JOBS:-\$((\$(nproc)-2))} LP_NUM_THREADS=\${LP_NUM_THREADS:-2}
          s=\$(date +%s); nice -n 10 bash -c \"\$(cat $J/$tag.cmd)\" > $J/$tag.log 2>&1; rc=\$?
          echo \"deck: rc \$rc in \$((\$(date +%s)-s)) s\" >> $J/$tag.log; echo \$rc > $J/$tag.rc' >/dev/null 2>&1 < /dev/null &"
  echo "deck: started $cmd $tag in $P: $line" ;;
wait)
  tag=${1:?TAG}; o=$P/build-deck/$tag; mkdir -p "$o"
  # short polls: one long-held ssh session through the Windows portproxy can be dropped mid-wait
  until ssh_ "test -f '$P/$J/$tag.rc'" 2>/dev/null; do sleep 60; done
  rc=$(ssh_ "cat '$P/$J/$tag.rc'"); rs "$DECK:$P/$J/$tag.log" "$DECK:$P/$J/$tag.cmd" "$o/" >/dev/null
  # builds: the ELF comes back (symbolize/profiling); the ~1 GB GDI stays on the Deck (laptop disk is an HDD) unless
  # DECK_GDI=1. Emulator runs use the Deck copy: `deck.sh run TAG -- ... build/gdi/disc.gdi ...`.
  if grep -q '^make' "$o/$tag.cmd" && [ "$rc" = 0 ]; then
    rs "$DECK:$P/build/unleashed.elf" "$o/" >/dev/null
    [ -n "${DECK_GDI:-}" ] && rs --delete "$DECK:$P/build/gdi/" "$o/gdi/" >/dev/null
    [ -n "${DECK_STORE:-}" ] && { store || true; }   # the object store is only for builds on the laptop: by request (it held a finished disc up for 10 min)
  fi
  grep -E 'validate_gdi:|Error|error:|RESULT|deck: rc' "$o/$tag.log" | tail -5; echo "deck: $tag rc $rc -> $o"; exit "$rc" ;;
fetch)
  src=${1:?REMOTE_PATH}; dst=${2:-$P/build-deck/fetch}; mkdir -p "$dst"
  x=(); [ -n "${DECK_PNG:-}" ] || x=(--exclude='*.png')
  rs "${x[@]}" "$DECK:$P/$src" "$dst/" | grep -E 'Number of regular files transferred' || true ;;
store) store ;;
status)
  ssh_ "cd '$P' 2>/dev/null && for c in $J/*.cmd; do [ -f \"\$c\" ] || continue; t=\${c%.cmd}; [ -f \$t.rc ] && st=\"rc \$(cat \$t.rc)\" || st=running;
        echo \"\$(basename \$t): \$st | \$(tail -1 \$t.log 2>/dev/null | cut -c1-120)\"; done; echo \"load \$(cut -d' ' -f1-3 /proc/loadavg)\"" ;;
*) sed -n 2,34p "$0"; exit 2 ;;
esac
