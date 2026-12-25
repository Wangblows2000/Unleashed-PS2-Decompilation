/* calls of the native Havok dispatch parts (hk_*.cpp): computed targets through the resolve memo, dispatcher and pool layout */
#ifndef HK_CALL_H
#define HK_CALL_H
#include "hk_vu.h"
#ifndef RMEMO_LOCK   /* only looked up here, never stored */
#define RMEMO_LOCK() do { } while (0)
#define RMEMO_UNLOCK() do { } while (0)
#endif
#include "../../platform/dc_resolve_memo.h"
extern "C" void *mips_resolve(u32);
IN void *target(u32 a) {
#ifdef __sh__
    if (__builtin_expect((s32)(a << 1 | a) < 0, 1)) return (void *)a;   /* the linked function itself (dc_mips_rt.c); no longer in the memo */
#endif
    void *f = dc_rmemo_get(a); return __builtin_expect(f != 0, 1) ? f : mips_resolve(a);
}
#define VSLOT(o, slot) target(U32(U32(o) + (slot)))   /* virtual function of object o */
typedef u32 (*fn3)(u32, u32, u32); typedef u32 (*fn4)(u32, u32, u32, u32); typedef u32 (*fn5)(u32, u32, u32, u32, u32);
typedef u32 (*fn7)(u32, u32, u32, u32, u32, u32, u32); typedef u32 (*fn8)(u32, u32, u32, u32, u32, u32, u32, u32);
/* collision input: bodies a, b {shape, key, motion, parent}, environment, manager, relative matrix, separation, movement in the step */
struct hk_in { u32 a, b, env, mgr; f32 m[16]; f32 sep; u32 pad54[3]; f32 v[4]; } __attribute__((aligned(16)));
/* dispatcher: 56 bytes an agent type */
enum { AG_CREATE = 0x16B0, AG_REMOVE = 0x16B4, AG_KEEP = 0x16B8, AG_NORMAL = 0x16D8, AG_COLLIDE = 0x16DC, AG_TOI = 0x16D8, AG_SWAP = 0x16E4 };
#define AGENT(disp, type, field) U32((disp) + (field) + 56u * (type))
IN f32 dot3(const f32 *v, const f32 *p) { p = at(p, 0); f32 r = v[0] * ld(p); r = r + v[1] * ld(p); return r + v[2] * ld(p); }
#endif
