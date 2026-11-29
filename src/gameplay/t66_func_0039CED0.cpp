#include "common.h"
struct V39CED0 { f32 x, y, z; };
extern "C" void* func_0067ECC8(void* p, s32 c, u32 n);
extern "C" s32 D_0087F7C4[];
extern "C" V39CED0 D_00761460;
extern "C" V39CED0 D_00761220[];
extern "C" V39CED0 func_0039CED0(void* self, s32 idx) {
    V39CED0 v;
    func_0067ECC8(&v, 0, 0xC);
    if (D_0087F7C4[0] == 0) {
        if (idx == 0x58) {
            v = D_00761460;
        } else {
            V39CED0* t = &D_00761220[idx];
            v = *t;
        }
    }
    return v;
}
