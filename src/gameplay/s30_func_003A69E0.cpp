#include "common.h"
extern "C" char D_007F06B8[], D_007F0678[], D_007F06C0[], D_007F0688[], D_007F06D0[];
extern "C" char* D_00872F48;
extern "C" void func_00681230(void* buf, void* fmt, int n);
extern "C" int func_001ED7D0(void* a, int b, int c);
extern "C" void func_00218D20(int a, void* b, void* c, void* d);
struct S { char pad[0x86C]; int h; char pad2[0xA54 - 0x870]; int n; };
extern "C" void func_003A69E0(S* s) {
    char buf[0x20];
    int n = s->n;
    if (n < 0) n = 0;
    func_00681230(buf, D_007F06B8, n);
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        func_00218D20(s->h, D_007F0678, D_007F06C0, buf);
    } else {
        func_00218D20(s->h, D_007F0688, D_007F06D0, buf);
    }
}
