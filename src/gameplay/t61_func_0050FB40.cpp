#include "common.h"
extern "C" const s32 D_008160E0[];
extern "C" const s32 D_008160F8[];
extern "C" const s32 D_00816110[];
extern "C" const s32 D_00816128[];
extern "C" const s32 D_00816140[];
extern "C" const s32 D_00816298[];
extern "C" const s32 D_008162B8[];
extern "C" void func_00514430(void* p, s32 v);
struct S { char pad[0x156]; u8 b156; char pad2[0x6B0 - 0x157]; char o6B0[4]; };
extern "C" void func_0050FB40(S* s) {
    func_00514430(s->o6B0, D_008160E0[0]);
    func_00514430(s->o6B0, D_008160F8[0]);
    func_00514430(s->o6B0, D_00816110[0]);
    func_00514430(s->o6B0, D_00816128[0]);
    func_00514430(s->o6B0, D_00816140[0]);
    func_00514430(s->o6B0, D_00816298[0]);
    func_00514430(s->o6B0, D_008162B8[0]);
    s->b156 = 3;
}
