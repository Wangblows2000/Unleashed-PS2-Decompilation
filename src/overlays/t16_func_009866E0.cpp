#include "common.h"
extern "C" void func_0067ECC8(void* d, s32 c, u32 n);
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct T16P66E0 { u32 w[17]; };
struct CC_009913D0 { u8 raw[0x1120]; CC_009913D0(const T16P66E0& p); };
extern "C" CC_009913D0* func_009866E0(void* arg) {
    T16P66E0 p;
    func_0067ECC8(&p, 0, 0x44);
    func_00265B20(&p, 0x44, 0x30000002, arg);
    p.w[12] = 0x3F800000;
    p.w[13] = 0x3F800000;
    p.w[14] = 0x3F800000;
    p.w[15] = 0x3F800000;
    return new CC_009913D0(p);
}
