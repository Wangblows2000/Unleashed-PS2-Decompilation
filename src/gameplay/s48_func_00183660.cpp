#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" void func_001F94C0(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" C_0084A2C0 func_00189010(void*);
extern "C" C_0084A2C0 func_0016FF70(C_0084A2C0*);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern "C" void func_00214770(void*, void*);
extern char D_007C2DE0[];
struct S { char pad0[0x240]; u8 b240; char pad1[0x3F]; s32 w280; u8 b284; char pad2[0xB]; s32 w290; f32 f294; s32 w298; char pad3[0x130]; u8 b3CC; char pad4[0x127]; s32 w4F4; s32 w4F8; void* w4FC; };
extern "C" void func_00183660(S* s) {
    s->b240 = 0;
    func_001F94C0((char*)s + 0x260);
    s->w280 = 0;
    s->b3CC = 0;
    func_001F94C0((char*)s + 0x230);
    if (func_001856C0(s, 3) != 0) {
        C_0084A2C0 a = func_00189010(s);
        C_0084A2C0 b = func_0016FF70(&a);
        func_000DB420((char*)s + 0x290, &b);
    } else {
        s->w290 = 0;
        s->f294 = 1.0f;
        s->w298 = 0;
    }
    s->w4F4 = 0;
    s->b284 = 0;
    s->w280 = 0;
    s->w4F8 = 0;
    func_00214770(s->w4FC, D_007C2DE0);
}
