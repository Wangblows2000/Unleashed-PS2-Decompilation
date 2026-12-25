#ifndef HOSTSTUB_SPU_H
#define HOSTSTUB_SPU_H
#include <stdint.h>
#include <stddef.h>
#define SPU_RAM_UNCACHED_BASE 0xA0800000u
void spu_init(void);
void spu_memload(uintptr_t to, void *from, size_t length);
#endif
