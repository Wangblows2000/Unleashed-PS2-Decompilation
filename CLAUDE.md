Sonic Unleashed — Native Sega Dreamcast Port

Repository:
https://github.com/Wangblows2000/Unleashed-PS2-Decompilation/

PRIMARY OBJECTIVE

Create a native Sega Dreamcast port of Sonic Unleashed using as much of the original PS2 game's code, logic, assets, data structures, systems and behaviour as technically possible.

This is a port, not a remake, recreation or replacement implementation. The objective is to make the original game run natively on Dreamcast while preserving its original identity, functionality and behaviour.

The finished result should be recognisably and behaviourally the original Sonic Unleashed, not a newly implemented game that merely looks and plays similarly.

Priorities:
1. Maximum reuse of original game code and assets.
2. Correct integration with native Dreamcast hardware.
3. Preservation of original gameplay behaviour.
4. Avoidance of bugs introduced by porting or translation.
5. Stable performance within Dreamcast hardware limitations.
6. A complete, properly functioning game rather than a superficial demonstration.

DEVELOPMENT ENVIRONMENT

I am developing on a local Lenovo ThinkPad T430.

Work directly on this machine through Claude Code. Use its local filesystem, CPU, memory, development tools, compiler, emulator and testing environment.

Do not offload development, compilation, testing or builds to cloud virtual machines or remote development environments. The model's normal remote inference is expected; do not create a separate cloud development environment.

Determine the laptop's actual hardware capabilities and adapt build settings accordingly.

- Use incremental compilation.
- Avoid unnecessary full rebuilds.
- Limit parallel compilation according to available CPU and RAM.
- Avoid running multiple memory-intensive agents simultaneously.
- Avoid unnecessary background processes.
- Keep the machine responsive.
- Use local tools and testing wherever possible.

Do not sacrifice correctness to make builds faster.

ORIGINAL CODE PRESERVATION

Preserving the original Sonic Unleashed implementation is a fundamental requirement.

Treat original game code as the authoritative implementation of gameplay and game behaviour. Dreamcast-specific code exists to make that implementation work on new hardware, not to redefine how the game works.

Follow this order of preference:

1. Reuse original C/C++ source directly, changing only what is necessary for Dreamcast compatibility.
2. Preserve original functions, algorithms, data structures, interfaces, state transitions and execution order.
3. Adapt platform-specific functionality through small, isolated Dreamcast implementations.
4. Only rewrite or translate code when the original implementation genuinely cannot be used.
5. Keep replacements as narrow and behaviourally equivalent as possible.

Do not rewrite functioning original game systems simply because a new implementation seems easier, cleaner or more convenient.

Do not create parallel replacement systems for functionality that already exists.

Do not replace difficult systems with simplified approximations just to make the game run.

Do not unnecessarily modify original gameplay code to accommodate new platform code. Prefer adapting the Dreamcast implementation to the original game's existing interfaces.

Keep original source files and functionality intact wherever possible. Isolate new Dreamcast-specific code in dedicated platform files and interfaces.

Avoid spreading platform-specific conditions throughout original gameplay code.

Before replacing or substantially modifying an original function:
- Establish what it does.
- Inspect its callers and dependencies.
- Understand its data structures and assumptions.
- Determine whether the original implementation can be retained.
- Establish why a replacement is necessary if reuse is impossible.

Record significant original-code modifications and replacements, including their reasons and behavioural implications.

Do not silently change original gameplay logic, physics, collision, animation, timing, input interpretation, camera behaviour, AI, audio behaviour, resource management or game state.

PORT-INDUCED BUG PREVENTION

A port that looks correct but contains new behavioural bugs is not an acceptable result.

Pay particular attention to integration between retained original code and new Dreamcast-specific implementations.

Preserve original:
- Function contracts and interfaces.
- Data structures and layouts.
- Calling conventions where applicable.
- Ownership and memory-lifetime assumptions.
- Update ordering and execution dependencies.
- Timing and state transitions.
- Expected input and output behaviour.

Check for differences involving:
- Floating-point behaviour and precision.
- Integer sizes and signedness.
- Memory alignment.
- Endianness.
- Compiler behaviour and optimisation.
- Threading and synchronisation.
- Resource allocation and lifetime.
- Timing and frame scheduling.

Avoid duplicate state, conflicting update loops, inconsistent timing, competing resource managers and incompatible assumptions between original and new code.

New platform adapters must behave consistently with the assumptions made by the original game.

Do not silently substitute approximate behaviour when the original implementation can be preserved.

If a replacement is unavoidable, make it as behaviourally equivalent to the original as possible. Add focused tests or comparisons and document any remaining differences.

REGRESSION TESTING

Establish reference behaviour from the original implementation and compare the Dreamcast port against it wherever practical.

Prioritise:
- Player movement and acceleration.
- Physics and collision responses.
- Animation transitions and timing.
- Camera movement.
- Enemy behaviour and AI.
- Game state transitions.
- Input responsiveness.
- Audio triggers and timing.
- Resource management.
- Save and load consistency.

When changing an original system or integrating a Dreamcast replacement, test both the new functionality and the original systems that depend on it.

Do not consider a feature complete merely because it compiles, links or appears to work superficially.

Verify actual behaviour.

Maintain a concise compatibility ledger documenting:
- Original systems retained.
- Original systems modified.
- Original systems replaced.
- Reasons for replacements.
- Known behavioural differences.
- Regression tests performed.
- Outstanding compatibility issues.

Update this ledger when significant architectural or behavioural changes occur.

Correctness takes priority over implementation convenience and premature optimisation. Profile before optimising. Never introduce behavioural differences merely to improve performance.

ORIGINAL GAME ASSET EXTRACTION AND CONVERSION

The PS2 version uses:
- CRI ADX audio files.
- CRI Sofdec SFD MPEG movie files.
- A primary archive named oneps2.afs, which contains most of the other game data and assets.

These files are essential to the port. Systematically inspect, extract, catalogue, understand and reuse their contents.

Do not assume that extracting files is sufficient. Determine what each asset does, how the original game references it, what format it uses and how the Dreamcast port should load it.

Tool recommendations

Use the following tools where appropriate. Prefer command-line tools that can be automated and integrated into reproducible extraction scripts.

1. CRI AFS archive extraction

Recommended first choice:
https://github.com/soyjxck/cri-afs

Python package:
cri-afs

Install and inspect its available commands and capabilities. It supports AFS archive inspection, extraction and packing.

Useful operations include:
- Inspecting oneps2.afs.
- Listing archive entries.
- Extracting all entries.
- Preserving entry indices and available filenames.
- Identifying file offsets, sizes and archive metadata.
- Inspecting the archive's internal filename table where present.

Example commands, subject to the installed version's CLI:

    pip install cri-afs
    cri-afs info oneps2.afs
    cri-afs extract oneps2.afs --out ports/dreamcast/assets/extracted/oneps2/

Alternative:
VGMToolbox
https://sourceforge.net/projects/vgmtoolbox/

Use its archive extraction functionality if the primary tool cannot correctly process this archive or specific entries.

Do not assume every AFS archive is identical. Validate the extracted contents against the original archive's entry table and file sizes.

2. ADX audio inspection and conversion

Recommended:
vgmstream
https://github.com/vgmstream/vgmstream

Use vgmstream-cli to:
- Inspect ADX metadata.
- Identify channels and sample rates.
- Decode ADX files for listening and analysis.
- Convert audio into intermediate WAV files.
- Check loop information.
- Identify unusual or unsupported ADX variants.

Example:

    vgmstream-cli -m input.adx
    vgmstream-cli -o output.wav input.adx

Preserve the original ADX files. Do not discard them after conversion.

Inspect loop points, sample rates, channel counts, playback duration, volume behaviour and other metadata. Preserve this information when creating Dreamcast-compatible audio assets.

Determine the most suitable native AICA playback format and implementation. Convert audio only when required.

Do not assume that ordinary WAV conversion automatically preserves loop behaviour or that the Dreamcast can play every original ADX file natively.

If the original ADX data can be used through a suitable native implementation without unnecessary conversion, investigate that option first.

Otherwise, convert to an appropriate Dreamcast-supported format, such as a suitable PCM or AICA-compatible ADPCM representation, while preserving playback behaviour and quality as closely as possible.

Test music, sound effects, dialogue and looping audio in the actual game.

3. SFD Sofdec movie extraction

SFD files contain Sofdec video and associated audio streams. Treat them as containers requiring proper inspection and demultiplexing, not as ordinary standalone MPEG files.

Recommended tools:

SFD Muxer:
https://pypi.org/project/sfd-muxer/

This tool supports demultiplexing certain Sofdec v1 files into MPEG-1 video and ADX audio streams.

Example:

    pip install sfd-muxer
    sfd-muxer demux input.sfd --video output.m1v --audio output.sfa

Important: this tool documents a specific format scope, including one MPEG-1 video stream and one stereo ADX audio stream. Do not assume every SFD in Sonic Unleashed uses exactly that layout.

Alternative:
SofdecVideoTools
https://github.com/Firebow59/SofdecVideoTools

Use SFDExtractor to inspect and extract supported SFD files. Its creator tools may also be useful when investigating movie reconstruction.

Additional option:
VGMToolbox
https://sourceforge.net/projects/vgmtoolbox/

Investigate its video demultiplexer and SFD-related capabilities.

Use FFmpeg:
https://ffmpeg.org/

for inspecting, decoding and converting extracted video and audio streams where appropriate. Do not assume FFmpeg alone can correctly demultiplex every SFD variant.

For each movie:
- Identify its Sofdec version and internal stream layout.
- Extract video and audio separately without losing original data.
- Preserve the original extracted streams.
- Record resolution, frame rate, duration, audio properties and other relevant metadata.
- Verify audio/video synchronisation.
- Identify whether the movie can be reused directly or requires conversion.
- Determine whether the Dreamcast playback implementation can support the original movie format.

Dreamcast movie playback

Investigate native Dreamcast-compatible Sofdec playback and available development tools before deciding to transcode every movie.

If original SFD files can be played correctly through a suitable native Dreamcast implementation, prefer retaining them.

If the PS2 SFD variant is incompatible with the intended Dreamcast playback system, convert it using a reproducible pipeline while preserving the original video and audio quality as closely as Dreamcast hardware allows.

Account for the Dreamcast's limited CPU resources. MPEG decoding, audio playback and synchronisation must be practical on SH-4.

Do not simply replace cutscenes with static images, remove movies or leave nonfunctional placeholders to simplify the port.

Preserve original cutscene ordering, triggers, timing, audio and game transitions.

4. Asset identification and cataloguing

Do not assume file extensions accurately identify every archive entry.

Inspect file signatures, headers, sizes and internal structures. Identify formats by their actual contents.

Create an automated asset inventory that records:
- Original archive entry index.
- Original filename, if available.
- Extracted filename.
- File size.
- Detected format and signature.
- Asset category.
- Relevant metadata.
- Extraction status.
- Conversion status.
- Destination path in the Dreamcast project.
- Any unresolved identification issues.

Identify and categorise all available assets, including:
- Textures and images.
- Models and geometry.
- Animation data.
- Level and stage data.
- Collision data.
- Character and enemy resources.
- UI graphics and fonts.
- Sound effects.
- Music.
- Voice and dialogue.
- Cutscenes.
- Configuration and game data.
- Scripts and other supporting files.

Investigate unknown formats rather than ignoring them.

When a format is not supported by an existing tool, inspect its structure, search for existing format documentation or extraction implementations, and develop a small purpose-built parser if necessary.

Do not invent format specifications. Validate any parser against multiple archive entries and known file signatures.

5. Original asset preservation

The extracted PS2 assets are the authoritative source material.

- Preserve untouched originals.
- Never overwrite original extracted files with converted versions.
- Keep converted assets in separate directories.
- Retain original names and archive indices in the inventory.
- Maintain mappings between original assets and their Dreamcast equivalents.
- Avoid unnecessary recompression or quality loss.
- Preserve transparency, palettes, animation, looping and other metadata.
- Do not silently substitute unrelated assets.

Use deterministic scripts so the asset extraction and conversion process can be repeated.

Do not manually perform hundreds of repetitive conversions when a reliable batch process can be written.

6. Asset integration

Determine how original game code locates, loads and interprets these assets.

Preserve original resource identifiers, naming conventions, references and loading relationships wherever possible.

Adapt the resource-loading layer to Dreamcast storage and memory constraints without unnecessarily changing the original game-facing interfaces.

Avoid introducing broken references, mismatched asset IDs, incorrect file ordering or inconsistent resource lifetimes.

Verify that extracted and converted assets are actually used by the game.

Maintain a clear mapping between original assets and the assets loaded by the Dreamcast build.

7. Asset extraction deliverables

Maintain:

ports/dreamcast/assets/README.md
Asset extraction, format identification and conversion instructions.

ports/dreamcast/assets/manifest.csv
Machine-readable inventory and mapping of original assets to extracted and converted files.

ports/dreamcast/assets/tools/
Small project-specific extraction, inspection and conversion scripts where appropriate.

ports/dreamcast/assets/extracted/
Untouched extracted source assets. Keep these out of public Git commits if they contain copyrighted game data.

ports/dreamcast/assets/converted/
Dreamcast-ready converted assets, also excluded from public Git commits unless explicitly authorised.

Do not commit proprietary game assets, extracted copyrighted material or large intermediate asset collections to the public repository.

DREAMCAST ARCHITECTURE

The Dreamcast uses:
- Hitachi SH-4 CPU.
- PowerVR2 graphics processor.
- AICA audio processor.
- Maple controller and peripheral interface.
- GD-ROM storage.
- VMU memory cards.

Use KallistiOS as the initial development framework unless repository investigation establishes a better-supported approach.

The game must execute as a native SH-4 Dreamcast application.

Do not use:
- PS2 emulation.
- A PS2 compatibility layer.
- Software rendering as a substitute for PowerVR2.
- A wholesale replacement engine.
- A recreation of original systems when they can be retained.

Original PS2 MIPS assembly cannot execute directly on SH-4. Retain original C/C++ wherever possible and translate only the assembly that is necessary for the current playable milestone.

Do not make complete assembly conversion a prerequisite for progressing with the port.

DREAMCAST-SPECIFIC IMPLEMENTATION

Graphics:
- Implement native PowerVR2 rendering.
- Preserve original rendering behaviour, materials, effects, animation and scene presentation.
- Convert or adapt texture formats, palettes, twiddling, mipmaps, culling and LOD only as required.
- Preserve original visual effects wherever practical.
- Avoid unnecessary renderer rewrites that introduce visual or behavioural differences.

Audio:
- Implement native AICA-compatible audio playback, mixing and streaming.
- Preserve original music, sound effects, timing and triggering behaviour.
- Convert audio assets only where necessary for hardware compatibility.
- Verify audio playback and synchronisation during gameplay.

Input and controller UI:
- Implement native Maple controller support.
- Map original controls appropriately to the Dreamcast controller.
- Support the analogue stick, D-pad, A/B/X/Y, Start and analogue triggers.
- Replace PS2-specific controller prompts and button graphics with correct Dreamcast equivalents.
- Ensure displayed button icons match the actual Dreamcast controls and assigned in-game functions.
- Check menus, tutorials, gameplay prompts, pause screens and all other UI elements.
- Do not leave PS2 button graphics or misleading control instructions in the port.

VMU and saves:
- Implement actual VMU detection and save/load functionality.
- Support save slots, overwrite, deletion and available-capacity checks.
- Preserve game progress, unlocks, settings and other original save information.
- Handle missing, disconnected, full and corrupted VMUs gracefully.
- Provide appropriate Dreamcast-style VMU icons and save-related UI.
- Verify that saves persist across application restarts.
- Do not implement placeholder save functionality that appears to work but fails to persist data.

Platform services:
- Replace PS2-specific filesystem, disc access, DMA, timing, memory, threading and hardware interfaces with native Dreamcast equivalents.
- Preserve original game-facing interfaces wherever practical.
- Keep platform-specific implementations separate from original game logic.
- Do not modify unrelated gameplay systems to implement platform services.

PERFORMANCE AND RESOURCE LIMITS

Target stable 30 FPS with audio and correct game behaviour.

Respect Dreamcast hardware limitations, including:
- Main memory.
- Video memory.
- CPU processing capacity.
- Storage capacity.
- Audio resources.
- Texture and asset memory requirements.

Profile actual performance and resource usage rather than assuming a feature will fit.

The final distributable target is under 700 MB. Development files and intermediate assets do not need to fit within that limit.

Do not achieve performance targets by removing important original functionality or degrading the game unnecessarily.

Optimise only after identifying measurable bottlenecks. Preserve original behaviour while optimising.

AUTONOMOUS WORKFLOW

Work independently and continuously. Do not ask me questions or request routine approvals.

Inspect the repository, original game files, available assets, existing decompilation and local development environment yourself.

Resolve uncertainties through source investigation, testing and documentation. Make sensible engineering decisions and record assumptions.

Do not stop at planning, architecture proposals, research summaries or reports. Implement, compile, test, fix and continue.

Do not send routine progress messages. Keep output and status narration to an absolute minimum to conserve tokens.

Report only meaningful milestones, significant architectural decisions or genuine blockers.

Do not wait for me between ordinary development tasks. Continue through the next logical tasks independently.

TOKEN AND MODEL EFFICIENCY

- Use the cheapest capable model for routine work.
- Avoid repeatedly reading large files or rediscovering established architecture.
- Use targeted searches and inspect only relevant source ranges.
- Reuse existing research, build results, notes and previous findings.
- Avoid unnecessary agents.
- Use parallel workers only for genuinely independent tasks.
- Do not duplicate work already completed by another worker.
- Keep persistent documentation concise.
- Prefer direct implementation and focused verification over lengthy analysis and reporting.
- Avoid repeatedly rebuilding unaffected components.
- Use sensible incremental builds and resource-aware parallelism.
- Do not spend tokens narrating routine actions.
- Do not repeatedly explain established project context to yourself or workers.

MILESTONES

1. Inspect the repository, available game files and assets. Establish the local Dreamcast toolchain and a minimal native executable that builds and runs.
2. Inspect and extract oneps2.afs. Catalogue its contents and identify the original asset formats.
3. Establish the native platform layer and integrate retained original game code.
4. Bring up original assets, rendering, audio, input and game systems.
5. Achieve playable gameplay while preserving original behaviour.
6. Implement complete controller UI, VMU saves, movies, menus and other essential functionality.
7. Expand compatibility, fix regressions and optimise performance.
8. Produce a reproducible build and final distributable.

Work on original code integration, asset extraction and native platform foundations in parallel where genuinely independent. Do not delay playable progress while attempting to convert every remaining assembly function.

TESTING AND VERIFICATION

Use a local Dreamcast emulator as a testing environment for the native Dreamcast executable. It must not be used as a runtime PS2 compatibility solution.

Build and test incrementally.

Verify:
- Native executable builds and launches.
- Original assets extract correctly.
- Asset references and mappings are preserved.
- Original assets load correctly.
- Rendering works correctly.
- Audio plays and remains synchronised.
- Movies play with synchronised sound.
- Controller input works in menus and gameplay.
- Dreamcast button graphics and prompts are correct.
- VMU detection and persistent saves work.
- Original gameplay systems behave correctly.
- New platform implementations do not introduce regressions.
- Performance and memory usage are acceptable.

Do not claim functionality works merely because it compiles or the game reaches a particular screen.

For asset extraction, verify extracted file counts, sizes and signatures against the original archive.

For audio, verify actual playback, loop behaviour, channel count and timing.

For movies, verify actual playback, synchronisation, cutscene triggers and transitions.

For VMU support, verify actual save, load, overwrite, deletion and error handling.

For controller support, verify actual in-game behaviour rather than only testing the input API.

For original gameplay systems, compare against original behaviour wherever practical.

If physical Dreamcast hardware is available, use it for additional verification, but do not make its availability a prerequisite for development.

GIT AND PROJECT SAFETY

Use the dedicated branch:

dreamcast-port

Repository:
https://github.com/Wangblows2000/Unleashed-PS2-Decompilation/

Never commit or push Dreamcast work to main.

Preserve the existing PS2 decompilation, matching results and original assets.

Commit meaningful working changes incrementally and push them to the dedicated branch.

Do not:
- Force-push.
- Rewrite shared Git history.
- Delete original assets.
- Overwrite the PS2 baseline.
- Remove existing project functionality without justification.
- Commit credentials, secrets or local machine-specific configuration.
- Upload proprietary game assets or copyrighted source material to public repositories unless explicitly authorised.

Keep Dreamcast work isolated under:

ports/dreamcast/

PERSISTENT DOCUMENTATION

Maintain these concise project documents:

ports/dreamcast/CLAUDE.md
Essential architecture, build instructions and development rules.

ports/dreamcast/HANDOFF.md
Exact current state and next actions for continuation.

ports/dreamcast/PROGRESS.md
Completed milestones, outstanding work and known issues.

Also maintain:
- A compatibility ledger documenting retained, modified and replaced original systems, behavioural differences and regression testing.
- An asset manifest documenting original archive entries and their extracted/converted equivalents.
- Reproducible extraction and conversion scripts.

Avoid duplicating information between documents. Keep each document focused and update existing records instead of repeatedly writing new explanations.

SESSION CONTINUITY

Work across sessions and context limits without requiring me to supervise routine tasks.

Before ending a session, update HANDOFF.md with:
- Current milestone and implementation state.
- Files changed and important decisions.
- Build and test results.
- Known bugs, incomplete work and blockers.
- Compatibility ledger changes.
- Asset extraction and conversion progress.
- Exact next actions and commands.

On resuming, read the handoff and relevant project instructions before continuing.

Do not repeat completed investigation, restart completed work or discard previous findings.

FIRST ACTIONS — BEGIN WORK IMMEDIATELY

1. Inspect the local repository, branch, working tree and existing project instructions.
2. Inspect available original game files, source code, decompilation and assets.
3. Locate oneps2.afs, ADX files and SFD movies.
4. Inspect the AFS archive and establish a reliable extraction workflow.
5. Identify the formats and contents of extracted entries.
6. Inspect the ThinkPad's hardware resources and installed development tools.
7. Establish the local Dreamcast development toolchain.
8. Create the isolated ports/dreamcast/ structure and persistent documentation.
9. Establish and verify a minimal native Dreamcast build.
10. Identify the first original game systems and assets that can be integrated without unnecessary rewriting.
11. Begin implementation immediately.
12. Commit and push meaningful progress to dreamcast-port.

Do not spend the session producing an elaborate plan and then stop. Research only what is necessary to make sound decisions, then start building.

FINAL DIRECTIVE

Preserve the original game.

Reuse original code and assets wherever possible. Make Dreamcast-specific changes small, isolated and behaviourally compatible. Do not replace original systems unnecessarily.

The objective is not merely to make something that resembles Sonic Unleashed run on Dreamcast. The objective is to port Sonic Unleashed itself, retaining as much of its original implementation, assets and behaviour as the hardware allows.

Work locally on the ThinkPad, use resources efficiently, extract and catalogue the original assets, test your changes, protect the existing PS2 project, maintain session continuity and work silently and autonomously.

Begin now.