#include "common.h"
extern "C" f32 D_008700D0;
extern "C" {
s32 func_0029BAB0(void* a, void* b);
void func_002676B0(void* a, s32 b, void* c);
}
struct Obj273030 {
    char pad0[0xC];
    s32 iC;
    char pad10[0x44 - 0x10];
    u8 b44;
    char pad45;
    u8 b46;
    u8 b47;
    char pad48[0x64 - 0x48];
    f32 f64;
    char pad68[0x74 - 0x68];
    f32 f74;
    f32 f78;
    bool A() { return f64 > 0.0f; }
    bool B() { return b47 == 1; }
    s32 Check() { return A() || B(); }
    bool D() { return f74 > 0.0f; }
    s32 C() { return D(); }
};
struct Ctx273030 {
    char pad0[0x37C];
    u8 b37C;
    char pad37D[0x424 - 0x37D];
    s8* p424;
    char pad428[0x14B0 - 0x428];
    f32 f14B0;
};
extern "C" bool func_00273030(Obj273030* self, Ctx273030* ctx) {
    if ((u8)self->Check()) return false;
    if ((u8)self->C()) return false;
    s32 b = ctx->p424[1] != 3;
    if (b) {
        s32 flag = 0;
        if (ctx->b37C == 1 || ctx->f14B0 < D_008700D0) {
            self->b44 = 0;
            if (self->f78 > 0.0f) flag = 1;
        } else {
            if (func_0029BAB0(self, ctx)) self->b44 = 1;
        }
        func_002676B0(self, 7, ctx);
        if (flag == 1) {
            self->f78 = 1.0f;
            self->iC = 1;
        }
        self->b46 = 1;
        return true;
    }
    return false;
}
