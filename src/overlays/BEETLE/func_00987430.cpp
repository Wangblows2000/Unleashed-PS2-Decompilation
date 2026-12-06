#include "common.h"
struct CVector_BEETLE {
    u32 unk0[3];
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct Q { u8 b[0x40]; };
extern u8 D_009979C0[];
extern u8 D_009979D0[];
extern u8 D_009979E0[];
extern u8 D_009979F0[];
extern u8 D_00997A00[];
extern u8 D_00997A10[];
extern u8 D_00997A20[];
extern u8 D_00997A30[];
extern u8 D_00997A40[];
extern u8 D_00997A50[];
extern u8 D_00997A60[];
extern u8 D_00997A70[];
extern u8 D_00997A80[];
extern u8 D_00997A90[];
struct M { u8 u0[0x594]; s32 u594; };
struct O { u8 u0[0x4D0]; u8 u4D0[0xC4]; M* u594; };
extern "C" void func_0039CCF0(M*, void*, Q*, void*);
extern "C" CVector_BEETLE func_001F9D00(const Q&);
extern "C" CVector_BEETLE func_00984AF0(s32, const CVector_BEETLE&);
extern "C" void func_00987430(O* s, s32 a, s32 i) {
    void* tbl[14] = { D_009979C0, D_009979D0, D_009979E0, D_009979F0, D_00997A00, D_00997A10, D_00997A20, D_00997A30, D_00997A40, D_00997A50, D_00997A60, D_00997A70, D_00997A80, D_00997A90 };
    Q q;
    func_0039CCF0(s->u594, tbl[i], &q, s->u4D0);
    CVector_BEETLE t = func_001F9D00(q);
    func_00984AF0(a, t);
}
