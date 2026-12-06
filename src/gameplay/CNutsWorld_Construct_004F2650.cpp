#include "common.h"
extern "C" void func_002A34D0(void*);
extern "C" void func_002F69A0(void*);
extern "C" void func_002F6C00(void*);
extern "C" char D_0085D1A0[];
struct S { char p[8]; void* vt; int c; char q[0x10]; };
extern "C" S* CNutsWorld_Construct(char* s) {
    func_002A34D0(s);
    *(void**)(s + 8) = D_0085D1A0;
    *(int*)(s + 0xC) = 0;
    func_002F69A0(s + 0x10);
    *(f32*)(s + 0x30) = 1.0f;
    *(f32*)(s + 0x34) = 60000.0f;
    *(int*)(s + 0x38) = 0;
    *(int*)(s + 0x3C) = 0;
    *(int*)(s + 0x40) = 0;
    *(int*)(s + 0x54) = 0;
    *(int*)(s + 0x154) = 0;
    *(int*)(s + 0x158) = 0;
    *(int*)(s + 0x15C) = 0;
    *(int*)(s + 0x160) = 0;
    *(int*)(s + 0x164) = 0;
    *(int*)(s + 0x35C) = 0;
    func_002F6C00(s + 0x360);
    return (S*)s;
}
/* CNutsWorld_Construct was func_004F2650 (address 0x004F2650); evidence: analysis/naming/names.csv */
