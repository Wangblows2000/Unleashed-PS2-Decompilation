/* w17: ENM_NIGH 0x008E4160, 204 bytes. Constructor with vtable pointers +0x1C/+0x48 written as a plain function; TENTATIVE roles. */
#include "common.h"
extern "C" u8 D_00866D10[];
extern "C" u8 D_00866D40[];
extern "C" u8 D_00866DC0[];
extern "C" u8 D_00866548[];
extern "C" u32 D_009749F0[];
extern "C" void EnmDarkFloat_Construct_ENM_NIGH(u8* self);
extern "C" void CStateMachineBase_Construct(void* p);
extern "C" void CLCube_ConstructByKind(void* p, s32 a, s32 b);
extern "C" void func_001F94C0(void* p);
extern "C" void func_00406020(void* p);
extern "C" void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
extern "C" u8* EnmDarkFloatCannon_Construct_ENM_NIGH(u8* self) {
    EnmDarkFloat_Construct_ENM_NIGH(self);
    *(void**)(self + 0x1C) = D_00866D10;
    *(void**)(self + 0x48) = D_00866D40;
    u8* m = self + 0xC14;
    self[0xC10] = 0;
    CStateMachineBase_Construct(m);
    *(void**)m = D_00866DC0;
    CLCube_ConstructByKind(self + 0xC6C, 0, 1);
    *(u32*)(self + 0xC80) = 0;
    *(u32*)(self + 0xC8C) = 0;
    *(u32*)(self + 0xCE4) = 0;
    *(u32*)(self + 0xC84) = 0;
    *(u32*)(self + 0xC88) = 0;
    *(s32*)(self + 0xC90) = -1;
    *(void**)(self + 0xCFC) = D_00866548;
    func_001F94C0(self + 0xCF0);
    func_00406020(self + 0xD00);
    *(u32*)self = D_009749F0[0];
    func_0041BBA0(self + 0xA98, 0xA, *(s32*)(self + 0x9E4), 0);
    return self;
}
