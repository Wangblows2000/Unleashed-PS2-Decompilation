/* w17: ENM_NIGH 0x008FA560, 224 bytes. Constructor with vtable pointers +0x1C/+0x48 written as a plain function; TENTATIVE roles. */
#include "common.h"
extern "C" u8 D_00867830[];
extern "C" u8 D_00867860[];
extern "C" u8 D_008678E0[];
extern "C" u8 D_00866548[];
extern "C" u32 D_00976AE8[];
extern "C" void EnmDarkFloat_Construct_ENM_NIGH(u8* self);
extern "C" void CStateMachineBase_Construct(void* p);
extern "C" void CLCube_ConstructByKind(void* p, s32 a, s32 b);
extern "C" void CVector_Construct50(void* p);
extern "C" void func_001F94C0(void* p);
extern "C" void func_002F37A0(void* p);
extern "C" void func_00406020(void* p);
extern "C" void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
extern "C" u8* EnmThunderFloat_Construct_ENM_NIGH(u8* self) {
    EnmDarkFloat_Construct_ENM_NIGH(self);
    *(void**)(self + 0x1C) = D_00867830;
    *(void**)(self + 0x48) = D_00867860;
    u8* m = self + 0xC14;
    self[0xC10] = 0;
    CStateMachineBase_Construct(m);
    *(void**)m = D_008678E0;
    CLCube_ConstructByKind(self + 0xC6C, 0, 1);
    *(u32*)(self + 0xC80) = 0;
    *(u32*)(self + 0xC8C) = 0;
    *(u32*)(self + 0xCE8) = 0;
    *(u32*)(self + 0xC84) = 0;
    *(u32*)(self + 0xC88) = 0;
    *(u32*)(self + 0xCE0) = 0;
    *(s32*)(self + 0xCE4) = -1;
    CVector_Construct50(self + 0xCF0);
    *(void**)(self + 0xD8C) = D_00866548;
    func_001F94C0(self + 0xD80);
    func_002F37A0(self + 0xD98);
    func_00406020(self + 0xD9C);
    *(u32*)self = D_00976AE8[0];
    func_0041BBA0(self + 0xA98, 9, *(s32*)(self + 0x9E4), 0);
    return self;
}
