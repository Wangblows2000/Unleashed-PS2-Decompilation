/* Native servers for the game's sound-related IOP RPC ids (no IOP; EE client libraries stay unchanged).
 * Protocols reverse-engineered from the EE clients in SLUS_218.46:
 *  - 0x80000701  SCE libsd remote (sceSdRemote). Client sceSdRemote 0x66F4E0 / init 0x66F3A0. fno = command id
 *                (0x80x0..0x81Dx, low nibble = core/channel). Reply word 0 = return value (0 = ok / idle).
 *  - 0x534E4446  'SNDF' Sega sound driver. Bind+init 0x6969C0, call wrapper 0x697D88: fno (send, nwords) with
 *                send and recv in the same EE buffer 0x8B4100; the wrapper returns reply word 0 (0 = ok).
 *                The driver mirrors IOP voice state in an EE buffer (0x8B4F00, registered by fno 0x1600) that the
 *                IOP would DMA into; with no IOP it stays zero = "all voices idle".
 *  - 0x53465356  'SFSV' per-frame command batch (bind 0x696A78; call 0x69906C: fno 0x8000, async, send 0xA40 bytes
 *                at 0x8B4280, recv 0x1C0 bytes at 0x8B4CC0, end_func 0x6989F8 with arg = recv). Reply word 0 == 0
 *                lets the callback clear the busy flag (0x8B4C80); reply words 1/2 and the 0x30 flag bytes at +0x10
 *                trigger EE-side callbacks, so all-zero = "no events".
 *  - 0x90000200  CRI DTX (IOP<->EE data transfer; "DTX Ver.1.11", bind in DTX_Init 0x6B9108, id data word at
 *                0x790634). Calls: fno 2 create channel (send 4 words, reply handle, must be non-zero), fno 3
 *                destroy, fno 0x400+op generic ops via 0x6B9270 (op 0 = create: reply handle, must be non-zero).
 * SNDF / SFSV / sdr are served by the AICA SE path (src/aica/: the original SNDFI.IRX driver, AOT-translated, with
 * libsd on the AICA) when it is linked; the weak references below fall back to TEMP-STUBs (accept, reply success,
 * device idle) when it is not. DTX goes to dc_rna.c. */
#include "dc_sifrpc.h"
#include "dc_rna.h"
#include <stdio.h>
#include <string.h>

#define SDR_ID  0x80000701u
#define SNDF_ID 0x534E4446u
#define SFSV_ID 0x53465356u
#define DTX_ID  0x90000200u

extern int dc_sndf_rpc(uint32_t sid, uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) __attribute__((weak));
extern int dc_sdr_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) __attribute__((weak));

#define FAKE_IOP_BASE 0x00100000u   /* SNDF fno 0x100 reply[1]: base of the fake IOP sound heap */

/* Log each distinct (rpc, key) once; tiny table (no large buffers). */
static void once(uint32_t rpc, uint32_t key, const char *what) {
    static struct { uint32_t r, k; } seen[48];
    static int n;
    for (int i = 0; i < n; i++) if (seen[i].r == rpc && seen[i].k == key) return;
    if (n < 48) { seen[n].r = rpc; seen[n].k = key; n++; }
    printf("TEMP-STUB sound rpc %08x %s %04x\n", (unsigned)rpc, what, (unsigned)key);
}

/* Zero the reply (success / idle) up to rsize; clamp to a sane IOP-reply size. */
static void zero_reply(void *recv, uint32_t rsize) {
    if (recv && rsize) memset(recv, 0, rsize > 0x1000 ? 0x1000 : rsize);
}

/* sceSdRemote: every command reports success. rSdVoiceTransStatus (0x80F0) / rSdBlockTransStatus (0x8100) in CHECK
 * mode return 1 = transfer finished (libsd); the client at 0x698B34 loops until it reads 1. Without src/aica the SPU2
 * transfer itself is not performed (TEMP-STUB fallback). */
static void sdr_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    if (dc_sdr_rpc) { dc_sdr_rpc(fno, send, ssize, recv, rsize); return; }
    once(SDR_ID, fno & 0xFFF0u, "fno");
    zero_reply(recv, rsize);
    if (((fno & 0xFFF0u) == 0x80F0u || (fno & 0xFFF0u) == 0x8100u) && recv && rsize >= 4) ((uint32_t *)recv)[0] = 1;
}

/* SNDF: fno high byte = command, low byte = voice index for the 0x700/0x800/0xA00 family. */
static void sndf_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    if (dc_sndf_rpc) { dc_sndf_rpc(SNDF_ID, fno, send, ssize, recv, rsize); return; }
    once(SNDF_ID, fno & 0xFF00u, "fno");
    zero_reply(recv, rsize);
    if (fno == 0x100 && rsize >= 8)   /* init: reply[1] = IOP base address the EE adds buffer sizes to */
        ((uint32_t *)recv)[1] = FAKE_IOP_BASE;
}

static void sfsv_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    if (dc_sndf_rpc) { dc_sndf_rpc(SFSV_ID, fno, send, ssize, recv, rsize); return; }
    once(SFSV_ID, fno, "fno");
    zero_reply(recv, rsize);
}

/* DTX: handles are opaque non-zero tokens the EE echoes back in later ops. */
static void dtx_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    static uint32_t next_handle = 1;
    if (dc_rna_rpc(fno, (const uint32_t *)send, ssize, (uint32_t *)recv, rsize)) return;   /* native (dc_rna.c) */
    once(DTX_ID, fno, "fno");
    zero_reply(recv, rsize);
    /* creates that reply a handle the EE checks / stores: channel (2), op 0 (create), ops 0x20-0x22 = SJUNI/SJRMT
     * remote stream joint create (callers 0x6C3EF0/0x6C3F44/0x6C3F98 store reply[0] as the remote SJ handle) */
    if ((fno == 2 || fno == 0x400 || (fno >= 0x420 && fno <= 0x422)) && rsize >= 4) {
        ((uint32_t *)recv)[0] = next_handle++;
        if (!next_handle) next_handle = 1;
    }
}

void dc_rpc_sound_init(void) {
    dc_sifrpc_register(SDR_ID, sdr_rpc, "sdr");
    dc_sifrpc_register(SNDF_ID, sndf_rpc, "SNDF");
    dc_sifrpc_register(SFSV_ID, sfsv_rpc, "SFSV");
    dc_sifrpc_register(DTX_ID, dtx_rpc, "DTX");
}
