#ifndef HOSTSTUB_SOUND_H
#define HOSTSTUB_SOUND_H
#include <stdint.h>
#include <stddef.h>
int snd_mem_init(uint32_t reserve);
uint32_t snd_mem_malloc(size_t size);
uint32_t snd_mem_available(void);
#endif
