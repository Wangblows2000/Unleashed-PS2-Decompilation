#include "common.h"
struct CVector_GAIA_2ND {
    f32 x, y, z;
    virtual ~CVector_GAIA_2ND() {}
};
struct O_009894D0 {
    char p0[0x520];
    char vec520[0x1090 - 0x520];
    f32 f1090;
    char p1[0x59E0 - 0x1094];
    f32 f59E0;
    char p2[0x5A04 - 0x59E4];
    s32 u5A04;
    char p3[0x5A30 - 0x5A08];
    u8 b5A30;
    u8 b5A31;
};
extern "C" CVector_GAIA_2ND func_009866C0(void*, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" double func_00688688(f32);
extern "C" double func_0067A730(double);
extern "C" s32 func_009894D0(O_009894D0* o, void* tgt, s32 snap, f32 a, f32 b) {
    CVector_GAIA_2ND d = func_009866C0(tgt, o->vec520);
    f32 cur;
    f32 ang = 57.29578f * func_0067B4B8(d.x, d.z);
    cur = o->f59E0;
    f32 diff = ang - cur;
    func_0067A730(func_00688688(diff));
    if (diff >= 360.0f) {
        diff = diff - 360.0f * (f32)(u32)(diff / 360.0f);
    } else if (diff <= -360.0f) {
        diff = 360.0f * (f32)(u32)(diff / 360.0f);
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    } else if (diff < -180.0f) {
        diff += 360.0f;
    }
    if (snap) {
        o->f59E0 = ang;
        o->u5A04 = 0;
        o->b5A30 = 0;
        return 1;
    }
    f32 lim = o->f1090;
    if (diff > lim) {
        ang -= lim;
        o->b5A30 = 1;
        o->b5A31 = 0;
    } else if (diff < -lim) {
        ang += lim;
        o->b5A30 = 1;
        o->b5A31 = 0;
    }
    if (!o->b5A30) {
        o->u5A04 = 0;
        return 0;
    }
    f32 step = (b * a) / 60.0f;
    if (diff > step) {
        ang = cur + step;
    } else if (diff < -step) {
        ang = cur - step;
    } else {
        o->b5A30 = 0;
    }
    o->f59E0 = ang;
    return 1;
}
