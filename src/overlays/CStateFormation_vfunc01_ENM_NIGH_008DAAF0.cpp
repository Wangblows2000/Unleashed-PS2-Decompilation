/* t73: ENM_NIGH 0x008DAAF0, 1828 bytes. Movement/approach update of a night enemy AI state: steers towards the
 * target, picks a walk direction motion (forward/back/side) from the facing dot product and starts it, and
 * leaves the state on timers or events. Field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Owner_008DAAF0 {
    char pad0[0x520];
    CVector_ENM_NIGH v520;
    char pad530[0x9E8 - 0x530];
    s32 i9E8;
    char pad9EC[0x9F8 - 0x9EC];
    f32 f9F8;
    s32 i9FC;
    char padA00[0xA13 - 0xA00];
    u8 bA13;
    char padA14[0xA19 - 0xA14];
    u8 bA19;
    char padA1A[0xA3C - 0xA1A];
    s32 iA3C;
    char padA40[0xA54 - 0xA40];
    f32 fA54;
    f32 fA58;
    s32 iA5C;
    char padA60[0xA64 - 0xA60];
    f32 fA64;
    char padA68[0xAA4 - 0xA68];
    s32 iAA4;
    char padAA8[0xC00 - 0xAA8];
    s16 sC00;
    char padC02[0xCC0 - 0xC02];
    f32 fCC0;
    char padCC4[0x4];
    f32 fCC8;
    char padCCC[0xCE0 - 0xCCC];
    CVector_ENM_NIGH vCE0;
    char padCF0[0xD10 - 0xCF0];
    CVector_ENM_NIGH vD10;
    char padD20[0x1070 - 0xD20];
    char a1070[0x10];
};
struct T_008DAAF0 {
    char pad0[0x4];
    f32 f4;
    s32 i8;
    f32 fC;
    f32 f10;
    f32 f14;
    char pad18[0x4];
    s32 i1C;
};
extern "C" {
extern char* D_008732BC;
void func_008D4910(Owner_008DAAF0* o, s32 a);
void func_002F8B00(f32 f);
CVector_ENM_NIGH func_008D2AF0(Owner_008DAAF0* o);
f32 func_001F94F0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH* func_002F8B80(f32 f);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_008D2A30(Owner_008DAAF0* o, const CVector_ENM_NIGH& v);
char* func_002ED320();
s32 func_008D2D30(Owner_008DAAF0* o, s32 a, s32 b, s32 c);
void func_008D2DD0(Owner_008DAAF0* o);
f32 Vec3_Normalize(CVector_ENM_NIGH& v);
f32 func_001F93A0(const CVector_ENM_NIGH& v);
s32 func_008D2A10(Owner_008DAAF0* o);
s32 func_008D4C40(Owner_008DAAF0* o);
f32 func_008D4C70(Owner_008DAAF0* o);
f32 func_002F94C0(s32 a);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_008DB220(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_008D1100(Owner_008DAAF0* o);
void func_008D2EE0(Owner_008DAAF0* o, s32 a);
s32 func_002F9570();
s32 func_008D5020(void* p, Owner_008DAAF0* o, f32 f);
void func_008D1D70(Owner_008DAAF0* o, s32 m, s32 a);
void func_008D2A20(Owner_008DAAF0* o);
}
inline s32 NZ_008DAAF0(s32 v) { return v != 0; }
extern "C" void CStateFormation_vfunc01_ENM_NIGH(T_008DAAF0* s, Owner_008DAAF0* o) {
    s32 motion = -1;
    if (o->i9E8 == 1 && o->i9FC == 1) {
        if (o->iA5C > 0 && o->iA5C > 3) {
            o->fA58 = o->f9F8;
        } else {
            o->fA58 -= o->fA54;
            if (o->fA58 <= 0.0f) {
                o->fA58 = o->f9F8;
                func_008D4910(o, 0x12);
                return;
            }
            if (o->fA58 < 1.5f) func_002F8B00(1.0f);
        }
        f32 dist = func_001F94F0(func_008D2AF0(o), o->v520);
        if (o->fA64 == 10.0f && dist <= *(f32*)(*(char**)(D_008732BC + 0x40) + 0xA4)) {
            func_008D4910(o, 0x13);
            return;
        }
    } else if (NZ_008DAAF0(o->iA5C)) {
        func_008D4910(o, 8);
    }
    CVector_ENM_NIGH d = func_008D2A00(*func_002F8B80(1.0f), o->v520);
    s32 r = func_008D2A30(o, d);
    s32 k;
    if (o->i9E8 != 1) {
        k = (s32)*(f32*)(func_002ED320() + 0x24);
    } else {
        k = (s32)*(f32*)(func_002ED320() + 0x94);
    }
    o->iA3C += func_008D2D30(o, o->iA3C, r, k);
    func_008D2DD0(o);
    func_002ED320();
    CVector_ENM_NIGH dir = func_008D2A00(o->vD10, o->v520);
    dir.y = 0.0f;
    f32 dl = Vec3_Normalize(dir);
    s32 b2 = 1;
    f32 len = func_001F93A0(d);
    s32 b1 = 0;
    if (func_008D2A10(o)) {
        s->i1C = 0;
        b1 = 1;
    }
    if (s->i1C == 0) {
        if ((func_008D4C40(o) == 0x17 || func_008D4C40(o) == 0x16) && func_008D4C70(o) >= 0.5f) {
            b1 = 1;
            s->i1C = b1;
        }
    }
    if (b1 || s->i8 == 0) {
        if (s->i8 == 4) {
            b2 = 1;
            motion = 0x15;
            s->i8 = b2;
        } else if (dl < 0.59999996f) {
            b2 = 1;
            motion = 0x15;
            s->i8 = b2;
        } else {
            f32 spd;
            f32 dp = func_001F96E0(o->vCE0, dir);
            if (dp > 0.7f) {
                s32 far;
                if (func_008D4C40(o) == 0x2A) {
                    if (len < func_002F94C0(o->iAA4)) {
                        far = 0;
                    } else {
                        far = 1;
                    }
                } else {
                    if (len > *(f32*)(func_002ED320() + 0x64)) {
                        far = 1;
                    } else {
                        far = 0;
                    }
                }
                if (far == 1) {
                    s->i8 = 3;
                    motion = 0x2A;
                    if (o->i9E8 != 1) {
                        spd = *(f32*)(func_002ED320() + 0x1C);
                    } else {
                        spd = *(f32*)(func_002ED320() + 0x8C);
                    }
                } else {
                    motion = 0x17;
                    if (o->i9E8 != 1) {
                        spd = *(f32*)(func_002ED320() + 0x10);
                    } else {
                        spd = *(f32*)(func_002ED320() + 0x80);
                    }
                }
            } else if (dp < -0.7f) {
                motion = 0x16;
                if (o->i9E8 != 1) {
                    spd = *(f32*)(func_002ED320() + 0x14);
                } else {
                    spd = *(f32*)(func_002ED320() + 0x84);
                }
            } else {
                CVector_ENM_NIGH c = func_008DB220(o->vCE0, dir);
                if (c.y > 0.0f) {
                    motion = 0x18;
                } else {
                    motion = 0x19;
                }
                if (o->i9E8 != 1) {
                    spd = *(f32*)(func_002ED320() + 0x18);
                } else {
                    spd = *(f32*)(func_002ED320() + 0x88);
                }
            }
            b2 = 0;
            s->i8 = 2;
            s->fC = spd;
        }
        s->f10 = dir.x;
        s->f14 = dir.z;
    } else {
        if (s->i8 != 1) {
            if (o->iAA4 == 0) {
                if (len < func_002F94C0(o->iAA4)) s->i8 = 4;
            } else if (dl < 0.48999998f) {
                s->i8 = 4;
            }
            b2 = 0;
            if (s->i8 == 3) {
                s->f10 = dir.x;
                s->f14 = dir.z;
            }
        }
    }
    if (b2 == 0) {
        o->fCC0 = s->f10 * s->fC;
        o->fCC8 = s->f14 * s->fC;
    } else {
        b2 = 1;
        o->fCC0 *= 0.8f;
        o->fCC8 *= 0.8f;
    }
    s->f4 += o->fA54;
    if (o->bA13 == 0) {
        if (s->f4 > 3.0f) func_008D4910(o, 1);
        return;
    }
    if (func_008D1100(o)) {
        func_008D2EE0(o, 0);
        func_008D4910(o, 0xD);
        return;
    }
    if (func_002F9570()) {
        func_008D4910(o, 0x13);
        func_008D2EE0(o, 0);
        return;
    }
    if (func_008D5020(o->a1070, o, 10.0f)) {
        func_008D4910(o, 2);
        return;
    }
    if (o->bA19) {
        func_008D4910(o, 8);
        return;
    } else {
        s32 doit = 0;
        if (o->sC00 == 0x15 && !b2) {
            doit = 1;
        } else if (o->sC00 != 0x15 && b2 == 1) {
            doit = 1;
        } else if (func_008D2A10(o)) {
            doit = 1;
        } else if (motion >= 0) {
            doit = 1;
        }
        if (doit) {
            func_008D1D70(o, motion, 0);
            if (func_008D2A10(o)) func_008D2A20(o);
        }
    }
}
