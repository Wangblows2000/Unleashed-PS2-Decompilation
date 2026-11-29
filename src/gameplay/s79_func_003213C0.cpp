#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void func_001F46C0(void*);
extern "C" int func_001F4170(void*, void*, void*, int, int);
extern "C" void func_001F4770(void*, void*);
extern "C" void func_000D42E0(void*);
extern "C" void func_001F4700(void*, int);
extern "C" void func_00119AE0(void*, int);
extern "C" char D_00320B90[];
extern "C" int func_003213C0(void* out, void* h, int a, int b) {
    char t[0x10];
    char u[0x10];
    int s = func_00119AD0(h);
    func_001F46C0(t);
    if (func_001F4170(h, t, D_00320B90, a, b)) {
        func_001F4770(u, t);
        func_000D42E0(u);
        func_001F4700(u, -1);
    }
    func_00119AE0(h, s);
    func_001F4770(out, t);
    func_001F4700(t, -1);
    return 0;
}
