# Diagnostic overhead in the measured windows (proposals, owner: lead/platform)

Boot window of build-snap 93fa61db (docs/SH4_PERF.md, flycast RAM32, 7635 non-idle samples): 21.8 % of non-idle
CPU goes to diagnostics. These numbers are emulator-measured. Both costs also exist on hardware, because
scif_write busy-waits on the FIFO at the programmed baud whether or not a cable is attached.

1. Serial logging, 16.4 % (scif_write 14.1 % + scif_flush 2.3 %, all from dbgio/printf). At 115200 baud each byte
   keeps the CPU in scif_write for about 87 us. The WD watchdog dumps, the HW:/GS-PVR: statistics lines and the
   HEAP tables are the bulk of it.
   Options:
   - (a) Use a quiet level for performance runs that keeps errors and first-occurrence warnings and drops
     periodic dumps.
   - (b) For emulator-only dev builds, set SCBRR2 = 0 (1.5625 Mbaud, about 6.4 us per byte; dc_prof.c does this
     during its dumps). Do not use it with a real serial cable at 115200: the output would be unreadable.
   - (c) Write logs into a RAM ring buffer that a priority-1 thread drains.
2. dc_stack_check on every ps2_syscall, 5.4 % (dc_stack_check.part.0; callers ps2_syscall 404 samples,
   dc_sceSifCallRpc 4, wd_thread 1). Each call scans GUARD/4 canary words of every registered stack.
   Options:
   - (a) Check only the current thread's stack.
   - (b) Check every 64th syscall, keeping the watchdog's periodic full check.
   - (c) Compile it out unless DIAG=1.
   A breach would still be caught, at most a few milliseconds later.

Measure again after either change with tools/prof/inject.py (docs/SH4_PERF.md).
