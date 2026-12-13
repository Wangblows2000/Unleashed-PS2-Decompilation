#ifndef HOSTSTUB_G2BUS_H
#define HOSTSTUB_G2BUS_H
#include <stdint.h>
void g2_write_8(uintptr_t a, uint8_t v);
void g2_write_16(uintptr_t a, uint16_t v);
void g2_write_32(uintptr_t a, uint32_t v);
uint32_t g2_read_32(uintptr_t a);
#endif
