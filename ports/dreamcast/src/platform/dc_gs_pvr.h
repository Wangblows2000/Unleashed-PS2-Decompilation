#ifndef DC_GS_PVR_H
#define DC_GS_PVR_H
/* GS -> PowerVR2 backend. Consumes the PS2 GIF stream (any path), renders on the PVR; the SH-4 only converts
 * GS register/vertex state into PVR headers/vertices and converts uploaded GS textures into PVR VRAM. */
#include <stdint.h>
#include <kos.h>
#include "dc_tex.h"

/* Recommended pvr_init parameters (PT list enabled, autosort off = GS submission order). Call before use:
 * dc_gs_pvr_init() == pvr_init(&params) (replaces pvr_init_defaults) and sets PVR state used by the backend. */
void dc_gs_pvr_init_params(pvr_init_params_t *p);
int  dc_gs_pvr_init(void);

/* Stateful GIF parser: accepts any number of quadwords of GIF stream (tags may be split across calls). */
void dc_gs_gif_stream(const uint64_t *p, uint32_t qwc);
/* n called sub-chains, their addresses at pic: textures' upload packets, done here one after the other up to one that is something else -> how many were (src/pvr/gs_pvr_run.h) */
uint32_t gs_pvr_upl_run(const uint32_t *pic, uint32_t n);

/* Called by dc_ps2hw.c after every write to the GS privileged registers (0x12000000..). `gspriv` is the shadow
 * array (64-bit regs). A changed DISPFB1/2.FBP is the double-buffer flip: finishes the PVR scene. */
void dc_gs_pvr_priv_write(uint32_t addr, const uint64_t *gspriv);

/* A VIF1 DMA chain has been worked off: a picture that is complete by then is sent to the PVR (gs_pvr.c). Weak: test programs without the backend. */
void dc_gs_pvr_chain_end(void) __attribute__((weak));

/* Finish and submit the current PVR scene now (skipped if nothing was drawn). */
void dc_gs_pvr_flip(void);

/* Bind a converted PVR texture (.DT) to the GS block address the game's texture loader assigned
 * (TEX0.TBP0). `blocks` = GS blocks (256 B) the original image occupied (for overlap invalidation). */
int  dc_gs_pvr_bind_dt(uint32_t tbp0, uint32_t blocks, const dc_tex *t);
/* As dc_gs_pvr_bind_dt, with a UV map: game coordinates normalized to TEX0 TW/TH, times us/vs = DC texture coordinates
 * (src/pvr/gs_pvr.c; the movie shim maps the 512x360 GS picture onto the 320x176 DC one). us/vs <= 0: plain binding. */
int  dc_gs_pvr_bind_dt_uv(uint32_t tbp0, uint32_t blocks, const dc_tex *t, float us, float vs);
void dc_gs_pvr_unbind(uint32_t tbp0);

void dc_gs_pvr_report(void);   /* one-line stats */
#endif
