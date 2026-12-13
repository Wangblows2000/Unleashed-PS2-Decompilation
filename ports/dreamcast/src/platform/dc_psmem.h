/* PS2 data window: the original SLUS data/bss is mapped by the SH-4 MMU at its
 * original virtual addresses [DC_PSMEM_LO, DC_PSMEM_HI), so retained game code
 * can use original D_XXXXXXXX globals and the pointers stored inside the data
 * without relocation. Four static 1 MiB TLB entries, backed by 4 MiB of RAM. */
#ifndef DC_PSMEM_H
#define DC_PSMEM_H
#include <stdint.h>
#define DC_PSMEM_LO 0x00600000u
#define DC_PSMEM_HI 0x00A00000u
/* Loads the window image (tools/make_psdata.py output) from disc path and maps it.
 * Returns 0 on success. */
int dc_psmem_init(const char *disc_path);
/* KOS heap free now (bytes); prints a new low-water (see dc_psmem.c). 0 before the ANON pool exists. Thread context. */
uint32_t dc_psmem_kos_sample(const char *where);
/* End (PS2 virtual address) of the original malloc heap backed above the window: EndOfHeap(). */
uint32_t dc_psheap_end(void);
#endif
