/* One GD-ROM command at a time through the BIOS (included by dc_disc.c; host test tests/gdrom/gdread_host.c with a fake BIOS).
 *
 * Why not KOS's cdrom_read_sectors_ex(dma) / cdrom_reinit:
 *  - The BIOS gives a finished command's result ONCE: the next query of the same request answers "not found" (0), after a
 *    failure as after a success. KOS's DMA-end and vblank handlers query, then the thread queries again and takes "not
 *    found" for success: a read that failed in the drive came back as good, its buffer unfilled or half filled.
 *    Here every query goes through gd_look, which keeps the first final answer; "not found" without one is a failure.
 *  - KOS waits without a limit for the end of a DMA, and its own time limit (INIT, 10 s) aborts by taking the G1
 *    semaphore it already holds: asleep for ever.
 * A command that does not end is aborted (BIOS reset if that fails too) and the G1 DMA switched off before anyone reuses the
 * buffer; gd_read_sure then starts the drive again and repeats the read. Every such case is counted (gd_st, hang report and
 * perf line). Called on the reader thread, and by dc_disc_init before there is one. */
#ifndef GD_REG
#define GD_REG(a) (*(volatile uint32_t *)(a))
#endif
#define GD_DMA_EN 0xA05F7414u                /* SB_GDEN, SB_GDST: G1 DMA enable, start / running */
#define GD_DMA_ST 0xA05F7418u
extern semaphore_t _g1_ata_sem;              /* KOS cdrom.c: one user of the G1 bus */

enum { GD_OK = 0, GD_FAILED = -1, GD_LOST = -2, GD_SHORT = -3, GD_TIMEOUT = -4, GD_NOSEND = -5 };
static const char *const gd_name[6] = { "ok", "drive error", "answer lost", "short read", "no end", "not accepted" };
static struct { uint32_t failed, lost, shrt, tmo, nosend, resets, inits; int32_t err1, err2; uint32_t lba; } gd_st;   /* err*, lba: the last failure */
static volatile gdc_cmd_hnd_t gd_hnd;        /* the running command, 0 = none */
static volatile int gd_res;                  /* its final answer */
static volatile uint8_t gd_dma, gd_busy, gd_end;   /* interrupts look too (a DMA read); the BIOS has not begun it yet; its DMA ended, the BIOS not yet */
static cd_cmd_chk_status_t gd_cs;            /* with gd_res */
static semaphore_t gd_sem;

static int gd_look(void) {                   /* interrupts off or in one: 1 = nothing runs (any more) */
    cd_cmd_chk_status_t cs = { 0 };
    if (!gd_hnd) return 1;
    syscall_gdrom_exec_server();
    const int r = syscall_gdrom_check_command(gd_hnd, &cs);
    gd_busy = r == CD_CMD_BUSY;
    if (r == CD_CMD_PROCESSING || r == CD_CMD_BUSY || r == CD_CMD_STREAMING) return 0;
    gd_res = r; gd_cs = cs; gd_hnd = 0;
    return 1;
}
static void gd_irq(uint32_t code, void *data) {   /* DMA end, overrun, illegal address; every vblank (a failure ends without a DMA interrupt) */
    (void)code;                              /* data: 0 = vblank */
    if (!gd_dma || !gd_hnd) return;
    if (gd_look()) gd_dma = 0;
    else if (data && !gd_end) gd_end = 1;    /* the thread asks every ms from now on (a late one of the command before does no more than that) */
    else return;
    sem_signal(&gd_sem);
    thd_schedule(true);
}
static void gd_setup(void) {
    static int on;
    if (on) return;
    on = 1;
    sem_init(&gd_sem, 0);                    /* (runtime: a soft restart keeps .data) */
    gd_hnd = 0; gd_dma = 0;
    asic_evt_set_handler(ASIC_EVT_GD_DMA, gd_irq, (void *)1);   /* in place of KOS's, which acts only on reads KOS began */
    asic_evt_set_handler(ASIC_EVT_GD_DMA_OVERRUN, gd_irq, (void *)1);
    asic_evt_set_handler(ASIC_EVT_GD_DMA_ILLADDR, gd_irq, (void *)1);
    asic_evt_enable(ASIC_EVT_GD_DMA, ASIC_IRQB);
    asic_evt_enable(ASIC_EVT_GD_DMA_OVERRUN, ASIC_IRQB);
    asic_evt_enable(ASIC_EVT_GD_DMA_ILLADDR, ASIC_IRQB);
    vblank_handler_add(gd_irq, NULL);
}
static int gd_wait(uint32_t ms) {            /* 1 = the command ended */
    const uint64_t t0 = timer_ms_gettime64();
    for (;;) {
        const irq_mask_t o = irq_disable();
        const int end = gd_look(), busy = gd_busy || !gd_dma || gd_end;
        irq_restore(o);
        if (end) return 1;
        if (timer_ms_gettime64() - t0 >= ms) return 0;
        if (busy) thd_sleep(1); else sem_wait_timed(&gd_sem, 20);
    }
}
/* A DMA read that may have worked all the same: no answer (what KOS took for "good"), or "recovered error" (sense key 1: the drive got the
 * data at last). The mark at the buffer's end decides (gd_read). */
static int gd_maybe(int rc) { return rc == GD_LOST || (rc == GD_FAILED && gd_cs.err1 == 1); }
/* After a failure, the bus held: nothing may land in the buffer later. The enable bit goes back once the DMA stands (as a normal end leaves
 * it): that the BIOS sets it for every read is not known. */
static void gd_dma_off(void) {
    if (!(GD_REG(GD_DMA_ST) & 1u)) return;
    const uint64_t t0 = timer_ms_gettime64();
    const uint32_t en = GD_REG(GD_DMA_EN);
    GD_REG(GD_DMA_EN) = 0;
    while ((GD_REG(GD_DMA_ST) & 1u) && timer_ms_gettime64() - t0 < 100) thd_sleep(1);
    if (!(GD_REG(GD_DMA_ST) & 1u)) GD_REG(GD_DMA_EN) = en;
}
/* Interrupts off for each call of the BIOS: its server must not be entered twice. */
static int gd_cmd(cd_cmd_code_t cmd, void *param, int dma, uint32_t ms) {
    int rc, sent;
    sem_wait(&_g1_ata_sem);
    while (sem_trywait(&gd_sem) == 0) ;
    const uint64_t t0 = timer_ms_gettime64();
    for (;;) {
        const irq_mask_t o = irq_disable();
        const gdc_cmd_hnd_t h = syscall_gdrom_send_command(cmd, param);
        syscall_gdrom_exec_server();
        if (h > 0) { gd_res = 0; gd_hnd = h; gd_dma = (uint8_t)dma; gd_busy = 1; gd_end = 0; }
        irq_restore(o);
        sent = h > 0;
        if (sent || timer_ms_gettime64() - t0 >= 1000) break;
        thd_sleep(1);
    }
    if (!sent) { rc = GD_NOSEND; memset(&gd_cs, 0, sizeof gd_cs); }
    else if (gd_wait(ms)) rc = gd_res == CD_CMD_COMPLETED ? GD_OK : gd_res == CD_CMD_NOT_FOUND ? GD_LOST : GD_FAILED;
    else { rc = GD_TIMEOUT; memset(&gd_cs, 0, sizeof gd_cs); }
    gd_dma = 0;
    if (rc == GD_TIMEOUT || rc == GD_NOSEND) {
        irq_mask_t o = irq_disable();
        if (gd_hnd) syscall_gdrom_abort_command(gd_hnd);
        irq_restore(o);
        if (rc == GD_NOSEND || !gd_wait(1000)) {
            o = irq_disable();
            gd_hnd = 0;
            syscall_gdrom_reset(); syscall_gdrom_init();
            irq_restore(o);
            gd_st.resets++;
        }
    }
    if (rc && !(dma && gd_maybe(rc))) gd_dma_off();
    sem_signal(&_g1_ata_sem);
    return rc;
}
/* The drive after a disc change, a lost or an endless command; 0 = ready. */
static int gd_reinit(void) {
    int rc = GD_FAILED;
    gd_st.inits++;
    for (int k = 0; k < 5; k++) {            /* "unit attention" is reported once per change */
        rc = gd_cmd(CD_CMD_INIT, NULL, 0, 15000);
        if (rc != GD_FAILED || gd_cs.err1 != 6) break;
    }
    return rc && rc != GD_LOST ? rc : cdrom_change_datatype(CDROM_READ_DEFAULT, -1, -1);
}
/* n sectors at FAD fad, once. dma: buf 32-byte aligned, P1 or P2 (P2: the caller purges its own cached view). */
static int gd_read(uint32_t fad, uint32_t n, void *buf, int dma) {
    cd_read_params_t p = { .start_sec = fad, .num_sec = n, .buffer = buf, .is_test = 0 };
    /* Far above any healthy read: a disc that stands must spin up first, and KOS allows the drive 10 s for its whole start (INIT). */
    const uint32_t bytes = n * 2048u, ms = 15000u + n * 10u;
    if (!dma) return gd_cmd(CD_CMD_PIOREAD, &p, 0, ms);
    /* A mark in the last 32 bytes: still there after a "completed" read = the DMA did not fill the buffer. One that still runs is let run. */
    static uint32_t salt;
    volatile uint32_t *const end = (volatile uint32_t *)(((uintptr_t)buf | 0x20000000u) + bytes - 32u);
    const uint32_t m = (salt += 0x9E3779B9u) ^ fad;
    if (!((uintptr_t)buf & 0x20000000u)) dcache_inval_range((uintptr_t)buf, bytes);
    for (uint32_t i = 0; i < 8; i++) end[i] = m + i * 0x01000193u;
    (void)end[7];
    p.buffer = (void *)((uintptr_t)buf & 0x1FFFFFFFu);
    int rc = gd_cmd(CD_CMD_DMAREAD, &p, 1, ms);
    if (!rc || gd_maybe(rc)) {
        const int ans = rc;
        const uint64_t t0 = timer_us_gettime64();
        for (;;) {
            uint32_t i = 0;
            while (i < 8 && end[i] == m + i * 0x01000193u) i++;
            if (i < 8) { rc = GD_OK; break; }
            const uint64_t dt = timer_us_gettime64() - t0;
            if (dt > 2000 && (dt > 200000 || !(GD_REG(GD_DMA_ST) & 1u))) { if (!rc) rc = GD_SHORT; break; }
            if (dt > 2000) thd_sleep(1);
        }
        if (!rc && ans == GD_LOST) gd_st.lost++;     /* counted, not repeated */
        else if (!rc && ans) gd_st.failed++;
    }
    if (rc == GD_SHORT || gd_maybe(rc)) { sem_wait(&_g1_ata_sem); gd_dma_off(); sem_signal(&_g1_ata_sem); }
    return rc;
}
static void gd_count(int rc, uint32_t lba) {
    switch (rc) {
        case GD_FAILED: gd_st.failed++; break;
        case GD_LOST: gd_st.lost++; break;
        case GD_SHORT: gd_st.shrt++; break;
        case GD_TIMEOUT: gd_st.tmo++; break;
        default: gd_st.nosend++;
    }
    gd_st.err1 = gd_cs.err1; gd_st.err2 = gd_cs.err2; gd_st.lba = lba;
}
/* The read, repeated until it is good: tries k .. end - 1, a pause after each that grows. GD_TRIES from 0: given up after about 30 s (a drive that
 * starts up answers its errors at once). One try alone (end = k + 1): the caller pauses itself, others read meanwhile. The drive is started
 * again after a change of disc, "not ready" and a command without an end, and from the third failure on (one try alone: at the third only).
 * 0, or the last failure. */
#define GD_TRIES 9
#define GD_GIVE_UP 30000u                    /* ms; not before the fourth failure */
static int gd_read_sure(uint32_t lba, uint32_t n, void *buf, int dma, void (*note)(int rc, int k, uint32_t lba, uint32_t n), int k, int end) {
    static const uint16_t pause[GD_TRIES - 1] = { 0, 100, 300, 1000, 2000, 4000, 8000, 15000 };   /* ms, the drive's start included */
    const int alone = end == k + 1;
    const uint64_t t0 = timer_ms_gettime64();
    for (;; k++) {
        const int rc = gd_read(lba + 150, n, buf, dma);      /* FAD = LBA + 150 */
        if (!rc) return 0;
        const uint64_t t = timer_ms_gettime64();
        const int e = gd_cs.err1, last = k + 1 >= end || (k >= 3 && t - t0 >= GD_GIVE_UP);
        gd_count(rc, lba);
        if (note) note(rc, k + 1, lba, n);
        if (last && !alone) return rc;
        if (rc <= GD_TIMEOUT || (rc == GD_FAILED && (e == 2 || e == 6)) || k == 2 || (k > 2 && !alone)) gd_reinit();
        if (last) return rc;
        const uint64_t dt = timer_ms_gettime64() - t;
        if (dt < pause[k]) thd_sleep((unsigned)(pause[k] - dt));
    }
}
