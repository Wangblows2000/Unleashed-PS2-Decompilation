# Handoff (2026-12-06)

State: M1 done, M2 first pass done. Git: local repo initialised at `Unleashed-PS2-Decompilation-main` (downloaded zip had no .git); `main` = baseline snapshot, work on `dreamcast-port`. Not pushed — no GitHub credentials on machine. When credentials exist: clone remote, create `dreamcast-port` from remote main, copy `ports/dreamcast/` + `.gitignore` additions in, commit, push. Do not push this local history (unrelated to remote).

Files: `ports/dreamcast/{Makefile,env.sh,src/main.c,src/platform/dc_platform.[ch],assets/tools/afs_extract.py,assets/tools/build_manifest.py,assets/README.md,docs/COMPATIBILITY.md,CLAUDE.md,PROGRESS.md}`; `.gitignore` excludes extracted/converted/build.

Generated (ignored): `assets/extracted/oneps2/{raw,unpacked,afs_entries.csv,one_tree.csv}`, `assets/manifest.csv`, `assets/format_summary.csv`.
manifest.csv is 52 MB: git-ignored, regenerate with tools/build_manifest.py (deterministic). format_summary.csv is committed.

Next actions:
1. Find path→AFS index lookup: grep decomp for file-open code (`FileIoSyncManager`, `clOneFile*`, strings `ONE_PS2\\`); check whether `STARTUP_DUMP.ONE` or the ELF holds a sorted/hashed path table. Add mapping column to manifest.
2. Install vgmstream-cli locally (build from source) for ADX loop/metadata; record per-file loop points.
3. Inspect SFD stream layout (MPEG-1? audio ADX?) with ffprobe once ffmpeg available (not installed; apt needs user).
4. Start shared-header reconstruction: pick a self-contained subsystem (math/CVector, BasicString) and compile its decomp sources with sh-elf-g++ into the ELF; write host-side tests against known outputs.
