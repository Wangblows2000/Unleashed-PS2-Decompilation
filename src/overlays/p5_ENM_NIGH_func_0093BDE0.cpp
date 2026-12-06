#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct EnmNighParams0093BDE0 { u32 w[32]; };
extern "C" void* EnmEggBlizzardNight_Construct_ENM_NIGH(void* self, EnmNighParams0093BDE0* p);
static inline void* create(u32 n, EnmNighParams0093BDE0* p) {
    void* m = func_000D6BD0(n);
    if (m != 0) m = EnmEggBlizzardNight_Construct_ENM_NIGH(m, p);
    return m;
}
extern "C" void* func_0093BDE0(void* arg) {
    EnmNighParams0093BDE0 p;
    func_00265B20(&p, 0x80, 0x20000023, arg);
    p.w[12] = 0x42700000;
    p.w[13] = 0x40000000;
    p.w[17] = 1;
    p.w[28] = 0x3F800000;
    p.w[11] = 0;
    p.w[16] = 0x42200000;
    p.w[20] = 0x41200000;
    p.w[27] = 0;
    p.w[22] = 0;
    p.w[30] = 0x40400000;
    p.w[19] = 0x41700000;
    p.w[26] = 0;
    p.w[31] = 0;
    p.w[24] = 0x40400000;
    p.w[21] = 0x41700000;
    p.w[29] = 0x42700000;
    p.w[23] = 0x40A00000;
    return create(0xCD0, &p);
}
