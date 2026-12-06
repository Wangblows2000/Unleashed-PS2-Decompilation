/* t12: ENM_NIGH 0x0090DF30, 152 bytes. State enter: reset state fields, reset the owner's sub-object at +0xC78, update the vector at +0xD00 from a table, clear +0xD7C and request mode 3; roles TENTATIVE. */
#include "common.h"
class CVector_ENM_NIGH { public: f32 x, y, z; virtual ~CVector_ENM_NIGH() {} };

extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070(void* s);
extern "C" void func_002F37D0(u8* p);
extern "C" CVector_ENM_NIGH func_008D0250(u8* v, void* t);
extern "C" void func_00909EB0(u8* o, s32 mode, s32 b, s32 c, f32 f);
extern "C" void EnmBigMother_CStateAttack_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x64) = 0;
    *(s32*)(self + 0x68) = 0;
    *(s32*)(self + 0x5C) = 10;
    *(s32*)(self + 0x70) = 0;
    *(s32*)(self + 0x74) = 1;
    *(f32*)(self + 0x6C) = 0.2f;
    func_002F37D0(o + 0xC78);
    func_008D0250(o + 0xD00, D_007C2DD0);
    *(s32*)(o + 0xD7C) = 0;
    func_00909EB0(o, 3, 0, 0, 0.2f);
}
