#include "common.h"
extern "C" char D_00814450[];
extern "C" const f32 D_00767E50[];
extern "C" const f32 D_00767E54[];
extern "C" const f32 D_00767E58[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
struct Ent {
    char pad0[4];
    void* x4;
    void* x8;
    void* xC;
    char pad10[0x50 - 0x10];
    u8 x50;
    char pad51[0x58 - 0x51];
    char o58[0x70 - 0x58];
};
struct T4EBED0 {
    char pad0[0x30];
    Ent e[8];
    char pad[0x7B8 - 0x3B0];
    f32 x7B8, x7BC, x7C0;
};
extern "C" void func_004EBED0(T4EBED0* s)
{
    for (s32 i = 0; i < 8; i++) {
        Ent* e = &s->e[i];
        if (e->x50) {
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(e->o58, e->x8, D_00814450, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(e->o58, e->x4, D_00814450, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(e->o58, e->xC, D_00814450, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
        }
    }
    s->x7B8 = D_00767E50[0];
    s->x7BC = D_00767E54[0];
    s->x7C0 = D_00767E58[0];
}
