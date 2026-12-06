#include "common.h"
struct C_00866548 {
    f32 x; f32 y; f32 z;
    virtual ~C_00866548() {}
};
struct O {
    u8 pad0[0x520];
    C_00866548 v520;
    u8 pad530[0xA50 - 0x530];
    s32 fA50;
    u8 padA54[0xA70 - 0xA54];
    C_00866548 vA70;
    u8 padA80[0xA90 - 0xA80];
    C_00866548 vA90;
    u8 padAA0[0xAFC - 0xAA0];
    f32 fAFC;
    u8 padB00[0xB0C - 0xB00];
    s32 fB0C;
    u8 padB10[0xBB0 - 0xB10];
    u8 mBB0[0x10];
};
struct St {
    u8 pad0[0x70];
    f32 f70;
    s32 f74;
    u8 pad78[4];
    s32 f7C;
    u8 pad80[4];
    s32 f84;
};
struct G { u8 pad[0xC]; f32 fC; };
extern "C" {
extern u8 D_007C2DD0[];
O* func_00164070(St* st);
void func_002F37D0(void* p);
void func_008F1B70(O* o);
void func_008F1960(O* o, s32 a, s32 b, s32 c, f32 t);
void func_008F1760(O* o, s32 a);
void func_008F1B80(O* o, s32 a);
G* func_002EE230();
}
extern "C" C_00866548 func_008D0250(C_00866548* a, const C_00866548& b);
extern "C" C_00866548 func_008F0CC0(O* o);
extern "C" C_00866548 func_008D2A00(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_008D29B0(const C_00866548& a, f32 s);
extern "C" C_00866548 func_008D29C0(const C_00866548& a);
extern "C" f32 Vec3_Normalize(C_00866548* v);
extern "C" void EnmKillerBee_CStateAttack_vfunc04_ENM_NIGH(St* st) {
    O* o = func_00164070(st);
    st->f84 = 0;
    func_008D0250(&o->vA90, *(C_00866548*)D_007C2DD0);
    func_002F37D0(o->mBB0);
    func_008F1B70(o);
    if (o->fB0C == 1) {
        func_008F1960(o, 0, 0, 0, 0.2f);
        C_00866548 w = func_008D2A00(func_008F0CC0(o), o->v520);
        st->f70 = Vec3_Normalize(&w);
        if (st->f70 > 3.0f) {
            o->vA90.x = 6.0f * o->vA70.x;
            o->vA90.z = 6.0f * o->vA70.z;
        } else {
            u32 n = 1;
            if (!(2.0f < st->f70)) n = 0;
            f32 s = n;
            if (s < 3.0f) {
                o->vA90.x = 4.0f * o->vA70.x;
                o->vA90.z = 4.0f * o->vA70.z;
            } else {
                o->vA90.x = 3.0f * o->vA70.x;
                o->vA90.z = 3.0f * o->vA70.z;
            }
        }
        func_008F1760(o, 2);
        func_008F1B80(o, 0x235AE);
        st->f7C = 0;
    } else if (o->fB0C == 2) {
        func_008F1960(o, 1, 0, 0, 0.2f);
        func_008D0250(&o->vA90, func_008D29C0(func_008D29B0(o->vA70, func_002EE230()->fC)));
        o->fA50 = 1;
        func_008F1760(o, 1);
        o->fAFC = 2.0f;
        st->f74 = 0;
        st->f7C = 2;
    }
}
