#include "common.h"
struct E {
    char pad0[0x8];
    u64 f8;
    char pad10[0x100 - 0x10];
    u64 f100;
    u64 f108;
    u64 f110;
    u64 f118;
    char pad120[0x160 - 0x120];
};
extern "C" E D_008A4350[];
extern "C" u64 D_0076BB00[];
extern "C" u64 D_0076BAF0[];
extern "C" void func_005380D0(int i);
extern "C" int func_00539450(u8* p, int n) {
    if (!p) return -1;
    u8 i = n;
    E* e = &D_008A4350[i];
    e->f100 = *(u64*)(p + 0x30);
    D_008A4350[i].f108 = D_0076BB00[i];
    e->f110 = *(u64*)(p + 0x38);
    D_008A4350[i].f118 = D_0076BAF0[i];
    D_008A4350[i].f8 = 0x3F;
    func_005380D0(n);
    return 0;
}
