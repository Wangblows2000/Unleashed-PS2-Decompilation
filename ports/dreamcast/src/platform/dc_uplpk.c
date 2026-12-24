/* dc_uplpk.c: the game writes a texture's upload packet (ld --wrap of its two writers): the memory it writes over holds no packet
 * the PVR backend knows by address any more (src/pvr/gs_pvr_run.h, "known by its address").
 * func_00534AB0(m, end, tex, src, dst) / func_00535080 (CLUT-first formats): from *end on, *end is moved behind the packet. */
#include <stdint.h>
extern void gs_pvr_upl_forget(uint32_t lo, uint32_t hi);
extern void __real_func_00534AB0(uint32_t m, uint32_t *end, uint32_t tex, uint32_t src, uint32_t dst);
extern void __real_func_00535080(uint32_t m, uint32_t *end, uint32_t tex, uint32_t src, uint32_t dst);
void __wrap_func_00534AB0(uint32_t m, uint32_t *end, uint32_t tex, uint32_t src, uint32_t dst) {
    const uint32_t a = *end;
    __real_func_00534AB0(m, end, tex, src, dst);
    gs_pvr_upl_forget(a, *end + 16);
}
void __wrap_func_00535080(uint32_t m, uint32_t *end, uint32_t tex, uint32_t src, uint32_t dst) {
    const uint32_t a = *end;
    __real_func_00535080(m, end, tex, src, dst);
    gs_pvr_upl_forget(a, *end + 16);
}
