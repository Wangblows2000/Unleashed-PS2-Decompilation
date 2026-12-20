# Perf ledger (docs/PERF_RESCUE.md). Measured values only.
Metric: ms per game update, Dragon Road Act 1 (tests/stage/dragon_road_a1.pad), frame skip off (PROF builds force it), Flycast reicast_emulate_framebuffer=enabled, Deck host.
ms/update = PROF window ms / rendered frames, window = fields 6580-7179 (gameplay, after bench:loaded at field 6065 + countdown). Earlier windows are menus/loading.

| build | commit | ms/update | conditions | top hotspots (window self time) | hardware |
|---|---|---|---|---|---|
| b190p (PROF=1) | 9ac42693 | 106.1 (94 frames in 10.0 s; non-idle CPU 102.5 ms/frame; 6.36 vblanks/frame). Previous window (fields 5983-6580, countdown tail) 124 ms | gdi PROF=1, run_script dragon_road_a1.pad, wall 2400 (ran 7200 fields), Deck | dc_vu1_vif1_run 3.7%, dc_sd_nc_PIv 3.4%, ta_iv_run 3.4%, dc_gs_gif_stream 3.1%, dc_vu1n_sd_nc 2.8%, gs_pvr_vu_next 2.8%, vu1n_p2_S2 2.5%, vu1n_ta_iv_s 2.5%, draw.constprop.0 2.3%, dc_vu1n_sd_skin 2.3%, sd_c7a466da 2.2%, dc_sd_match_p 2.1%, dma_run 2.1%, sd_try 1.7%, gs_write 1.5%. Classes: platform 65%, decomp 25.5%, kos 2.7% | untested |

Gate b190p: 47 trap stubs, 154 compile_fail, 0 `GAME: MISSING` (build-gate/b190p.txt).
