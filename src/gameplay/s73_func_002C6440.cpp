#include "common.h"
extern "C" s32 func_00699980(s32 a, s32 b);
extern "C" s32 func_0069A2E0(s32 a, s32 b);
extern "C" s32 func_00699DA8(s32 a);
extern "C" void func_002C6520(s32 a, s32 b, s32 c, f32 f);
extern "C" s32 func_002C6440(s32 a0, s32 a1, s32 a2, s32 a3, f32 f) {
    s32 id = func_00699980(a0, 0);
    if (id <= 0) return -1;
    s32 v = (a2 * 127) / 100;
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    if (func_0069A2E0(id, v) < 0) return -1;
    if (func_00699DA8(id) < 0) return -1;
    func_002C6520(id, a2, a3, f);
    return id;
}
