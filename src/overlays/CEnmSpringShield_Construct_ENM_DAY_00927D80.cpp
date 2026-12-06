#include "common.h"
extern "C" u8 D_00865670[];
extern "C" u8 D_008656A0[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DE0[];
extern "C" s32 D_00944E80[];
extern "C" void func_0090DE90(u8* self, s32 a, s32 b, s32 d);
extern "C" void func_001FA490(void* out, const void* in);
extern "C" void func_001F9760(void* out, const void* in);
extern "C" void func_0090E0B0(u8* self, s32 c, s32 e, f32 x, f32 y, f32 z);
class UnkVirt_00927D80 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36();
    virtual void v37();
};
extern "C" u8* CEnmSpringShield_Construct_ENM_DAY(u8* self, s32 a, s32 b, s32 c, s32 d, s32 e, void* v, s32 g,
                             f32 x, f32 y, f32 z, s32 h, s32 i) {
    func_0090DE90(self, a, b, d);
    *(void**)(self + 0x1C) = D_00865670;
    *(void**)(self + 0x48) = D_008656A0;
    *(u8*)(self + 0x9D0) = 0;
    *(s32*)(self + 0x9D4) = 0;
    *(s32*)(self + 0x9D8) = 0;
    func_001FA490(self + 0x9E0, D_007C2DE0);
    *(s32*)(self + 0xA20) = 0;
    *(void**)(self + 0xA3C) = D_008621F8;
    func_001F9760(self + 0xA30, v);
    *(f32*)(self + 0xA40) = x;
    *(f32*)(self + 0xA44) = y;
    *(f32*)(self + 0xA48) = z;
    *(s32*)(self + 0xA4C) = g;
    *(s32*)(self + 0xA50) = h;
    *(s32*)(self + 0xA54) = i;
    *(s32*)(self + 0xA58) = 0;
    ((UnkVirt_00927D80*)self)->v37();
    func_0090E0B0(self, c, e, 0.6f, 0.8f, 0.1f);
    *(s32*)self = D_00944E80[0];
    return self;
}
