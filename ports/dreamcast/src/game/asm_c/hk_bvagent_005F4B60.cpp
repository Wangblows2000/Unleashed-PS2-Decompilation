/* func_005F4B60 (input, -, agent, -, result) -- Havok: the agent of a shape against a bounding volume tree: child keys near the shape, then
 * their agents (func_005FC650). The original also writes a profiling stream, never on: its cycle counter reads trap in this port.
 * Verification: compiled; its three calls are tested by themselves (tests/asm_c/test_hkagents.sh). */
#include "hk_call.h"
extern "C" { u32 func_0054D000(u32, u32); u32 func_005F4ED0(u32, u32, u32, u32, u32, u32, u32, u32); u32 func_005FC650(u32, u32, u32, u32, u32, u32); }
extern "C" u32 func_005F4B60(u32 in, u32, u32 agent, u32, u32 res) {   /* argmask: 5 0 0 - */
    const u32 mem = U32(0x872F58); const u32 top = U32(mem + 0xC) + 0x4010; u32 keys;
    if (U32(mem + 0x18) < top) keys = ((u32 (*)(u32, u32))VSLOT(mem, 0x1C))(mem, 0x4010); else { keys = U32(mem + 0xC); U32(mem + 0xC) = top; }
    f32 m[16] __attribute__((aligned(16))); func_0054D000(P(m), in + 0x10);
    const s32 n = (s32)func_005F4ED0(U32(in), U32(in + 4), P(m), in + 0x60, U32(in + 8), 0, keys, 0x1000);
    const u32 bv = U32(U32(in + 4)), kids = ((u32 (*)(u32))VSLOT(bv, 0x1C))(bv);
    func_005FC650(agent, agent + U32(in + 0x54), in, kids, n < 0 ? 0 : keys, res);
    const u32 pool = U32(0x872F58); U32(pool + 0xC) = keys;
    if (keys == U32(pool + 0x14)) ((u32 (*)(u32, u32))VSLOT(pool, 0x20))(pool, keys);
    return agent + 0x10;
}
