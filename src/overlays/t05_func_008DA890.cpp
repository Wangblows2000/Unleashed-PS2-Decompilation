#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
struct Q8DA890 { f32 x, y, z, w; Q8DA890() {} };
class UnkVirt_008DA890 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    u8 pad20[0x4D0 - 0x20];
    u8 unk4D0[0x520 - 0x4D0];
    CVector_ENM_DAY unk520;
    Q8DA890 unk530;
    u8 pad540[0x5A0 - 0x540];
    CVector_ENM_DAY unk5A0;
};
extern "C" void func_001F94D0(CVector_ENM_DAY* v, f32 s);
extern "C" void func_001F92E0(CVector_ENM_DAY* d, CVector_ENM_DAY* s);
extern "C" Q8DA890 func_001F8E60(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
extern "C" void func_00279180(UnkVirt_008DA890* self);
extern "C" void func_0023B010(UnkVirt_008DA890* self, void* m);
extern "C" void func_002784C0(UnkVirt_008DA890* self);
extern "C" void func_008DA890(UnkVirt_008DA890* self, f32 dt) {
    CVector_ENM_DAY a(&self->unk5A0);
    func_001F94D0(&a, 0.01f);
    func_001F92E0(&self->unk5A0, &a);
    Q8DA890 q = func_001F8E60(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), self->unk5A0, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    self->unk530 = q;
    f32 s = dt / 60.0f;
    CVector_ENM_DAY b(self->unk5A0.x * s, self->unk5A0.y * s, self->unk5A0.z * s);
    func_001F92E0(&self->unk520, &b);
    self->v40();
    func_00279180(self);
    func_0023B010(self, self->unk4D0);
    func_002784C0(self);
    self->v36();
    self->v37();
}
