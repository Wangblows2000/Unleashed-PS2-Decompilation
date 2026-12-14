# Make your own Sonic Unleashed Dreamcast disc

You need your own Sonic Unleashed PS2 disc, as an ISO file or a folder. Nothing is downloaded or included for you.
You need about 40 GB free space and a lot of time (many hours).

1. Install Python 3 (python.org). On Windows also install Docker Desktop (it needs WSL2). On Linux, Docker or Podman is only needed if you have no Dreamcast toolchain installed.
2. Double-click `BUILD-WINDOWS.bat` (Windows) or `build-linux.sh` (Linux).
3. Click "Pick ISO file" (or "Pick game folder") and choose your PS2 game.
4. Click "Make GDI" (for emulators and GDEMU) or "Make CDI" (to burn a CD-R, 700 MB; both discs carry the dummy movies).
   Leave "Include developer debug tools (slower)" unchecked (CLI: no `--debug-tools`) for the normal release disc; ticking it builds the dev profile instead.
5. Wait until it says "Done!", then click "Open folder". Your disc is there (`UnleashedDC-disc` in your home folder).

No window? Use the command line: `python3 easybuild.py --iso game.iso --gdi` (or `--folder DIR`, `--cdi`). Add `--dry-run` to only show what would run.

## Self-contained zips (no Python, Docker or toolchain needed on the user's machine)

`make easybuild-zips` (easybuild/package.sh) writes `build-easy/SonicUnleashedDC-Builder-Linux.zip` and
`build-easy/SonicUnleashedDC-Builder-Windows.zip` from the current tree. Both carry `rootfs.tar.gz`, an x86_64 userland
composed only from the packaging machine's own files (easybuild/rootfs.py: Debian package file lists + shared-library
closure; gcc/g++, make, cmake, mkisofs, python3 + numpy/Pillow, venv with rabbitizer + libclang, /opt/toolchains
KOS/sh-elf/dc, ~/src ffmpeg/vgmstream/pvrtex/gmp headers, cdi4dc), plus the port source snapshot at /opt/sonicdc/src.
The user supplies only the PS2 game. Never bundled: game data, extracted/converted assets, build outputs, tools/local.
- Linux: `build-linux.sh` (window = easybuild.py with the host's python3/tkinter; otherwise zenity or terminal questions).
  `sonicdc-run.sh` unpacks the rootfs on first run and runs `sonicdc-build` in it (unshare -rm + chroot; bubblewrap or
  sudo as fallbacks). Host folders are bind-mounted at the same paths.
- Windows: `BUILD-WINDOWS.bat` -> `SonicDCBuilder.ps1` (WinForms, same controls). First run: `wsl --import SonicDCBuilder
  %LOCALAPPDATA%\SonicDCBuilder rootfs.tar.gz` (re-imported when the zip's VERSION changes). Builds run
  `wsl -d SonicDCBuilder --exec /usr/local/bin/sonicdc-build` with /mnt/<drive>/... paths; the work folder stays inside WSL.
- `sonicdc-build` copies the snapshot to WORK/repo (keeping build outputs, so reruns are incremental), links the game's
  SLUS_218.46 into orig/, and runs easybuild.py --mode native. Gate: `make th-easybuild` (part of test-host).
