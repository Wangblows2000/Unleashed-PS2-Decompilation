# Make your own Sonic Unleashed Dreamcast disc

You need your own Sonic Unleashed PS2 disc, as an ISO file or a folder with its files. No game data is included or downloaded.
You need about 40 GB of free space and many hours (figures not re-measured).

## With the builder zip (nothing else to install)
- Linux: unzip, run `build-linux.sh`.
- Windows 10 2004+ / 11: unzip, double-click `BUILD-WINDOWS.bat`. If it asks for WSL, click "Install WSL", restart, run it again.

## From this source tree
Install Python 3; run `BUILD-WINDOWS.bat` or `build-linux.sh`. Without a local Dreamcast toolchain it uses Docker or Podman.

## Steps
1. "Pick ISO file" or "Pick game folder".
2. "Make GDI" (emulators, GDEMU; real movies) or "Make CDI" (burn a CD-R, 700 MB; movies are replaced by dark silent stand-ins of the same length).
3. Leave "Include developer debug tools" unchecked.
4. At "Done!" click "Open folder": the disc is in `UnleashedDC-disc` in your home folder.

Command line: `python3 easybuild.py --iso game.iso --gdi` (or `--folder DIR`, `--cdi`, `--out DIR`, `--work DIR`, `--jobs N`; `--dry-run` only shows the commands).

## Making the zips
`make easybuild-zips` writes `build-easy/SonicUnleashedDC-Builder-{Linux,Windows}.zip`. Each holds a Linux userland with the
compilers, the Dreamcast toolchain and the converters taken from the packaging machine, plus the port source. Test: `make th-easybuild`.
