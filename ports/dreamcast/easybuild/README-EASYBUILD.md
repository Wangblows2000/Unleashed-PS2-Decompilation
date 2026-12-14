# Make your own Sonic Unleashed Dreamcast disc

You need your own Sonic Unleashed PS2 disc, as an ISO file or a folder. Nothing is downloaded or included for you.
You need about 40 GB free space and a lot of time (many hours).

1. Install Python 3 (python.org). On Windows also install Docker Desktop (it needs WSL2). On Linux, Docker or Podman is only needed if you have no Dreamcast toolchain installed.
2. Double-click `BUILD-WINDOWS.bat` (Windows) or `build-linux.sh` (Linux).
3. Click "Pick ISO file" (or "Pick game folder") and choose your PS2 game.
4. Click "Make GDI" (for emulators and GDEMU) or "Make CDI" (to burn a CD-R, 700 MB; both discs carry the real movies).
   Leave "Include developer debug tools (slower)" unchecked (CLI: no `--debug-tools`) for the normal release disc; ticking it builds the dev profile instead.
5. Wait until it says "Done!", then click "Open folder". Your disc is there (`UnleashedDC-disc` in your home folder).

No window? Use the command line: `python3 easybuild.py --iso game.iso --gdi` (or `--folder DIR`, `--cdi`). Add `--dry-run` to only show what would run.
