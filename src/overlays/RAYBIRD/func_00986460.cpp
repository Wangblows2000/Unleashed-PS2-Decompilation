#include "common.h"
struct O { u8 unk0[0x4D0]; u8 unk4D0[0xC4]; s32 unk594; };
extern u8 D_0098D060[]; extern u8 D_0098D070[];
extern "C" void func_0039CCF0(s32, u8*, void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_00986460(void* s, O* o, s32 f) {
    u8 tmp[0x40];
    u8* n = f ? D_0098D060 : D_0098D070;
    func_0039CCF0(o->unk594, n, tmp, o->unk4D0);
    func_001FA490(s, tmp);
}
