#include "common.h"
struct D { u8 unk0[0x34]; s32 unk34; u8 pad[0x40 - 0x38]; u8 unk40[0xE0]; u8 unk120[16]; };
extern D* D_00872F48;
extern "C" void func_009877F0(void*);
extern "C" void func_00986D10(void*);
extern "C" void func_00986DB0(void*);
extern "C" void func_00986F40(void*);
extern "C" void func_00990790(void*);
extern "C" void func_009907A0(void*);
extern "C" void func_001ECC90(D*, s32);
extern "C" void func_001FA490(void*, void*);
extern "C" f32 func_001F7DE0();
extern "C" void func_001EE310(D*, f32);
extern "C" void func_0099AAB0(void* s) {
    func_009877F0(s);
    func_00986D10(s);
    func_00986DB0(s);
    func_00986F40(s);
    func_00990790(s);
    func_009907A0(s);
    D* d = D_00872F48;
    d->unk34 = 1;
    func_001ECC90(d, 0);
    func_001FA490(D_00872F48->unk40, D_00872F48->unk120);
    D* e = D_00872F48;
    func_001EE310(e, func_001F7DE0());
}
