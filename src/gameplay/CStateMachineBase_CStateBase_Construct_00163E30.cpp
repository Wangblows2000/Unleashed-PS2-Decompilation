#include "common.h"
extern "C" void func_00166420(void* a, void* b, void* c);
class CStateMachineBase_CStateBase {
public:
    CStateMachineBase_CStateBase();
    virtual void v0();
    s32 f4, f8;
    s32 padc;
    u8 f10;
    char p0[3];
    s32 arr[3];
    u8 f20;
    char p1[7];
    char a28[16];
    char a38[16];
    s32 f48, f4c, f50, f54;
    u8 f58;
};
CStateMachineBase_CStateBase::CStateMachineBase_CStateBase() {
    char* b = (char*)this + 0x14;
    f4 = 0; f8 = 0; f10 = 0;
    for (u32 i = 0; i < 3; i++) { int j = i << 2; *(s32*)((int)b + j) = 0; }
    f20 = 0;
    s32 x, y, z, w;
    func_00166420(a28, &x, &y);
    func_00166420(a38, &z, &w);
    f48 = 0; f4c = 0; f50 = 0; f54 = 0; f58 = 0;
}
