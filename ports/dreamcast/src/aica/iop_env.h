/* IOP kernel environment for AOT-translated IOP modules (iop_env.c). */
#ifndef IOP_ENV_H
#define IOP_ENV_H
#include <stdint.h>
void iop_lock(void);
void iop_unlock(void);
uint64_t iop_busy_time_us(void);          /* SH-4 time spent in IOP code (under the lock) */
uint32_t iop_timer_ticks(void);
int  iop_sndfi_start(void);               /* relocate + run SNDFI.IRX module entry */
int  iop_rpc_ready(uint32_t sid);
int  iop_rpc_call(uint32_t sid, uint32_t fno, const void *send, uint32_t ssize, void *recv, uint32_t rsize);
void *iop_mem(uint32_t iop_addr, uint32_t size);   /* host pointer if [addr, addr+size) is IOP memory, else NULL */
void iop_sysmem_report(const char *why);  /* AllocSysMemory blocks: size and bytes ever written (fill-pattern high water) */
#endif
