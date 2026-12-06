#include "common.h"
struct V3 { f32 x, y, z; void* vp; };
extern "C" u8 D_0084A2C0[];
extern "C" V3 D_007F32E0;
extern "C" f32 D_00870370;
extern "C" char D_008912F0[];
extern "C" char D_008912E0[];
extern "C" char D_00891340[];
extern "C" void func_000FC6E0(void*, s32*, s32*);
extern "C" void func_000FC700();
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083CD00() {
    s32 a, b;
    func_000FC6E0(D_008912F0, &a, &b);
    func_00539F80(D_008912F0, func_000FC700, D_008912E0);
    D_007F32E0.vp = D_0084A2C0;
    D_007F32E0.x = 0;
    D_007F32E0.y = D_00870370;
    D_007F32E0.z = 0;
    func_00539F80(&D_007F32E0, CVector_Destruct, D_00891340);
}
