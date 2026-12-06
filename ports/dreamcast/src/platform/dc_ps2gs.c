/* PS2 graphics-path / DMA hardware setup -> Dreamcast.
 *
 * These SDK entry points only program PS2 hardware state (VIF/VU1/GIF reset, DMAC enable). The DC renderer
 * (PowerVR2) and its DMA have no equivalent persistent state for them to set, so they are no-ops; the PVR is
 * initialised by dc_platform_init. Drawing itself (GS packets) is replaced at the game's render entry points.
 * Mapped in src/game/sdk_map.txt. */
void dc_sceGsResetPath(void) {}
void dc_sceDmaReset(int mode) { (void)mode; }

/* sceGsResetGraph(mode, inter, omode, ffmd) (0x671C70). Keeps the original's bookkeeping in sceGsGParam
 * (0x77F440, returned by sceGsGetGParam 0x671E00): h@0 interlace, h@2 omode, h@4 ffmode (!=0), h@6 GS revision,
 * w@8 / w@C pending-sweep handler (cleared). Skipped hardware: GS CSR reset/flush (0x12001000), GsPutIMR(0xFF00),
 * SetGsCrt (KOS owns the DC video mode). GS revision: the PS2 reads CSR.REV; DC reports 0 (no GS) -- the field
 * is only informational in the SDK. mode 1 (flush) has no state. */
#include <stdint.h>
typedef struct { int16_t inter, omode, ffmode, version; uint32_t sweep_fn, sweep_arg; } dc_gs_gparam;
int dc_sceGsResetGraph(int mode, int inter, int omode, int ffmd) {
    dc_gs_gparam *p = (dc_gs_gparam *)0x0077F440u;
    mode = (int16_t)mode;
    if (mode == 0 || mode == 5) {
        p->inter = (int16_t)inter; p->omode = (int16_t)omode; p->version = 0;
        p->ffmode = (int16_t)ffmd != 0;
        if (mode == 0) { p->sweep_fn = 0; p->sweep_arg = 0; }
    }
    return 0;
}
