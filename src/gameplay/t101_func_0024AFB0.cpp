#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct T;
extern "C" s32 func_0031F090(void*);
extern "C" void func_00251570(T*, s32, void*, s32);
extern "C" void func_0024B580(T*);
extern "C" void func_0024B570(T*, f32, f32, f32);
extern "C" void PlayerEvil_SendShakeCameraByIndex(T*, u8);
extern "C" void func_0024A130(void*, CVector);
struct T {
    char p0[0x438]; u16 f438; char p43A[0x1B6];
    s32 f5F0; char p5F4[4]; s32 f5F8; s32 f5FC; char p600[5]; u8 f605; char p606[0x44A];
    char fA50[0x140]; CVector fB90; char pBA0[0x290]; char fE30[0x130]; char fF60[0x24]; s32 fF84;
    char pF88[0x16BC]; s32 f2644; char p2648[0x14]; u8 f265C, f265D, f265E, f265F;
};
extern "C" void func_0024AFB0(T* t, u32 id, s32 v) {
    switch (id) {
    case 0:
        t->f2644 = v;
        break;
    case 1:
        if ((u32)v < 2) t->f5F0 = 0;
        else t->f5F0 = 1;
        break;
    case 2:
        if (v == 0) t->f5F8 = 0;
        else t->f5F8 = 1;
        break;
    case 3:
        t->f5FC = v;
        if (func_0031F090(t->fE30)) func_00251570(t, t->fF84, t->fF60, 0xF);
        break;
    case 4:
        if (v == 0) func_0024B580(t);
        else if (v == 1) func_0024B570(t, 0.0f, -0.5f, 0.0f);
        break;
    case 5:
        t->f605 = v;
        PlayerEvil_SendShakeCameraByIndex(t, t->f605);
        break;
    case 6:
        t->f265C = v;
        break;
    case 7:
        t->f265D = v;
        if (v > 0) {
            CVector p(t->fB90);
            if (p.y < 1.0f) {
                p.y = 1.0f;
                func_0024A130(t->fA50, p);
            }
        }
        break;
    case 8:
        t->f265E = v;
        break;
    case 9:
        t->f265F = v;
        break;
    case 11:
        t->f438 |= 0x4000;
        break;
    }
}
