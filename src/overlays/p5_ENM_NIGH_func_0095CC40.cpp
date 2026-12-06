#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
extern "C" f32 D_008705D8;
union EnmNighParams0095CC40 { u32 w[31]; f32 f[31]; };
extern "C" void* EnmReckLess_Construct_ENM_NIGH(void* self, EnmNighParams0095CC40* p);
extern "C" void* func_0095CC40(void* arg) {
    EnmNighParams0095CC40 p;
    func_00265B20(&p, 0x7C, 0x2000001E, arg);
    p.w[11] = 0;
    p.w[12] = 0x3F800000;
    p.w[13] = 0x40A00000;
    p.w[15] = 0x3F800000;
    p.w[18] = 0;
    p.w[16] = 0x3F800000;
    p.w[22] = 0;
    p.w[26] = 0;
    p.w[27] = 0;
    p.w[21] = 0x41200000;
    p.w[19] = 0;
    p.w[14] = 0x40A00000;
    p.w[29] = 0;
    p.w[25] = 0x41200000;
    p.w[30] = 0;
    p.f[23] = D_008705D8;
    p.w[24] = 0x3F000000;
    p.w[28] = 0x41A00000;
    p.w[17] = 1;
    void* m = func_000D6BD0(0xDE0);
    if (m != 0) m = EnmReckLess_Construct_ENM_NIGH(m, &p);
    return m;
}
