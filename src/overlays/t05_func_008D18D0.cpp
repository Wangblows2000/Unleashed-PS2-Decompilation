#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() {}
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
struct M8D18D0 { f32 m[16]; };
class UnkVirt_008D18D0 {
public:
    u8 pad0[0x1C];
    virtual void v0();
    virtual f32 v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(f32 t, const CVector_ENM_DAY& d);
    u8 pad20[0x530 - 0x20];
    u8 unk530[0x9DC - 0x530];
    f32 unk9DC;
    f32 unk9E0;
    u8 pad9E4[0xA5C - 0x9E4];
    f32 unkA5C;
    u8 padA60[0xA8C - 0xA60];
    f32 unkA8C;
    u8 padA90[0xAC0 - 0xA90];
    f32 unkAC0;
};
extern "C" s32 func_00278880(f32 d);
extern "C" f32 func_008D09E0(UnkVirt_008D18D0* self);
extern "C" s32 func_008D14C0(UnkVirt_008D18D0* self, f32 r);
static inline bool Check(UnkVirt_008D18D0* self, f32 d, f32 a, f32 r) {
    if (!(u8)func_00278880(d)) {
        return false;
    }
    f32 x = a / 2.0f + func_008D09E0(self);
    while (x > 360.0f) {
        x -= 360.0f;
    }
    while (x < 0.0f) {
        x += 360.0f;
    }
    if (!(x < a)) {
        return false;
    }
    if (!func_008D14C0(self, r)) {
        return false;
    }
    return true;
}
extern "C" M8D18D0 func_001F8A30(void* src);
extern "C" CVector_ENM_DAY func_001F9C80(const M8D18D0& m);
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
extern "C" void func_008D18D0(UnkVirt_008D18D0* self, f32 t) {
    if (Check(self, self->unk9DC, self->unk9E0, self->unkAC0)) {
        CVector_ENM_DAY v = func_001F9C80(func_001F8A30(self->unk530));
        self->v45(t, CVector_ENM_DAY(&v));
    }
}
