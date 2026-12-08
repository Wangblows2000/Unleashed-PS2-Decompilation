/* Pad path test: src/platform/dc_rpc_pad.c (native padman on Maple) driven exactly like the game's retained EE libpad
 * does it (RPC 0x80000100 commands, 2-frame pad buffer read by the newer frame counter, scePadSetActDirect actuator
 * buffer), with the controller input coming from the scripted frontend (tools/input) through flycast's Maple bus.
 * It prints every change of the frame the game would read; tests/input/padtest.pad waits for the expected lines
 * (DualShock 2 semantics) and runs the phases:
 *   1 analog + pressure (id 0x79)  2 analog (0x73)  3 digital (0x41)  4 vibration (scePadSetActDirect patterns)
 *   5 second port without a controller.
 * Phase change: Start with both triggers past the L1/R1 threshold (rising edge; a stock controller has no Z/C/D, so
 * Select/L2/R2 cannot be used). Serial lines "PADTEST: ...". */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "../../src/platform/dc_sifrpc.h"

extern uint32_t dc_rpc_pad_act_base;

static dc_rpc_fn *padman;
void dc_sifrpc_register(uint32_t id, dc_rpc_fn *fn, const char *name) { (void)name; if (id == 0x80000100u) padman = fn; }

static uint32_t cmd[32] __attribute__((aligned(64)));
static uint8_t padbuf[2][256] __attribute__((aligned(64)));
static uint8_t actbuf[2 * 0x80] __attribute__((aligned(32)));

static uint32_t rpc(uint32_t c, uint32_t port, uint32_t w0c, uint32_t w10, int reply) {
    memset(cmd, 0, sizeof cmd);
    cmd[0] = c; cmd[1] = port; cmd[2] = 0; cmd[3] = w0c; cmd[4] = w10;
    padman(1, cmd, 128, cmd, 128);
    return cmd[reply / 4];
}
/* scePadRead: the newer of the two frames (libpad picks frame 1 iff cnt0 < cnt1) */
static const uint8_t *frame(int port) {
    const volatile uint32_t *f = (const volatile uint32_t *)padbuf[port];
    return padbuf[port] + (f[0x58 / 4] < f[0x80 / 4 + 0x58 / 4] ? 128 : 0);
}
static const char *names[16] = { "SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT",
                                 "L2", "R2", "L1", "R1", "TRIANGLE", "CIRCLE", "CROSS", "SQUARE" };
static void print_frame(int ph, const uint8_t *f) {
    char down[160] = "", p[64] = "";
    uint16_t btn = (uint16_t)(f[2] | f[3] << 8);
    for (int b = 0; b < 16; b++) if (!(btn & (1u << b))) { if (*down) strcat(down, "+"); strcat(down, names[b]); }
    for (int k = 0, o = 0; k < 12; k++) o += sprintf(p + o, k ? ".%02x" : "%02x", f[8 + k]);
    printf("PADTEST: ph=%d st=%d id=%02x btn=%04x down=%s l=%02x,%02x r=%02x,%02x p=%s req=%d\n", ph, f[0x70], f[1], btn,
           *down ? down : "none", f[6], f[7], f[4], f[5], f[1] == 0x79 ? p : "-", f[0x71]);
}
static void vbl_wait(int n) { while (n-- > 0) vid_waitvbl(); }
/* request + wait for req state busy -> complete (padman reports BUSY for 2 ticks after an accepted request) */
static void request(const char *what, uint32_t c, uint32_t w0c, uint32_t w10, int reply) {
    uint32_t acc = rpc(c, 0, w0c, w10, reply);
    int busy = 0, n;
    for (n = 0; n < 30; n++) { vid_waitvbl(); vid_waitvbl(); if (frame(0)[0x71] == 2) busy++; else if (busy || n > 3) break; }
    printf("PADTEST: request %s accepted %u busy_vbl %d final_req %d\n", what, (unsigned)acc, busy, frame(0)[0x71]);
}
static void set_phase(int ph) {
    static const uint8_t align[6] = { 0, 1, 0xFF, 0xFF, 0xFF, 0xFF };
    if (ph == 1 || ph == 4) { request("analog", 0x06, 1, 3, 0x14); request("pressure", 0x0A, 0x3FFFF, 0, 0x10); }
    if (ph == 2) request("no-pressure", 0x0A, 0, 0, 0x10);
    if (ph == 3) request("digital", 0x06, 0, 3, 0x14);
    if (ph == 4) {
        memset(cmd, 0, sizeof cmd); cmd[0] = 0x08; memcpy((uint8_t *)cmd + 0xC, align, 6);
        padman(1, cmd, 128, cmd, 128);
        printf("PADTEST: act align accepted %u\n", (unsigned)cmd[5]);
    }
    vbl_wait(4);
    printf("PADTEST: phase %d id=%02x\n", ph, frame(0)[1]);
}
/* scePadSetActDirect: {u32 counter, u32 type 1, u32 len 6, u8 data[6]} then the EE's SetDma (polled by padman) */
static void act(int port, uint8_t small, uint8_t large) {
    uint32_t *a = (uint32_t *)(actbuf + port * 0x80);
    uint8_t *d = (uint8_t *)a + 0xC;
    memset(d, 0, 6); d[0] = small; d[1] = large;
    a[1] = 1; a[2] = 6;
    a[0]++;
}

int main(void) {
    static const uint8_t pat[5][2] = { { 1, 0 }, { 0, 0x80 }, { 0, 0x20 }, { 0, 0xFF }, { 0, 0 } };
    uint8_t last[0x80];
    int ph = 1, prev_combo = 1, prev_cross = 1, k = 0, wait = 0;
    maple_device_t *d;
    thd_sleep(300);                                   /* Maple enumeration */
    for (int p = 0; p < 4; p++) for (int u = 0; u < 3; u++)
        if ((d = maple_enum_dev(p, u))) {
            char nm[31]; int n = 30;
            memcpy(nm, d->info.product_name, 30); nm[30] = 0;
            while (n > 0 && (nm[n - 1] == ' ' || !nm[n - 1])) nm[--n] = 0;
            printf("PADTEST: maple %c%d %s funcs %08lx\n", 'A' + p, u, nm, (unsigned long)d->info.functions);
        }
    dc_rpc_pad_act_base = (uint32_t)(uintptr_t)actbuf;
    dc_rpc_pad_init();
    if (!padman) { printf("PADTEST: FAIL no padman\nPADTEST: exit\n"); return 1; }
    rpc(0x10, 0, 0, 0, 0xC);
    printf("PADTEST: version %04x ports %u slots %u\n", (unsigned)rpc(0x12, 0, 0, 0, 0xC), (unsigned)rpc(0x0C, 0, 0, 0, 0xC), (unsigned)rpc(0x0D, 0, 0, 0, 0xC));
    printf("PADTEST: open port0 %u\n", (unsigned)rpc(0x01, 0, 0, (uint32_t)(uintptr_t)padbuf[0], 0xC));
    for (wait = 0; wait < 120 && frame(0)[0x70] != 6; wait++) vid_waitvbl();
    printf("PADTEST: port0 stable after %d vbl (state %d)\n", wait, frame(0)[0x70]);
    set_phase(1);
    memset(last, 0xEE, sizeof last);
    for (;;) {
        const uint8_t *f;
        int combo, cross;
        vid_waitvbl();
        f = frame(0);
        if (memcmp(last, f, 20) || last[0x70] != f[0x70]) { print_frame(ph, f); memcpy(last, f, sizeof last); }
        combo = !(f[2] & 0x08) && !(f[3] & 0x04) && !(f[3] & 0x08);   /* Start + L1 + R1 (both triggers) */
        cross = !(f[3] & 0x40);
        if (combo && !prev_combo) {
            if (ph == 4) { act(0, 0, 0); vbl_wait(10); }   /* leave no motor running */
            if (++ph == 5) break;
            set_phase(ph);
            memset(last, 0xEE, sizeof last);
        }
        if (ph == 4 && cross && !prev_cross && k < 5) {
            act(0, pat[k][0], pat[k][1]);
            printf("PADTEST: act %d small=%u large=%u\n", k, pat[k][0], pat[k][1]);
            k++;
        }
        prev_combo = combo; prev_cross = cross;
    }
    printf("PADTEST: open port1 %u\n", (unsigned)rpc(0x01, 1, 0, (uint32_t)(uintptr_t)padbuf[1], 0xC));
    vbl_wait(10);
    printf("PADTEST: port1 st=%d id=%02x btn=%02x%02x\n", frame(1)[0x70], frame(1)[1], frame(1)[3], frame(1)[2]);
    printf("PADTEST: close port0 %u port1 %u\n", (unsigned)rpc(0x0E, 0, 0, 0, 0xC), (unsigned)rpc(0x0E, 1, 0, 0, 0xC));
    printf("PADTEST: done\nPADTEST: exit\n");
    return 0;
}
