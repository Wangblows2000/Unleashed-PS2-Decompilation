#include "common.h"
struct S25C2F0 { char pad[0xC]; void* pC; };
struct I25C2F0 { char pad[0xC]; u32 wC; u32 w10; };
extern "C" u8 D_008730E8;
extern "C" u8 D_008730EC;
extern "C" f32 func_0025C440(void*);
extern "C" f32 func_0025C430(void*);
extern "C" void func_0025C420(void*, f32);
extern "C" void func_0025C2F0(S25C2F0* s, I25C2F0* in) {
    f32 v = func_0025C440(s->pC);
    f32 mx = func_0025C430(s->pC);
    if (in->w10 & 0x8000) {
        if (!D_008730E8) { v -= 0.1f; D_008730E8 = 1; }
        else v -= 1.0f;
    } else if (in->wC & 0x8000) {
        D_008730E8 = 0;
    }
    if (in->w10 & 0x2000) {
        if (!D_008730EC) { v += 0.1f; D_008730EC = 1; }
        else v += 1.0f;
    } else if (in->wC & 0x2000) {
        D_008730EC = 0;
    }
    if (v < 0.0f) v = mx - 1.0f;
    if (v > mx - 1.0f) v = 0.0f;
    func_0025C420(s->pC, v);
}
