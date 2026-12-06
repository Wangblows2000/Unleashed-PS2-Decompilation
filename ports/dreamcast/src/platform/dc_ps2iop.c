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

void dc_sceSifInitRpc(int mode) { (void)mode; }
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
