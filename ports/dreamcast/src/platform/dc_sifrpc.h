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
/* Deferred completion, for servers whose work needs slow device I/O (VMU block write ~83 ms). Called from inside
 * a server's dc_rpc_fn: returns a nonzero token when the current call may complete later (the client used
 * SIF_RPC_M_NOWAIT, mode bit 0, as libmc does for every call but Init), else 0 and the server must finish now.
 * With a token the server returns at once without a reply; later, from any thread, it writes the reply to recv
 * and calls dc_sifrpc_complete(token). Until then sceSifCheckStatRpc reports the call in flight; the client's
 * end function runs on the interrupt dispatcher thread, as the IOP's completion interrupt did on PS2. */
uint32_t dc_sifrpc_defer(void);
void dc_sifrpc_complete(uint32_t token);
/* Server modules: defined (weak references) by dc_rpc_*.c; dc_sifrpc calls them once at first bind. */
void dc_rpc_pad_init(void);
void dc_rpc_sound_init(void);
void dc_rpc_mc_init(void);
void dc_rpc_cdvd_init(void);
void dc_rpc_cri_init(void);
#endif
