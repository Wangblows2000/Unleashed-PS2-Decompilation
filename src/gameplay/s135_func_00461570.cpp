#include "common.h"
struct S135R { char pad[8]; void* f8; char pad2[0x8]; s32 f14; s32 f18; };
class UnkVirt_00461570 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a); };
extern s16 D_007FC1F0[];
extern "C" char D_007FC210[];
extern s32 D_00872F98;
extern "C" void* func_001F7D20(s32);
extern "C" S135R* func_000FDA10(void*, s32);
extern "C" s32 func_00682150(void*, void*);
extern "C" void func_00108D70(void*, s32, s32);
extern "C" UnkVirt_00461570* func_001090D0(void*, s32);
extern "C" void func_00215630(void*, s32);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_00461570(char* self) {
    void* s1 = func_001F7D20(D_007FC1F0[*(s32*)(self + 0x19C)]);
    if (func_00682150(func_000FDA10(func_000FDA10(s1, 3), 0)->f8, D_007FC210)) return;
    s32 s2 = func_000FDA10(func_000FDA10(s1, 3), 0)->f18;
    func_00108D70(self, func_000FDA10(func_000FDA10(s1, 3), 0)->f14, s2);
    func_00215630(func_001090D0(self, 0), 0);
    func_001090D0(self, 0)->v3(D_00872F98);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
