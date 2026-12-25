/* Native IOP side of CRI DTX/SJX/remote-SJ/PS2RNA on the AICA (dc_rna.c, docs/AUDIO_PS2RNA.md). */
#ifndef DC_RNA_H
#define DC_RNA_H
#include <stdint.h>
/* DTX RPC 0x90000200 call; returns 1 if served (reply written), 0 if the fno is not implemented. */
int dc_rna_rpc(uint32_t fno, const uint32_t *send, uint32_t ssize, uint32_t *recv, uint32_t rsize);
/* sceSifSetDma descriptors {src, dest, size, attr} x count; returns 1 if any addressed the sound IOP side. */
int dc_rna_setdma(const uint32_t *desc, uint32_t count);
int dc_rna_quiet(void);   /* 1: an empty DTX exchange would do nothing */
void dc_rna_stats(void);
#endif
