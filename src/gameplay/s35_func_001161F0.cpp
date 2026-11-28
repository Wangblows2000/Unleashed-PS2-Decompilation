#include "common.h"
struct V3_1161F0 { f32 x, y, z; };
extern "C" void func_00518040(V3_1161F0* out, void* m, void* p);
extern "C" s32 func_001161F0(char* t, void* p, f32 m) {
    V3_1161F0 v;
    func_00518040(&v, t + 0x60, p);
    f32 h = *(f32*)(t + 0x50) + m;
    if (v.x < -h || h < v.x) return 0;
    h = *(f32*)(t + 0x54) + m;
    if (v.y < -h || h < v.y) return 0;
    h = *(f32*)(t + 0x58) + m;
    if (v.z < -h || h < v.z) return 0;
    return 1;
}
