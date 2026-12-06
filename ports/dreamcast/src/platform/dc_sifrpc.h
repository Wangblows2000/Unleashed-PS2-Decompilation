/* EE<->IOP SIF RPC on Dreamcast. There is no IOP: the original EE client libraries (libpad, libsd remote,
 * libmc, libcdvd, CRI/Sega sound drivers) are retained unchanged, and their RPC calls are served by native
 * Dreamcast servers registered by IOP RPC id (Maple, AICA, VMU, GD-ROM). sceSifBindRpc / sceSifCallRpc /
 * sceSifCheckStatRpc are replaced at their SDK entry points (src/game/sdk_map.txt). */
#ifndef DC_SIFRPC_H
#define DC_SIFRPC_H
#include <stdint.h>
/* Server call: fno = function number, send/recv = EE buffers (original PS2 addresses, directly usable).
 * The server writes up to rsize reply bytes to recv, as the IOP's DMA reply would. Calls are synchronous:
 * by return the reply is complete (sceSifCheckStatRpc then reports idle). */
typedef void dc_rpc_fn(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize);
void dc_sifrpc_register(uint32_t rpc_id, dc_rpc_fn *fn, const char *name);
/* Server modules: defined (weak references) by dc_rpc_*.c; dc_sifrpc calls them once at first bind. */
void dc_rpc_pad_init(void);
void dc_rpc_sound_init(void);
void dc_rpc_mc_init(void);
void dc_rpc_cdvd_init(void);
void dc_rpc_cri_init(void);
#endif
