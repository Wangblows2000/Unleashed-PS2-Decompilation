# Performance rescue (user directive 2026-12-20; overrides the preserve-original/avoid-rewrite parts of repo/CLAUDE.md for perf work)

Unchanged rules: push only to dreamcast-port; stock 16 MiB; build-time conversion; no game data in git.

## Metric
*Since 2026-12-21 the console is the ground truth (docs/HW_33MS_PLAN.md): 33.3 ms per update in every stage on a real
Dreamcast. The Flycast metric below is for regression checks and relative CPU changes only. The rest of this file holds.*
- 33.3 ms per GAME UPDATE, Dragon Road Act 1, frame skip OFF, dev PROF build, tests/stage/dragon_road_a1.pad,
  Flycast reicast_emulate_framebuffer=enabled, tools/prof/symbolize.py. Milestones 80 / 50 / 33.3 ms; never stop at one.
- Frame skip stays a user option and never counts. One baseline PROF run, then one per integrated batch.
- Ledger: docs/PERF_LEDGER.md (build, commit, ms/update, conditions, top hotspots, hardware status). Measured only.

## Authority
Replace expensive translated PS2 functionality with native SH-4 / PowerVR / KOS code where the profile justifies it.
Priority (re-ranked by the baseline): rendering (VIF/VU1 -> direct TA), decompression/copies/paging, disc/archive CPU
side, hot gameplay (animation, physics, collision), translated-code quality (mips2c/gamelink). Flycast hides GD-ROM
seeks: separate CPU cost from disc latency; judge latency only on hardware.

## Completeness (hard)
- A native replacement serves its original callers through the same interface: state, side effects, callbacks,
  return values, vtables, ctor/dtor behaviour.
- Cases it does not cover call the original implementation, which stays linked. Fallback is chosen by runtime
  conditions and keeps the full semantics; no partial updates, no double execution. No new build switch.
- The original path is deleted only once the replacement demonstrably covers every case.
- No stubs / no-ops / placeholders. Untested is not unused.
- Gate per build: gamelink unresolved/trap-stub list and the count of `GAME: MISSING` lines, diffed against the previous
  build; any increase is investigated and recorded. Replacements are recorded in docs/COMPATIBILITY.md (replaced / kept /
  deferred, entry points, fallback coverage, unverified cases).

## Stability
- A build that does not boot on hardware has no release value. final/ keeps the last-booted-on-hardware GDI.
- Hardware status 2026-12-20: b186 hung; b187-b190 and all EXPDISC builds untested on hardware.
- Every 2-3 integrated batches: release GDI + console test request naming build and commit. A hardware hang beats perf work.

## Agents
- At most 4 implementers (own git worktree + branch ws-<area>, disjoint files) + the lead as integrator/merger.
- Sonnet for measurement/audit/review; Opus/Fable for native rewrites. Reports <= 15 lines.
- Build time is never idle time; the next task comes from the backlog in HANDOFF.md.
- Limits: <= 3 emulator runs at once; one Deck build queue (deck.sh, lead); heavy local jobs via tools/memguard.sh + ionice -c3.

## Pipeline and testing
- Per change: compile, trap-list gate, targeted subsystem test.
- Per batch: tools/gates.sh + one DR PROF run, compared with the previous batch.
- Before a console checkpoint: a second stage, stage transitions, VMU save/load, audio, boot/title.
- Never claim more than was checked: a Flycast pass is not hardware proof; DR is not the whole game.

## Quota
At 90% weekly usage: no new agents; commit and push; HANDOFF.md (state, backlog, measured ms, last tested commit,
hardware status); report and stop.
