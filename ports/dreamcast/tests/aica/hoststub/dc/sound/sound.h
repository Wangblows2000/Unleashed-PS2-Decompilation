#ifndef HOSTSTUB_SOUND_H
#define HOSTSTUB_SOUND_H
#include <stdint.h>
#include <stddef.h>
int snd_mem_init(uint32_t reserve);
uint32_t snd_mem_malloc(size_t size);
uint32_t snd_mem_available(void);
/* src/platform/dc_rna.c (tests/aica/host_dtx_eq.c defines these) */
int snd_init(void);
void snd_mem_free(uint32_t addr);
void snd_sh4_to_aica(void *packet, uint32_t size);
void snd_sh4_to_aica_start(void);
void snd_sh4_to_aica_stop(void);
uint16_t snd_get_pos(unsigned int ch);
#endif
