#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct O { char pad0[0x9EC]; f32 f9EC; char pad1[0xCD0 - 0x9F0]; char mCD0[0x10]; };
struct G { char pad[0xC]; f32 fC; char pad1[4]; f32 f14; char pad2[8]; f32 f20; };
extern "C" {
extern u8 D_007C2DD0[];
extern u8 D_00980648[];
extern u8 D_00980658[];
O* func_00164070();
void func_00164090(void* self);
G* func_002EF490();
void func_00921750(O* o, const CVector_ENM_NIGH* v, s32 n, f32 f);
s32 func_00921960(O* o, const CVector_ENM_NIGH* v, f32 f);
s32 func_00922850(O* o, f32 f);
void func_00932160(O* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00931600(O* o, void* s);
}
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" CVector_ENM_NIGH func_00922820(O* o);
extern "C" void EnmThunderMaster_CStateChase_vfunc05_ENM_NIGH(void* self) {
    s32 n;
    O* o = func_00164070();
    func_00164090(self);
    n = (s32)func_002EF490()->f14;
    f32 f = func_002EF490()->fC;
    CVector_ENM_NIGH v = func_00922820(o);
    func_00921750(o, &v, n, f);
    if (!func_00921960(o, &v, func_002EF490()->f20)) {
        func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
        func_008D0250(o->mCD0, D_007C2DD0);
        func_00931600(o, D_00980658);
        return;
    }
    if (!func_00922850(o, o->f9EC)) {
        func_00931600(o, D_00980648);
        return;
    }
}
