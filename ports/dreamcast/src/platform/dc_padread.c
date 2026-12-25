/* scePadRead 0x0066E500 (port, slot, dst) (ld --wrap, Makefile GAME_WRAPS): the frame it will read is written (dc_rpc_pad.c), the original, then the pad server is told which
 * buttons the game has now seen (dc_padlatch.h). dst: ok byte 0, id, buttons u16 active-low at +2; v0 = length, 0 = no data. */
#include <stdint.h>
void dc_rpc_pad_seen(uint32_t port, uint16_t pressed);
void dc_rpc_pad_fresh(void);
uint32_t __real_func_0066E500(uint32_t port, uint32_t slot, uint32_t dst);
uint32_t __wrap_func_0066E500(uint32_t port, uint32_t slot, uint32_t dst) {
    dc_rpc_pad_fresh();
    const uint32_t n = __real_func_0066E500(port, slot, dst);
    const volatile uint8_t *d = (const volatile uint8_t *)(uintptr_t)dst;
    if (n && slot == 0 && d[0] == 0) dc_rpc_pad_seen(port, (uint16_t)~(d[2] | d[3] << 8));
    return n;
}
