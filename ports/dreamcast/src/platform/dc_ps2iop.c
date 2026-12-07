#include <string.h>
/* PS2 IOP boot / SIF services -> Dreamcast.
 *
 * The PS2 runs disc, sound, pad and memory-card drivers on a second CPU (IOP) that the EE reaches over SIF
 * RPC. The Dreamcast has no IOP: those services are provided natively (GD-ROM via dc_disc/ADXF, AICA audio,
 * Maple pad, VMU) and replaced at the EE-side library entry points the game calls. The boot sequence the game
 * runs (original func_004FE580: InitRpc, CdInit, RebootIop(IOPRP310.IMG), SyncIop, InitIopHeap,
 * LoadFileInit, CdMmode(DVD), FsReset, LoadModule x7) therefore has nothing to do here: each entry point
 * reports success with the value the game's loops test for. Mapped in src/game/sdk_map.txt. */
#include <stdio.h>
#include <stdint.h>

/* sceSifInitRpc 0x65B9A8 calls sceSifInitCmd 0x65B248, which (besides SIF DMA setup, not needed on DC) initialises
 * the SIF command data block at 0x8A5C58. The EE command-handler API (sceSifAddCmdHandler 0x65B530, retained)
 * writes into its tables, so the same data init is mirrored here (values from the original disassembly):
 * +0 send buffer (uncached 0x8A5B80), +4 receive buffer (uncached 0x8A5C00), +8 0, +0xC system handler table
 * 0x8A5C80 (32 x 12 bytes), +0x10 32, +0x14/+0x18 user table/size (set by sceSifSetCmdBuffer), +0x1C sreg array
 * 0x8A5E00 (32 words); init flag 0x77BF78 = 1. User handlers registered before any SetCmdBuffer index a null table
 * on PS2 too (low kernel memory, harmless there): on DC they go to a private 32-entry table instead of address 0. */
static uint32_t dc_sif_usr_handlers[32 * 3];
void dc_sceSifInitRpc(int mode) {
    (void)mode;
    volatile uint32_t *cd = (volatile uint32_t *)0x008A5C58u;
    if (*(volatile uint32_t *)0x0077BF78u) return;
    *(volatile uint32_t *)0x0077BF78u = 1;
    cd[0] = 0x208A5B80u; cd[1] = 0x208A5C00u; cd[2] = 0; cd[3] = 0x008A5C80u; cd[4] = 32;
    cd[5] = (uint32_t)(uintptr_t)dc_sif_usr_handlers; cd[6] = 32; cd[7] = 0x008A5E00u;
    memset((void *)0x008A5C80u, 0, 32 * 12); memset((void *)0x008A5E00u, 0, 32 * 4);
}
int dc_sceCdInit(int mode) { (void)mode; return 1; }                 /* 1 = success */
int dc_sceSifRebootIop(const char *img) { printf("iop: reboot %s (no IOP on DC: services are native)\n", img); return 1; }
int dc_sceSifSyncIop(void) { return 1; }                             /* 1 = IOP reboot finished */
int dc_sceSifInitIopHeap(void) { return 0; }
int dc_sceSifLoadFileInit(void) { return 0; }
int dc_sceCdMmode(int media) { (void)media; return 1; }
int dc_sceFsReset(void) { return 0; }
/* Module ids are >= 0 on success. The replaced module's EE-side client library is mapped separately. */
int dc_sceSifLoadModule(const char *path, int arglen, const char *args) {
    static int next_id = 1;
    (void)arglen; (void)args;
    printf("iop: module %s -> native DC service\n", path);
    return next_id++;
}

/* SDK kputs (0x659750): debug TTY output through DECI2 (Deci2Call 0x10, param = &str). On DC the text goes
 * to the serial console (dcload / emulator log), same content as the PS2 dev TTY. */
int dc_kputs(const char *s) { fputs(s, stdout); return 0; }
