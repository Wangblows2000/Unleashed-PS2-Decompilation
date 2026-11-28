#include "common.h"
struct O { u8 unk0[0x4D0]; u8 unk4D0[0xC4]; s32 unk594; };
extern u8 D_007C2DE0[];
extern s32 D_0099D230[];
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_0039CCF0(s32, s32, void*, void*);
extern "C" void func_001F9D00(void*, void*);
extern "C" void func_009879F0(void* d, O* o, s32 i) {
    u8 tmp[0x40];
    func_001FA490(tmp, D_007C2DE0);
    func_0039CCF0(o->unk594, D_0099D230[i], tmp, o->unk4D0);
    func_001F9D00(d, tmp);
}
