#include "common.h"
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct M40 { u32 w[16]; M40(const M40& o); };
class UnkVirt_00909460 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32 a, s32 b, s32 c, f32 f);
};
extern "C" UnkVirt_00909460* func_00164070(void* s);
extern "C" void func_008F2240(void* o, s32 f);
extern "C" CVector_ENM_DAY func_001F9C80(const M40& m);
extern "C" CVector_ENM_DAY func_008CF260(void* dst, const CVector_ENM_DAY& v);
extern "C" s32 func_00680488();
extern "C" M40 func_001FA2C0(s32 ang);
extern "C" CVector_ENM_DAY func_008D5DE0(const M40& m, const void* v);
extern "C" void func_008F3320(void* o);
extern "C" void EnmEggFighterSword_CStateWander_vfunc04_ENM_DAY(u8* self) {
    UnkVirt_00909460* ov = func_00164070(self);
    u8* o = (u8*)ov;
    ov->v26(*(s32*)(o + 0xAB8) ? 0xA : 0x18, 1, 0, 0.2f);
    *(f32*)(self + 0x5C) = *(f32*)(*(u8**)(o + 0xC34) + 0xC);
    func_008F2240(o, 1);
    if (*(s32*)(o + 0xAAC) == 1) {
        func_008CF260(self + 0x60, func_001F9C80(*(M40*)(o + 0x4D0)));
        *(s32*)(o + 0xAAC) = 0;
    } else {
        f32 ang;
        if (*(s32*)(o + 0x9DC) == 1) {
            ang = 180.0f;
        } else if (*(s32*)(o + 0xB80) == 1) {
            ang = 135.0f + (f32)(func_00680488() % 90);
        } else {
            ang = (f32)(func_00680488() % 360);
        }
        M40 m = func_001FA2C0((s32)(182.04445f * ang));
        func_008CF260(self + 0x60, func_008D5DE0(m, o + 0xB10));
    }
    o = (u8*)func_00164070(self);
    *(s32*)(o + 0xAA8) = 1;
}
