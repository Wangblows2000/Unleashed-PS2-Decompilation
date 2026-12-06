#include "common.h"
struct V3 { f32 x, y, z; void* vp; };
extern "C" u8 D_0084A2C0[];
extern "C" V3 D_008B40A0;
extern "C" char D_008B4080[];
extern "C" char D_008B4070[];
extern "C" char D_008B4090[];
extern "C" void func_000FC6E0(void*, s32*, s32*);
extern "C" void func_000FC700();
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_00849A10() {
    s32 a, b;
    func_000FC6E0(D_008B4080, &a, &b);
    func_00539F80(D_008B4080, func_000FC700, D_008B4070);
    D_008B40A0.vp = D_0084A2C0;
    D_008B40A0.x = 0;
    D_008B40A0.y = 1.0f;
    D_008B40A0.z = 0;
    func_00539F80(&D_008B40A0, CVector_Destruct, D_008B4090);
}
