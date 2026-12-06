#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Anim { u8 p0[0x110]; f32 f110; u8 p114[0x128 - 0x114]; s32 i128; };
struct O {
    u8 p0[0x520];
    u8 m520[0x594 - 0x520];
    Anim* p594;
    u8 p598[0x9E8 - 0x598];
    s32 i9E8;
    u8 p9EC[0xA50 - 0x9EC];
    u8 mA50[0xA70 - 0xA50];
    f32 fA70;
    f32 fA74;
    f32 fA78;
};
struct Prm { u8 p0[0x1C]; f32 f1C; };
struct T { u8 p0[0x5C]; s32 i5C; s32 i60; s32 i64; };
extern "C" {
extern char D_00982618[];
extern u8 D_007C2DD0[];
O* func_00164070(void* p);
s32 func_002F9570();
void func_00968ED0(O* o, const char* n);
f32 func_00969DE0(O* o, s32 a);
CVector_ENM_NIGH func_008D0250(const void* a, const void* b);
void func_00969BF0(O* o, s32 a, s32 b, s32 c, f32 k);
s32 func_00680488();
void func_00969D60(O* o, s32 a, s32 b);
Prm* func_002EE8F0();
Prm* func_002EE740();
CVector_ENM_NIGH func_009691D0(O* o, s32 a);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const void* b);
void func_00969990(O* o, const CVector_ENM_NIGH& v, s32 n);
CVector_ENM_NIGH func_008D29C0(const void* p);
s32 func_00969840(O* o);
}
extern "C" void EnmSpooky_CStateEvilDie_vfunc05_ENM_NIGH(T* self) {
    O* o = func_00164070(self);
    if (!func_002F9570()) {
        func_00968ED0(o, D_00982618);
        return;
    }
    if (self->i5C == 0) {
        if (func_00969DE0(o, 0) > 8.0f) {
            func_008D0250(&o->fA70, D_007C2DD0);
            func_00969BF0(o, 0xB, 1, 0, 0.2f);
            self->i5C = 1;
            return;
        }
        f32 r = o->p594->f110;
        s32 id = o->p594->i128;
        r = r / 30.0f;
        if (self->i64 != id) {
            self->i64 = id;
            self->i60 = 0;
        }
        f32 tab[2] = { 0.25f, 0.5f };
        if (self->i60 != 2) {
            if (!(r < tab[self->i60])) {
                if ((s32)(2.0f * (4.656613e-10f * (f32)func_00680488())) == 0) {
                    func_00969D60(o, 0x37AE, 0);
                }
                self->i60++;
            }
        }
        s32 n;
        if (o->i9E8) {
            n = (s32)func_002EE8F0()->f1C;
        } else {
            n = (s32)func_002EE740()->f1C;
        }
        func_00969990(o, func_008D2A00(func_009691D0(o, 0), o->m520), n);
        CVector_ENM_NIGH v = func_008D29C0(o->mA50);
        o->fA70 = 0.5f * v.x;
        o->fA78 = 0.5f * v.z;
    } else if (self->i5C == 1) {
        if (!func_00969840(o)) return;
        if (o->i9E8 == 0) {
            func_00969990(o, func_008D2A00(func_009691D0(o, 0), o->m520), (s32)func_002EE740()->f1C);
        } else {
            func_00969990(o, func_008D2A00(func_009691D0(o, 0), o->m520), (s32)func_002EE8F0()->f1C);
        }
    }
}
