#include "common.h"
struct S {
    u8 p0[0xCC]; f32 uCC;
    u8 p1[0x594 - 0xD0]; u8* u594;
    u8 p2[0x9A8 - 0x598]; s32 u9A8;
    u8 p3[0x9E4 - 0x9AC]; f32 u9E4; f32 u9E8;
    u8 p4[0xA70 - 0x9EC]; f32 uA70;
    u8 p5[0xAB0 - 0xA74]; s32 uAB0; s32 uAB4;
    u8 p6[0xC94 - 0xAB8]; s32 uC94;
    u8 p7[0xCC8 - 0xC98]; f32 uCC8;
    u8 p8[0xD20 - 0xCCC]; f32 uD20;
    u8 p9[0xD34 - 0xD24]; s32 uD34; s32 uD38; s32 uD3C; s32 uD40;
};
extern "C" u8* D_00872C08;
extern "C" s8 D_00873F98;
extern "C" u8 D_009483B0[];
extern "C" u8 D_00948A20[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" void func_0023AF90(S* s, s32 a, s32 b);
extern "C" void func_0028FAF0(void* p, s32 a);
extern "C" void func_0039C140(void* p, s32 a);
extern "C" void func_0039C9E0(void* p, u8 a, s32 b, s32 c, f32 f);
extern "C" f32 fabsf(f32);
inline u8* GetMgr() {
    if (D_00872C08 == 0) {
        if (D_00873F98 == 0) {
            func_000D0230(D_009483B0);
            func_00539F80(D_009483B0, (void*)func_000D02D0, D_00948A20);
            D_00873F98 = 1;
        }
        D_00872C08 = D_009483B0;
    }
    return D_00872C08;
}
inline f32 Scale() { return (*(s8*)(GetMgr() + 9) == 3) ? 0.84f : 1.0f; }
extern "C" void func_00924050(S* s) {
    s->u9A8 = 0;
    s->u9E4 = 3.0f;
    s->u9E8 = 10.0f;
    func_0023AF90(s, s->uAB4, 1);
    func_0023AF90(s, s->uAB0, 1);
    s->uD38 = 0;
    s->uC94 = 0;
    s->uD3C = 1;
    s->uD40 = 1;
    func_0028FAF0(s->u594 + 0x20, 1);
    func_0039C140(s->u594, 4);
    if (s->uD34 == 0) {
        f32 a = fabsf(s->uCC8);
        s->uD20 = (a - 6.0f * s->uA70) / (600.0f * Scale());
    } else {
        f32 a = fabsf(s->uCC8);
        s->uD20 = (a - 6.2f * s->uA70) / (540.0f * Scale());
    }
    s32 n = (u8)((s->uD34 == 0) ? 1 : 4);
    if (s->u594) {
        func_0039C9E0(s->u594, n, 0, 0, 0.2f);
        s->uCC = 1.0f;
    }
}
