/* t73: ENM_NIGH 0x0096F690, 1696 bytes. Per-frame state machine of a night enemy action (approach, jump
 * motion selection, landing); motion ids and field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct P594_0096F690 { char pad0[0x128]; s32 i128; };
struct Owner_0096F690 {
    char pad0[0x520];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    P594_0096F690* p594;
    char pad598[0xA0C - 0x598];
    s32 iA0C;
    s32 iA10;
    char padA14[0xA24 - 0xA14];
    s32 iA24;
    char padA28[0xA50 - 0xA28];
    CVector_ENM_NIGH vA50;
    char padA60[0xA70 - 0xA60];
    CVector_ENM_NIGH vA70;
    char padA80[0xAA0 - 0xA80];
    CVector_ENM_NIGH vAA0;
    char padAB0[0xAC4 - 0xAB0];
    f32 fAC4;
    char padAC8[0xC64 - 0xAC8];
    s32 iC64;
    char padC68[0xC78 - 0xC68];
    f32 fC78;
    f32 fC7C;
};
struct T_0096F690 {
    char pad0[0x5C];
    f32 f5C;
    s32 state;
    s32 i64;
    s32 i68;
    char pad6C[0x74 - 0x6C];
    f32 f74;
    char pad78[0x80 - 0x78];
    s32 i80;
    char pad84[0x90 - 0x84];
    CVector_ENM_NIGH v90;
};
extern "C" {
extern f32 D_0087006C;
extern f32 D_008705D8;
extern char D_00982620[];
extern char D_00982638[];
extern char D_00982640[];
Owner_0096F690* func_00164070();
f32* func_00164090(T_0096F690* s);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_001F93B0(const CVector_ENM_NIGH& v);
f32 func_001F93A0(const CVector_ENM_NIGH& v);
void Vec3_Normalize(CVector_ENM_NIGH& v);
void func_001F94D0(CVector_ENM_NIGH& v, f32 f);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_0039CC40(P594_0096F690* p);
s32 func_00278A50(Owner_0096F690* o);
s32 func_00969840(Owner_0096F690* o);
s32 func_0096A110(Owner_0096F690* o);
s32 func_0096A550(Owner_0096F690* o, CVector_ENM_NIGH v);
void func_00968ED0(Owner_0096F690* o, const char* n);
void func_00969BF0(Owner_0096F690* o, s32 a, s32 b, s32 c, f32 f);
void func_00969D60(Owner_0096F690* o, s32 id, s32 f);
}
extern "C" void EnmSpooky_CStateDamage_vfunc05_ENM_NIGH(T_0096F690* s) {
    s32 flag;
    Owner_0096F690* o = func_00164070();
    f32 dt = D_0087006C * *func_00164090(s);
    flag = 0;
    if (o->iA10) {
        o->vA70.x *= 0.9f;
        o->vA70.z *= 0.9f;
    }
    CVector_ENM_NIGH h(o->vA70);
    h.y = 0.0f;
    f32 len = func_001F93A0(h);
    s32 st = s->state;
    if (st == 0) {
        switch (o->iC64) {
        case 0:
            if (s->i80) {
                s->f5C += dt;
                CVector_ENM_NIGH d = func_008D2A00(o->v520, s->v90);
                d.y = 0.0f;
                f32 r = o->fC78;
                if (s->f5C > 1.0f || func_001F93B0(d) >= r * r) s->i80 = 0;
            }
            if (s->i80) {
                CVector_ENM_NIGH w(o->vA70);
                w.y = 0.0f;
                Vec3_Normalize(w);
                o->vA70.x = w.x * o->fC7C;
                o->vA70.z = w.z * o->fC7C;
            } else if (func_00969840(o)) {
                flag = 1;
            }
            break;
        case 1:
            s->f5C += dt;
            if (s->i64 == 0) {
                if (s->f5C > 0.4f && len >= 10.0f && func_0096A110(o)) s->i64 = 1;
            }
            if (func_00278A50(o)) {
                if (s->i68 == 0) {
                    if (s->f74 > o->v520.y) {
                        if (!func_0096A550(o, o->v520)) {
                            func_001F94D0(o->vA70, D_008705D8);
                            if (func_001F96E0(o->vAA0, o->vA50) > 0.0f) {
                                func_00969BF0(o, 0x16, 0, 1, 1.0f);
                            } else {
                                func_00969BF0(o, 0x15, 0, 1, 1.0f);
                            }
                            s->state = 2;
                        } else {
                            s->i68 = 1;
                        }
                    }
                }
            } else {
                flag = 1;
            }
            if (o->iA10) {
                func_00969D60(o, 0x81CAE, 0);
                if (func_001F96E0(o->vAA0, o->vA50) > 0.0f) {
                    func_00969BF0(o, 0xA, 1, 1, 1.0f);
                } else {
                    func_00969BF0(o, 9, 1, 1, 1.0f);
                }
                if (func_00278A50(o)) {
                    s->state = 3;
                } else {
                    flag = 1;
                }
            }
            break;
        case 3:
            if (func_00969840(o)) {
                func_00968ED0(o, D_00982638);
                return;
            }
            break;
        case 2:
        case 4:
        default:
            s->state = 1;
            break;
        }
    } else if (st == 1) {
        if (func_00278A50(o)) {
            if (s->i68 == 0) {
                if (s->f74 - 2.0f > o->v520.y) {
                    if (!func_0096A550(o, o->v520)) {
                        func_001F94D0(o->vA70, 0.5f);
                        o->iA0C = 0;
                        if (func_001F96E0(o->vAA0, o->vA50) > 0.0f) {
                            func_00969BF0(o, 0x16, 0, 0, 0.2f);
                        } else {
                            func_00969BF0(o, 0x15, 0, 0, 0.2f);
                        }
                        s->state = 2;
                    } else {
                        s->i68 = 1;
                    }
                }
            }
        } else {
            flag = 1;
        }
        if (o->iA10) {
            if (o->iC64 == 4) {
                func_00969D60(o, 0xA1CAE, 0);
            } else {
                func_00969D60(o, 0x81CAE, 0);
            }
            if (func_001F96E0(o->vAA0, o->vA50) > 0.0f) {
                func_00969BF0(o, 0xA, 1, 1, 1.0f);
            } else {
                func_00969BF0(o, 9, 1, 1, 1.0f);
            }
            if (func_00278A50(o)) {
                s->state = 3;
            } else {
                flag = 1;
            }
        }
    } else if (st == 2) {
        if (func_00969840(o)) flag = 1;
    } else if (st == 3) {
        if (o->p594->i128 >= 2) {
            if (func_0039CC40(o->p594) == 10) {
                func_00969BF0(o, 0x16, 0, 0, 0.2f);
            } else {
                func_00969BF0(o, 0x15, 0, 0, 0.2f);
            }
            s->state = 2;
        }
    }
    if (flag) {
        if (func_00278A50(o)) {
            o->iA0C = 0;
            func_00968ED0(o, D_00982620);
            return;
        }
        func_00968ED0(o, D_00982640);
    }
    if (o->iA24 && !o->iA10) o->fAC4 = 30.0f;
}
