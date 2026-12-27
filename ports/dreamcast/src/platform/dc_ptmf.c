/* MW runtime pointer-to-member-function call helpers (__ptmf_scall 0x0053A030, __ptmf_scall4 0x0053A070).
 *
 * The originals take $t9 = &pmf, a 12-byte MW pmf {this delta, vtable offset (<0: non-virtual), function or vtable
 * slot offset}, as a hidden input. They add the delta to `this` ($a0, or $a1 for __ptmf_scall4 = struct-returning
 * member), then either jump to the function or load it from the vtable (vptr at this+function, entry at vptr+offset).
 * The universal translated call ABI (8 int + 8 float args) has no $t9, so mips2c.py passes it explicitly to these
 * equivalents. The logic is the original instruction sequence one-for-one; only the jump becomes a call
 * (same arguments, same return registers). */
#include <stdint.h>

typedef uint32_t (*fn_i)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                         float, float, float, float, float, float, float, float);
typedef float (*fn_f)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                      float, float, float, float, float, float, float, float);
extern void *mips_resolve(uint32_t addr);
#define W(a) (*(volatile int32_t *)(uintptr_t)(uint32_t)(a))

#include <kos/dbgio.h>
static uint32_t target(uint32_t pmf, uint32_t *thisp) {
    int32_t at = W(pmf), t8 = W(pmf + 4);
    uint32_t t9 = (uint32_t)W(pmf + 8), self = *thisp, r;
    *thisp += (uint32_t)at;
    if (t8 < 0) r = t9;
    else r = (uint32_t)W((uint32_t)W(*thisp + t9) + (uint32_t)t8);   /* vptr at this+t9, entry at vptr+t8 */
    if (!r)   /* diagnostic only: mips_resolve then stops with the caller named */
        dbgio_printf("PTMF: null target pmf@%08lx {%ld, %ld, %08lx} this %08lx (caller %p)\n", (unsigned long)pmf, (long)at,
                     (long)t8, (unsigned long)t9, (unsigned long)self, __builtin_return_address(1));
    return r;
}

#define ARGS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define PARAMS uint32_t pmf, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, \
    uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19

#define CODE(t) ((int32_t)((t) << 1 | (t)) < 0 ? (void *)(uintptr_t)(t) : mips_resolve(t))   /* the linked function itself (dc_mips_rt.c) */
uint32_t dc_ptmf_scall(PARAMS) { uint32_t t = target(pmf, &a0); return ((fn_i)CODE(t))(ARGS); }
float dc_ptmf_scall_f(PARAMS) { uint32_t t = target(pmf, &a0); return ((fn_f)CODE(t))(ARGS); }
uint32_t dc_ptmf_scall4(PARAMS) { uint32_t t = target(pmf, &a1); return ((fn_i)CODE(t))(ARGS); }
float dc_ptmf_scall4_f(PARAMS) { uint32_t t = target(pmf, &a1); return ((fn_f)CODE(t))(ARGS); }
