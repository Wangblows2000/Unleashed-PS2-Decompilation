#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
    bool operator==(const CVector_ENM_DAY& o) const { return x == o.x && y == o.y && z == o.z; }
};
struct M933AE0 { f32 m[16]; M933AE0() {} M933AE0(const M933AE0&); };
class UnkVirt_00933AE0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(u8 k, f32 f, s32 a, s32 b);
    virtual void v27();
    virtual s32 v28();
    virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual s32 v36(u8 k);
};
struct O933AE0 : UnkVirt_00933AE0 {
    u8 pad20[0x520 - 0x20];
    u8 v520[0x10];
    u8 v530[0x9E0 - 0x530];
    s32 i9E0;
    u8 pad9E4[4];
    s32 i9E8;
    u8 pad9EC[0xA8C - 0x9EC];
    s32 iA8C;
    s32 iA90;
    u8 padA94[0xAB0 - 0xA94];
    u8 vAB0[0x10];
};
struct A933AE0 {
    u8 pad0[0x5C];
    s32 i5C;
    s32 i60;
    u8 pad64[0x70 - 0x64];
    CVector_ENM_DAY v70;
};
extern "C" {
extern CVector_ENM_DAY D_007C2DD0;
O933AE0* func_00164070(void* p);
M933AE0 func_001F8A30(const void* p);
CVector_ENM_DAY func_001F9C80(const M933AE0& m);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& s);
s32 func_00680488();
M933AE0 func_001FA2C0(s32 a);
CVector_ENM_DAY func_008D0AE0(const void* a, const void* b);
void Vec3_Normalize(CVector_ENM_DAY* v);
CVector_ENM_DAY func_008D5DE0(const M933AE0& m, const CVector_ENM_DAY& v);
}
extern "C" void EnmEggFighterMissile_CStateIdle_vfunc04_ENM_DAY(A933AE0* arg) {
    O933AE0* o = func_00164070(arg);
    arg->i5C = o->i9E0;
    arg->i60 = 0;
    u8 k = arg->i5C ? 8 : 3;
    if (!o->v36(k) || o->v28()) {
        o->v26(k, 0.1f, 1, 0);
    }
    if (arg->i5C != 0) {
    o->iA90 = 1;
    if (o->iA8C) {
        func_008CF260(&arg->v70, func_001F9C80(func_001F8A30(o->v530)));
        o->iA8C = 0;
    } else {
        f32 ang;
        if (o->i9E8) {
            ang = 180.0f;
        } else {
            ang = 135.0f + (f32)(func_00680488() % 90);
        }
        M933AE0 m = func_001FA2C0((s32)(182.04445f * ang));
        CVector_ENM_DAY v = func_008D0AE0(o->v520, o->vAB0);
        v.y = 0.0f;
        Vec3_Normalize(&v);
        if (v == D_007C2DD0) {
            func_008CF260(&v, func_001F9C80(func_001F8A30(o->v530)));
        }
        func_008CF260(&arg->v70, func_008D5DE0(m, v));
    }
    } else {
        o->iA90 = 0;
    }
}
