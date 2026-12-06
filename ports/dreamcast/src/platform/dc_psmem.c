#include "dc_psmem.h"
#include "dc_disc.h"
#include <arch/mmu.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>

int dc_psmem_init(const char *disc_path) {
    const uint32_t size = DC_PSMEM_HI - DC_PSMEM_LO, mb = 1u << 20;
    dc_disc_file f;
    uint8_t *mem;
    uint32_t i, nsct;
    if (dc_disc_open(disc_path, &f) != 0 || f.size > size) {
        printf("psmem: %s missing or too large\n", disc_path);
        return -1;
    }
    mem = memalign(mb, size);
    if (!mem) { printf("psmem: no memory for %u bytes\n", (unsigned)size); return -1; }
    nsct = (f.size + 2047) / 2048;
    if (dc_disc_read(&f, 0, nsct, mem) != 0) { printf("psmem: read failed\n"); return -1; }
    memset(mem + f.size, 0, size - f.size);
    mmu_init_basic();
    for (i = 0; i < size / mb; i++) {
        uintptr_t phys = ((uintptr_t)mem & 0x1FFFFFFFu) + i * mb;
        if (mmu_page_map_static(DC_PSMEM_LO + i * mb, phys, PAGE_SIZE_1M, MMU_ALL_RDWR, true) != 0) {
            printf("psmem: map failed at %#x\n", (unsigned)(DC_PSMEM_LO + i * mb));
            return -1;
        }
    }
    printf("psmem: mapped %u KiB at %#x (phys %p)\n", (unsigned)(size >> 10), (unsigned)DC_PSMEM_LO, mem);
    return 0;
}
