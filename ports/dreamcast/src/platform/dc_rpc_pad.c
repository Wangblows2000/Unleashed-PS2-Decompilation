/* Native IOP padman replacement (RPC 0x80000100 / 0x80000101) on Maple. The original EE libpad
 * (scePadInit 0x66DC58 ... ) is retained; this file does what padman + the IOP DMA did.
 *
 * Contract, verified from the SLUS disassembly (region 0x66D000-0x66F200; ps2sdk names in brackets).
 * All calls: client 0x8AD640 (rpc 0x80000100), fno 1, send == recv == 0x8AD880 (128 B), command word at +0.
 *   0x10 init            reply +0x0C=1             0x0F end            reply +0x0C=1
 *   0x12 mod version     reply +0x0C (EE needs (v>>8)==4)
 *   0x01 port open       +4 port +8 slot +0x10 pad buf (64B aligned, 2 frames x 128B); reply +0x0C result,
 *                        +0x14 IOP-side address (opaque to EE: only used as DMA dest for act data)
 *   0x0E port close      +4 port +8 slot; reply +0x0C
 *   0x06 set main mode   +0xC mode (0 digital, 1 analog) +0x10 lock; reply +0x14 (1 = accepted, EE then sets req=BUSY)
 *   0x08 set act align   +0xC..0x11 six bytes; reply +0x14        0x0A set button info +0xC mask; reply +0x10
 *   0x0B set vref param  reply +0x1C                               0x0C port max reply +0x0C
 *   0x0D slot max (port at +4) reply +0x0C                         0x14 unknown (port at +4; reply +8) see below
 * Actuator data (scePadSetActDirect) is NOT an RPC: the EE fills a 32 B buffer at 0x8AD780+port*0x80+slot*0x20
 * ({u32 counter, u32 type=1, u32 len=6, u8 data[6]}) and sceSifSetDma's it to the IOP; SetDma delivers nothing
 * here, so the tick polls that buffer's counter instead.
 *
 * Pad frame (128 B, two per port; reader picks the one with the larger u32 at +0x58, scePadRead copies +0x60 bytes
 * from +0): 0x00 data[32] (ok=0, id byte, btns u16 active-low, rjoy_h rjoy_v ljoy_h ljoy_v, 12 pressure bytes)
 * 0x30 act info 4x{func,sub1,sub2,size...} 0x40 comb info 0x50 u16 modeTable[4] 0x58 frame counter 0x60 length
 * 0x64 modeConfig (>=2 = config capable) 0x65 current id byte 0x66 flags (>=2, bit1 = pressure capable) 0x68 nModes
 * 0x69 curOffs 0x6A nActs 0x6B nCombs 0x70 state 0x71 reqState 0x72 info-valid 0x79 u32 button mask (unaligned LE).
 * A frame goes into the OLDER one, counter last (PS2 padman did the same by DMA): at each vblank, in steady play at the read (tick). */
#include <kos.h>
#include "dc_stackguard.h"   /* dc_thd_create: guarded pad thread stack */
#include <string.h>
#include <stdio.h>
#include "dc_sifrpc.h"
#include "dc_padlatch.h"

#define RPC_PAD0 0x80000100u
#define RPC_PAD1 0x80000101u
#define NPORT 2
#define MODVER 0x0403u          /* EE rejects anything whose (version >> 8) != 4 */
/* EE-side act DMA source (slot 0): the game's scePadSetActDirect buffer 0x8AD780 (PS2 address, psmem-mapped).
 * A variable only so the pad test ELF (tests/input/padtest.c, no psmem) can point it at its own memory. */
uint32_t dc_rpc_pad_act_base = 0x008AD780u;
#define ACT_BUF(p) (dc_rpc_pad_act_base + (uint32_t)(p) * 0x80u)

/* libpad states / request states */
enum { ST_DISC = 0, ST_FINDPAD = 1, ST_FINDCTP1 = 2, ST_STABLE = 6 };
enum { RQ_COMPLETE = 0, RQ_BUSY = 2 };

/* DC -> PS2 button map (the one table). A->Cross B->Circle X->Square Y->Triangle Start->Start D-pad->D-pad.
 * DC has no L2/R2/Select/L3/R3 or right stick: Z->Select, C->L2, D->R2 (buttons of the arcade stick / full
 * controller; a stock pad never sets them), L3/R3 unmapped, right stick centred. That loses nothing a player needs
 * (audit, docs/INPUT_TEST.md "Select/L2/R2"): the game's CPadAttach tables never map L2/R2/R3, and Select (and the
 * raw R3) is read only by debug code (world.nut DebugMode/DebugPad, CSonicTestCamera, ModeSonicMotionViewer, the
 * port-2 heap viewer). So no chord or trigger-depth synthesis on the stock pad: input timing stays 1:1.
 * Triggers become L1/R1: digital with hysteresis (dc_padtrig: on from 0x40, off below 0x30), and pressure
 * follows the DualShock 2 rule that a released button reads 0 (1..255 over the travel from 0x40 while pressed), so the
 * digital bit and the pressure byte never disagree. ps2 = bit in the active-low u16;
 * pidx = pressure byte in data[] (0 = none). */
static const struct { uint32_t dc; uint16_t ps2; uint8_t pidx; } bmap[] = {
    { CONT_A,          0x4000, 14 },   /* Cross */
    { CONT_B,          0x2000, 13 },   /* Circle */
    { CONT_X,          0x8000, 15 },   /* Square */
    { CONT_Y,          0x1000, 12 },   /* Triangle */
    { CONT_START,      0x0008, 0  },   /* Start */
    { CONT_DPAD_UP,    0x0010, 10 },
    { CONT_DPAD_RIGHT, 0x0020, 8  },
    { CONT_DPAD_DOWN,  0x0040, 11 },
    { CONT_DPAD_LEFT,  0x0080, 9  },
    { CONT_Z,          0x0001, 0  },   /* Select */
    { CONT_C,          0x0100, 18 },   /* L2 */
    { CONT_D,          0x0200, 19 },   /* R2 */
};
#define L1_BIT 0x0400
#define R1_BIT 0x0800

typedef struct {
    uint32_t buf;            /* EE pad buffer (0 = closed) */
    uint32_t cnt;            /* frame counter */
    int age;                 /* ticks since connect */
    int req_ticks;           /* ticks until busy request completes */
    int analog, press;       /* main mode / pressure mode */
    uint8_t align[6];
    uint32_t act_ctr;        /* last act DMA counter seen */
    uint8_t rumble;          /* intensity the vibration pack is running at (0-7) */
    uint8_t rumble_want;     /* intensity the game asked for; sent when the Maple frame is free */
    int connected;
    dc_padlatch_t latch;     /* buttons moved since the game's last read */
    uint16_t trig;           /* L1 / R1 held by the triggers at the last sample (hysteresis) */
} pad_t;
static pad_t pad[NPORT];
static mutex_t lock = MUTEX_INITIALIZER;
static semaphore_t vsem;

static maple_device_t *cont_dev(int p) {
    maple_device_t *d = maple_enum_dev(p, 0);
    return d && (d->info.functions & MAPLE_FUNC_CONTROLLER) ? d : NULL;
}

#ifdef DC_BENCH
extern int dc_bench_pad(cont_state_t *st);
#endif
/* pressed PS2 buttons of a Maple state, the next sample of pad q */
static uint16_t pressed_of(pad_t *q, const cont_state_t *st) {
    uint16_t b = 0, t = 0;
    for (unsigned i = 0; i < sizeof bmap / sizeof bmap[0]; i++) if (st->buttons & bmap[i].dc) b |= bmap[i].ps2;
    if (dc_padtrig(q->trig & L1_BIT, (uint8_t)st->ltrig)) t |= L1_BIT;
    if (dc_padtrig(q->trig & R1_BIT, (uint8_t)st->rtrig)) t |= R1_BIT;
    q->trig = t;
    return b | t;
}
/* Build a 128 B frame image for pad p from the Maple state and write it to the older EE frame. */
static void write_frame(int p) {
    pad_t *q = &pad[p];
    uint32_t img[32];
    uint8_t *f = (uint8_t *)img;
    maple_device_t *d = cont_dev(p);
    cont_state_t *st = d ? (cont_state_t *)maple_dev_status(d) : NULL;
    int state, stable;
#ifdef DC_BENCH
    cont_state_t scripted;
    if (p == 0 && dc_bench_pad(&scripted)) st = &scripted;
#endif

    q->connected = st != NULL;
    if (!st) { q->age = 0; q->req_ticks = 0; q->rumble = q->rumble_want = 0; }
    else if (q->age < 1000) q->age++;
    state = !st ? ST_DISC : q->age <= 2 ? ST_FINDPAD : q->age <= 4 ? ST_FINDCTP1 : ST_STABLE;
    stable = state == ST_STABLE;

    memset(f, 0, 128);
    memset(f, 0xFF, 32);
    if (stable) {
        uint16_t btn;
        uint8_t id = q->analog ? (q->press ? 0x79 : 0x73) : 0x41;
        uint8_t lt = (uint8_t)st->ltrig, rt = (uint8_t)st->rtrig;
        uint32_t len = ((id & 0xF) * 2u) + 2u;
        f[0] = 0; f[1] = id;
        if (id == 0x79) memset(f + 8, 0, 12);
        {   /* the latch is fed by the vblank interrupt (vbl); a scripted pad only exists here */
            const int irq = irq_disable();
#ifdef DC_BENCH
            if (st == &scripted) dc_padlatch_tick(&q->latch, pressed_of(q, st));
#endif
            btn = (uint16_t)~dc_padlatch_out(&q->latch);
            irq_restore(irq);
        }
        f[2] = (uint8_t)btn; f[3] = (uint8_t)(btn >> 8);
        if (id != 0x41) {
            f[4] = f[5] = 0x80;                        /* right stick: none on DC */
            f[6] = (uint8_t)(st->joyx + 128);
            f[7] = (uint8_t)(st->joyy + 128);
        }
        if (id == 0x79) {   /* pressures agree with the reported bits; a trigger let go again before the read: full */
            for (unsigned i = 0; i < sizeof bmap / sizeof bmap[0]; i++)
                if (bmap[i].pidx && !(btn & bmap[i].ps2)) f[bmap[i].pidx] = 0xFF;
            if (!(btn & L1_BIT)) f[16] = lt >= PL_TRIG_OFF ? dc_padtrig_press(lt) : 0xFF;
            if (!(btn & R1_BIT)) f[17] = rt >= PL_TRIG_OFF ? dc_padtrig_press(rt) : 0xFF;
        }
        *(uint32_t *)(f + 0x60) = len;
        f[0x64] = 2; f[0x65] = id; f[0x66] = 2;
        f[0x68] = 2; f[0x69] = q->analog ? 1 : 0; f[0x6A] = 2; f[0x6B] = 0;
        /* DualShock 2 actuator query (cmd 0x46) results: motor 0 small (on/off), motor 1 large (0-255) */
        { static const uint8_t act[8] = { 1, 2, 0, 0x0A, 1, 1, 1, 0x14 }; memcpy(f + 0x30, act, 8); }
        *(uint16_t *)(f + 0x50) = 4; *(uint16_t *)(f + 0x52) = 7;   /* modes: digital, analog */
        f[0x72] = 1;
        f[0x79] = 0xFF; f[0x7A] = 0x0F;                /* pressure-capable buttons: 12 */
    }
    f[0x70] = (uint8_t)state;
    f[0x71] = q->req_ticks > 0 ? RQ_BUSY : RQ_COMPLETE;

    /* older frame = the one the reader does not pick (it picks f1 iff cnt0 < cnt1) */
    volatile uint32_t *f0 = (volatile uint32_t *)(uintptr_t)q->buf;
    int older = (f0[0x58 / 4] < f0[0x80 / 4 + 0x58 / 4]) ? 0 : 1;
    volatile uint32_t *dst = f0 + older * 32;
    for (int i = 0; i < 32; i++) if (i != 0x58 / 4) dst[i] = img[i];
    arch_dcache_wback_range((uintptr_t)dst, 128);
    dst[0x58 / 4] = ++q->cnt;
    arch_dcache_wback_range((uintptr_t)dst, 128);
    if (q->req_ticks > 0) q->req_ticks--;
}

/* the game's scePadRead got these pressed buttons (dc_padread.c) */
void dc_rpc_pad_seen(uint32_t port, uint16_t pressed) {
    if (port >= NPORT) return;
    const int irq = irq_disable();
    dc_padlatch_read(&pad[port].latch, pressed);
    irq_restore(irq);
}

/* The game's vibration setting (options row, settings +3; the options screen and the three rumble starts read it): 0 off, 1 on. Discs up to
 * 28 Dec 2026 kept a frame skip value in that byte, so a save can hold 2..16: the options screen shows ON for it, the rumble wants 1. */
uint32_t __wrap_func_0047DB40(uint32_t settings) { return *(volatile int8_t *)(uintptr_t)(settings + 3) != 0; }

/* Actuators: align[i] picks the motor for data byte i (0 small, 1 large, 0xFF none). Small -> max power. */
static void apply_rumble(int p, const uint8_t *data) {
    pad_t *q = &pad[p];
    int small = 0, large = 0, lvl;
    for (int i = 0; i < 6; i++) {
        if (q->align[i] == 0 && data[i]) small = 1;
        else if (q->align[i] == 1 && data[i] > large) large = data[i];
    }
    lvl = small ? 7 : (large + 31) >> 5;
    q->rumble_want = (uint8_t)(lvl > 7 ? 7 : lvl);
}

/* Bring the vibration pack (either expansion slot of the controller) to rumble_want. purupuru_rumble only
 * try-locks the device's Maple frame and returns MAPLE_EAGAIN when it is busy, so the state is recorded only
 * once the command is queued and retried at the next vblank otherwise (a dropped stop would leave the motor on). */
static void rumble_sync(int p) {
    pad_t *q = &pad[p];
    maple_device_t *pp = NULL;
    purupuru_effect_t e;
    int rc;
    if (q->rumble_want == q->rumble) return;
    for (int u = 1; u <= 2 && !pp; u++) {
        pp = maple_enum_dev(p, u);
        if (pp && !(pp->info.functions & MAPLE_FUNC_PURUPURU)) pp = NULL;
    }
    if (!pp) { q->rumble = q->rumble_want = 0; return; }   /* no pack (or pulled): nothing runs */
    if (!q->rumble_want) rc = purupuru_rumble_raw(pp, 0);   /* all-zero condition = stop */
    else {
        e.raw = 0;
        e.cont = 1; e.motor = 1; e.fpow = q->rumble_want; e.freq = 20; e.inc = 0;
        rc = purupuru_rumble(pp, &e);
    }
    if (rc == MAPLE_EOK) q->rumble = q->rumble_want;
}

#ifdef DC_BENCH
extern void dc_bench_tick(void);   /* BENCH=1: scripted input (dc_bench.c) */
#endif
/* Between two reads of the game nobody looks at the frames, so in steady play (every open port stable or empty, no request pending, the
 * motor as asked) the frame is written by the read itself, just before it looks (dc_rpc_pad_fresh, from dc_padread.c), and the vblank
 * does not wake the thread: 2 thread switches and a frame less for every vblank but one of an update, and the sticks are as new as they can be. The
 * thread writes at every vblank as before while anything is in progress and when the game has not read for READ_GAP vblanks. */
#define READ_GAP 6u     /* an update of 100 ms */
static volatile uint8_t steady, unread, owed;   /* see above; vblanks since the last read, since the last tick (both stop at 255) */
static void tick(void) {
    int calm = 1;
#ifdef DC_BENCH
    dc_bench_tick();
    calm = 0;                               /* scripted input: one step a vblank */
#endif
    mutex_lock(&lock);
    owed = 0;
    steady = 1;                             /* a motor command from here on clears it again (dc_rpc_pad_act) */
    for (int p = 0; p < NPORT; p++) {
        pad_t *q = &pad[p];
        const volatile uint32_t *ab = (const volatile uint32_t *)(uintptr_t)ACT_BUF(p);
        rumble_sync(p);                     /* also stops a motor left running by a port close / end */
        if (!q->buf) continue;
        if (ab[0] != q->act_ctr) {          /* new scePadSetActDirect transfer */
            uint8_t data[6];
            q->act_ctr = ab[0];
            if (ab[1] == 1 && ab[2] == 6) {
                for (int i = 0; i < 6; i++) data[i] = ((const volatile uint8_t *)ab)[0xC + i];
                apply_rumble(p, data);
                rumble_sync(p);
            }
        }
        write_frame(p);
        if (q->req_ticks > 0 || (q->connected && q->age <= 4) || q->rumble != q->rumble_want) calm = 0;
    }
    if (!calm) steady = 0;
    mutex_unlock(&lock);
}
/* a SIF transfer starts at src: when it is a pad's actuator buffer, the thread looks at the next vblank, as it does while anything is in progress */
void dc_rpc_pad_act(uint32_t src) {
    if (((src & 0x0FFFFFFFu) - ACT_BUF(0)) < 0x80u * NPORT) steady = 0;
}
/* the game is about to read a pad (its own thread) */
void dc_rpc_pad_fresh(void) {
    unread = 0;
    if (steady && owed) tick();
}

static void *pad_thread(void *a) {
    (void)a;
    for (;;) { sem_wait(&vsem); tick(); }
    return NULL;
}
/* The buttons are sampled here, not in the thread: it runs up to some fields late, when the next Maple reply has already
 * replaced a short tap. The driver's status is the reply to the last vblank's request: each one is seen once. */
static void vbl(uint32_t code, void *data) {
    (void)code; (void)data;
#ifndef DC_BENCH
    for (int p = 0; p < NPORT; p++) {
        maple_device_t *d = cont_dev(p);
        const cont_state_t *st = d ? (const cont_state_t *)maple_dev_status(d) : NULL;
        if (st) dc_padlatch_tick(&pad[p].latch, pressed_of(&pad[p], st));
        else { memset(&pad[p].latch, 0, sizeof pad[p].latch); pad[p].trig = 0; }
    }
#endif
    if (owed < 255) owed++;
    if (unread < 255) unread++;
    if (!steady || unread > READ_GAP) sem_signal(&vsem);
}

#define W(o) (*(volatile uint32_t *)((uint8_t *)send + (o)))
static void pad_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    uint32_t cmd = W(0), port = W(4), slot = W(8);
    int ok = port < NPORT && slot == 0;
    (void)ssize; (void)recv; (void)rsize;
    if (fno != 1) { printf("pad: unexpected fno %u\n", (unsigned)fno); return; }
    mutex_lock(&lock);
    steady = 0;
    switch (cmd) {
    case 0x10:                                   /* init: EE clears its port table */
    case 0x0F:                                   /* end */
        for (int p = 0; p < NPORT; p++) { uint8_t r = pad[p].rumble; memset(&pad[p], 0, sizeof pad[p]); pad[p].rumble = r; }
        W(0xC) = 1; break;
    case 0x12: W(0xC) = MODVER; break;
    case 0x01: {                                 /* port open */
        uint32_t buf = W(0x10);
        if (!ok || !buf || (buf & 0x3F)) { W(0xC) = 0; break; }
        { uint8_t r = pad[port].rumble; memset(&pad[port], 0, sizeof pad[port]); pad[port].rumble = r; }
        memset(pad[port].align, 0xFF, 6);
        pad[port].buf = buf;
        pad[port].act_ctr = *(volatile uint32_t *)(uintptr_t)ACT_BUF(port);
        W(0x14) = 0x00180000u + port * 0x100u;   /* opaque IOP address */
        W(0xC) = 1;
        break;
    }
    case 0x0E:                                   /* port close */
        if (ok && pad[port].buf) { pad[port].buf = 0; pad[port].rumble_want = 0; W(0xC) = 1; } else W(0xC) = 0;
        break;
    case 0x06: {                                 /* set main mode */
        uint32_t mode = W(0xC);
        int acc = ok && pad[port].buf && pad[port].connected && mode < 2;
        if (acc) { pad[port].analog = mode == 1; if (!pad[port].analog) pad[port].press = 0; pad[port].req_ticks = 2; }
        W(0x14) = acc;
        break;
    }
    case 0x08: {                                 /* set actuator alignment */
        int acc = ok && pad[port].buf && pad[port].connected;
        if (acc) { for (int i = 0; i < 6; i++) pad[port].align[i] = ((volatile uint8_t *)send)[0xC + i]; pad[port].req_ticks = 2; }
        W(0x14) = acc;
        break;
    }
    case 0x0A: {                                 /* set button info: nonzero mask = pressure mode (analog only) */
        uint32_t mask = W(0xC);
        int acc = ok && pad[port].buf && pad[port].connected;
        if (acc) { pad[port].press = mask != 0 && pad[port].analog; pad[port].req_ticks = 2; }
        W(0x10) = acc;
        break;
    }
    case 0x0B: {                                 /* set vref param: no effect on DC */
        int acc = ok && pad[port].buf && pad[port].connected;
        if (acc) pad[port].req_ticks = 2;
        W(0x1C) = acc;
        break;
    }
    case 0x0C: W(0xC) = NPORT; break;
    case 0x0D: W(0xC) = port < NPORT ? 1 : 0; break;
    case 0x14: {   /* unknown (no game caller seen): reports whether a controller is on the port */
        static int told;
        if (!told) { told = 1; printf("pad: cmd 0x14 port %u (semantics unverified)\n", (unsigned)port); }
        W(8) = port < NPORT && cont_dev((int)port) ? 1 : 0;
        break;
    }
    default:
        printf("pad: unhandled cmd 0x%x\n", (unsigned)cmd);
        break;
    }
    mutex_unlock(&lock);
}

static void pad_rpc1(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    (void)fno; (void)send; (void)ssize; (void)recv; (void)rsize;   /* bound by scePadInit, never called */
}

void dc_rpc_pad_init(void) {
    sem_init(&vsem, 0);
    dc_sifrpc_register(RPC_PAD0, pad_rpc, "padman");
    dc_sifrpc_register(RPC_PAD1, pad_rpc1, "padman2");
    {   /* vblank tick: rumble sync + one frame per open port into the EE buffer (a page fault there runs the pager here,
         * ~3 KiB): 8 KiB (g57 stk: hw 660 B) instead of the KOS default 32 KiB, canary-guarded (docs/MEMORY_FIT.md 21,
         * i14, i23) */
        static const kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = PRIO_DEFAULT, .label = "pad" };
        dc_thd_create(&at, pad_thread, NULL);
    }
    vblank_handler_add(vbl, NULL);
}
