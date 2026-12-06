#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct CC_001FE690 { u32 w[4]; CC_001FE690(); };
struct CC_001FE9D0 { u32 w[4]; CC_001FE9D0(s32, s32); };
extern "C" u8 D_00852C30[];
extern "C" u8 D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" f32 D_007C2DB0[];
extern "C" f32 D_007C2DB4[];
extern "C" f32 D_007C2DB8[];
extern "C" f32 D_007C2DBC[];
extern "C" void CPyramidBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" void CBoxCastColumn_Construct(void*);
extern "C" C_0084A2C0 func_000DB420(void*, const void*);
extern "C" void* func_001FEE70(const CC_001FE690&, const CC_001FE9D0&);
struct O_002BE860 {
    char p0[0x124]; void* u124; void* vt128; char p12C[4];
    char m130[0xC]; void* vt13C; f32 q140, q144, q148, q14C;
    char m150[0xC]; void* vt15C; char m160[0xC]; void* vt16C;
    s32 u170, u174, u178, u17C, u180; char p184[0xC]; char m190[4];
};
extern "C" O_002BE860* CVector_Construct42(O_002BE860* s) {
    CPyramidBase_Construct(s);
    s->vt128 = D_00852C30;
    s->vt13C = D_0084A2C0;
    func_001F94C0(s->m130);
    s->vt15C = D_0084A2C0;
    func_001F94C0(s->m150);
    s->vt16C = D_0084A2C0;
    func_001F94C0(s->m160);
    CBoxCastColumn_Construct(s->m190);
    func_000DB420(s->m130, D_007C2DD0);
    s->q140 = D_007C2DB0[0];
    s->q144 = D_007C2DB4[0];
    s->q148 = D_007C2DB8[0];
    s->q14C = D_007C2DBC[0];
    func_000DB420(s->m150, D_007C2DD0);
    func_000DB420(s->m160, D_007C2DD0);
    s->u170 = 0;
    s->u174 = 0;
    s->u178 = 0;
    s->u180 = 0;
    s->u124 = func_001FEE70(CC_001FE690(), CC_001FE9D0(0xB, 8));
    return s;
}
/* CVector_Construct42 was func_002BE860 (address 0x002BE860); evidence: analysis/naming/names.csv */
