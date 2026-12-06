/* t73: ENM_NIGH 0x0094EE90, 1816 bytes. Per-frame state machine of a night enemy action (approach, attack
 * motion selection, recovery); motion ids and field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct P594_0094EE90 { char pad0[0x110]; f32 f110; };
struct Owner_0094EE90 {
    char pad0[0x520];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    P594_0094EE90* p594;
    char pad598[0x9EC - 0x598];
    f32 f9EC;
    char pad9F0[0xA54 - 0x9F0];
    s32 iA54;
    char padA58[0xA68 - 0xA58];
    f32 fA68;
    f32 fA6C;
    char padA70[0xCB0 - 0xA70];
    CVector_ENM_NIGH vCB0;
    CVector_ENM_NIGH vCC0;
    CVector_ENM_NIGH vCD0;
    char padCE0[0xD10 - 0xCE0];
    CVector_ENM_NIGH vD10;
    char padD20[0xD34 - 0xD20];
    s32 iD34;
    char padD38[0xD50 - 0xD38];
    f32 fD50;
    char padD54[0xD78 - 0xD54];
    s32 iD78;
    s32 iD7C;
    char padD80[0xD8C - 0xD80];
    s32 iD8C;
    char padD90[0xD9C - 0xD90];
    s32 iD9C;
    s32 iDA0;
    char padDA4[0x1060 - 0xDA4];
    s32 i1060;
    char pad1064[0x10C0 - 0x1064];
    s32 i10C0;
};
struct T_0094EE90 {
    char pad0[0x5C];
    f32 f5C;
    f32 f60;
    s32 state;
    s32 i68;
    s32 i6C;
    CVector_ENM_NIGH v70;
};
extern "C" {
extern f32 D_0087006C;
extern char D_0097FB78[];
extern char D_0097FB80[];
extern char D_0097FB88[];
extern char D_0097FBA8[];
extern char D_0097FBB8[];
extern char D_0097FBC0[];
Owner_0094EE90* func_00164070();
f32* func_00164090(T_0094EE90* s);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_001F93B0(const CVector_ENM_NIGH& v);
f32 func_001F93A0(const CVector_ENM_NIGH& v);
void Vec3_Normalize(CVector_ENM_NIGH& v);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_0039C0D0(P594_0094EE90* p);
void func_0039C070(P594_0094EE90* p, f32 f);
s32 func_00922910(Owner_0094EE90* o);
s32 func_00278A50(Owner_0094EE90* o);
s32 func_009229F0(Owner_0094EE90* o);
void func_0092AC70(Owner_0094EE90* o, const char* n);
void func_0092C160(Owner_0094EE90* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00922D30(Owner_0094EE90* o, s32 id, s32 f, s32 h);
char* func_002EF640();
s32 func_00921960(Owner_0094EE90* o, CVector_ENM_NIGH* v, f32 f);
s32 func_00922850(Owner_0094EE90* o, f32 f);
}
inline bool Far_0094EE90(Owner_0094EE90* o) { f32 r = func_0039C0D0(o->p594); return o->p594->f110 > r - 10.0f; }
extern "C" void EnmFireMaster_CStateDamage_vfunc05_ENM_NIGH(T_0094EE90* s) {
    Owner_0094EE90* o = func_00164070();
    f32 dt = D_0087006C * *func_00164090(s);
    if (o->iD78) {
        o->vCD0.x *= 0.9f;
        o->vCD0.z *= 0.9f;
    }
    s32 st = s->state;
    if (st == 0) {
        switch (o->iA54) {
        case 0:
            if (s->i6C) {
                s->f5C += dt;
                CVector_ENM_NIGH d = func_008D2A00(o->v520, s->v70);
                d.y = 0.0f;
                f32 r = o->fA68;
                if (s->f5C > 1.0f || func_001F93B0(d) >= r * r) s->i6C = 0;
            }
            if (s->i6C) {
                CVector_ENM_NIGH w(o->vCD0);
                w.y = 0.0f;
                Vec3_Normalize(w);
                o->vCD0.x = w.x * o->fA6C;
                o->vCD0.z = w.z * o->fA6C;
            } else if (Far_0094EE90(o) || func_00922910(o)) {
                s->state = 100;
            }
            break;
        case 1: {
            CVector_ENM_NIGH v(o->vCD0);
            v.y = 0.0f;
            f32 len = func_001F93A0(v);
            s->f5C += dt;
            if (s->i68 == 0) {
                if (s->f5C > 0.4f && len >= 10.0f && func_00278A50(o) && func_009229F0(o)) s->i68 = 1;
            }
            if (s->f5C > 1.5f) {
                if (func_00278A50(o)) {
                    if (o->iD9C) {
                        o->iD34 = 2;
                        if (o->i1060 < 2 && o->i10C0 == 0) o->iD34 = 4;
                        o->iDA0 = 0;
                        func_0092AC70(o, D_0097FBA8);
                        break;
                    }
                } else {
                    o->iD8C = 1;
                    func_0092AC70(o, D_0097FBB8);
                    break;
                }
            }
            if (o->iD78) {
                func_00922D30(o, 0x81CAE, 0, -1);
                if (func_001F96E0(o->vD10, o->vCB0) > 0.0f) {
                    func_0092C160(o, 0x11, 0, 1, 0, 1.0f);
                } else {
                    func_0092C160(o, 0x13, 0, 1, 0, 1.0f);
                }
                func_0039C070(o->p594, 15.0f);
                s->f5C = 0.0f;
                s->state = 1;
            }
            break;
        }
        case 2:
            if (o->vCD0.y < 0.0f || o->iD78) {
                func_0092C160(o, 0, 0, 1, 0, 1.0f);
                s->state = 10;
            }
            break;
        case 3:
            if (Far_0094EE90(o)) {
                func_0092AC70(o, D_0097FBC0);
                return;
            }
            break;
        case 4:
        default:
            s->state = 10;
            break;
        }
    } else if (st == 1) {
        if (func_00922910(o)) {
            if (func_00278A50(o)) {
                func_0092C160(o, 0x14, 1, 0, 0, 0.2f);
                s->state = 2;
            } else {
                func_0092AC70(o, D_0097FBB8);
            }
        }
    } else if (st == 2) {
        s->f5C += dt;
        if (s->f5C > 1.0f) {
            func_0092C160(o, 0x27, 0, 0, 0, 0.2f);
            s->state = 3;
        }
    } else if (st == 3) {
        if (Far_0094EE90(o)) s->state = 100;
    } else if (st == 10) {
        if (func_00922910(o)) {
            func_0092C160(o, 1, 1, 1, 0, 1.0f);
            s->state = 11;
        }
    } else if (st == 11) {
        s->f5C += dt;
        if (s->f5C > 0.4f) {
            if (func_00278A50(o)) {
                if (o->iD9C) {
                    o->iD34 = 2;
                    if (o->i1060 < 2 && o->i10C0 == 0) o->iD34 = 4;
                    o->iDA0 = 0;
                    func_0092AC70(o, D_0097FBA8);
                    return;
                }
            } else {
                o->iD8C = 1;
                func_0092AC70(o, D_0097FBB8);
                return;
            }
        }
        if (o->iD78) {
            if (o->iA54 == 4) {
                func_00922D30(o, 0xA1CAE, 0, -1);
            } else {
                func_00922D30(o, 0x81CAE, 0, -1);
            }
            func_0092C160(o, 0x13, 0, 1, 0, 1.0f);
            func_0039C070(o->p594, s->f60);
            s->state = 1;
        }
    } else if (st == 100) {
        if (func_00921960(o, &o->vCC0, *(f32*)(func_002EF640() + 0x1C)) == 1) {
            func_0092AC70(o, D_0097FB88);
            return;
        }
        if (func_00922850(o, o->f9EC)) {
            func_0092AC70(o, D_0097FB80);
            return;
        }
        func_0092AC70(o, D_0097FB78);
        return;
    }
    if (o->iD7C && !o->iD78) o->fD50 = 30.0f;
}
