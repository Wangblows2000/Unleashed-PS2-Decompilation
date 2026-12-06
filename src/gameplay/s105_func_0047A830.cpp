#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void BasicString_AssignCStr(void* p, void* q);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" char D_007FDE50[];
extern "C" char D_007C2DD0[];
extern "C" void func_0047A830(char* self) {
    BasicString_AssignCStr(self + 0x428, D_007FDE50);
    s32 i = 0;
    do {
        *(s32*)(self + i * 4 + 0x434) = -1;
        *(u8*)(self + i + 0x440) = 0;
        BasicString_AssignCStr(self + i * 12 + 0x444, D_007FDE50);
        func_000DB420(self + i * 16 + 0x470, D_007C2DD0);
        i++;
    } while (i < 3);
}
