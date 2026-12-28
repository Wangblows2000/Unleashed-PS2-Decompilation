/* func_0051E560 (matrix a, kind): the texture matrix of a shine: the kept one (GP - 0x42E0) with the first two directions of a, made one long, in its
 * first two columns; to the constants of the kind (0x536A60). In place: copy, transposition 0x536480, lengths 0x5362C0. Test: tests/asm_c/test_modeldraw.sh. */
#include "vec3.h"
#define W(a) (*(u32 *)(uintptr_t)(a))
extern "C" u32 func_00536A60(u32, u32);
extern "C" u32 func_0051E560(u32 a, u32 kind) {   /* argmask: 2 0 0 - */
    alignas(32) f32 m[16];
    const f32 *const s = (const f32 *)(uintptr_t)a, *const k = (const f32 *)(uintptr_t)W(0x00877F70 - 0x42E0);
    const V3 p = v_unit({ s[0], s[4], s[8] }), q = v_unit({ s[1], s[5], s[9] });
    const f32 k0 = k[0], k1 = k[1], k4 = k[4], k5 = k[5];
    m[0] = k4 * q.x + k0 * p.x; m[4] = k4 * q.y + k0 * p.y; m[8] = k4 * q.z + k0 * p.z;
    m[1] = k5 * q.x + k1 * p.x; m[5] = k5 * q.y + k1 * p.y; m[9] = k5 * q.z + k1 * p.z;
    const u32 *const ks = (const u32 *)k; u32 *const d = (u32 *)m;
    for (int i = 0; i < 12; i += 4) { d[i + 2] = ks[i + 2]; d[i + 3] = ks[i + 3]; }
    for (int i = 12; i < 16; i++) d[i] = ks[i];
    return func_00536A60(kind, (u32)(uintptr_t)m);
}
