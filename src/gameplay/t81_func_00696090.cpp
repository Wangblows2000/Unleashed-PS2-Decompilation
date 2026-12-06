#include "common.h"
extern "C" {
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_008B40F0[];
extern u8 D_00861FA0[];
extern u8 D_00861FD0[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void* func_000E5540(void* m, s32 n);
}
static inline void* Mgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008B40F0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct P { s32 w[14]; };
struct O {
    u8 p0[0x1C]; void* vt1C; u8 p20[0x48 - 0x20]; void* vt48; u8 p4C[0xC0 - 0x4C]; u8 mC0[0x170 - 0xC0];
    P prm; s32 u1A8;
};
extern "C" void Gimmick_Construct2(O* o, P* p, void* r);
extern "C" void func_00696240(O* o);
extern "C" C_0084A2C0 func_001F9D00(void* m);
extern "C" void func_001F80F0(O* o, const C_0084A2C0& v);
extern "C" O* GimCommonCollision_Construct(O* o, P* p) {
    Gimmick_Construct2(o, p, func_000E5540(Mgr(), 8));
    *(void**)&o->vt1C = D_00861FA0;
    *(void**)&o->vt48 = D_00861FD0;
    o->prm = *p;
    o->u1A8 = 0;
    func_00696240(o);
    func_001F80F0(o, func_001F9D00(o->mC0));
    return o;
}
/* GimCommonCollision_Construct was func_00696090 (address 0x00696090); evidence: analysis/naming/names.csv */
