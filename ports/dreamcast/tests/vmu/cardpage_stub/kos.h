/* What src/platform/dc_rpc_mc.c takes from KOS, for tests/vmu/cardpage.c (one thread, a clock of its own) */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef int mutex_t; typedef int semaphore_t;
typedef struct { int create_detached; uint32_t stack_size; int prio; const char *label; } kthread_attr_t;
#define MUTEX_INITIALIZER 0
#define PRIO_DEFAULT 10
typedef struct { uint32_t functions; } maple_devinfo_t;
typedef struct { int port, unit; maple_devinfo_t info; } maple_device_t;
#define MAPLE_FUNC_MEMCARD 0x02000000u
#define MAPLE_FUNC_LCD 0x04000000u
enum { MAPLE_EOK = 0, MAPLE_EAGAIN = -2, MAPLE_EINVALID = -3 };
int mutex_lock(mutex_t *m); int mutex_trylock(mutex_t *m); int mutex_unlock(mutex_t *m);
int sem_init(semaphore_t *s, int n); int sem_signal(semaphore_t *s); int sem_wait_timed(semaphore_t *s, int ms);
void thd_sleep(int ms);
void dc_thd_create(const kthread_attr_t *a, void *(*fn)(void *), void *arg);
uint64_t timer_us_gettime64(void); uint64_t timer_ms_gettime64(void);
long rtc_unix_secs(void);
maple_device_t *maple_enum_dev(int p, int u);
void maple_attach_callback(uint32_t f, void (*cb)(maple_device_t *, void *), void *u);
void maple_detach_callback(uint32_t f, void (*cb)(maple_device_t *, void *), void *u);
int vmu_block_read(maple_device_t *d, uint16_t b, uint8_t *buf);
int vmu_block_write(maple_device_t *d, uint16_t b, const uint8_t *buf);
int vmu_draw_lcd_rotated(maple_device_t *d, const void *bmp);
