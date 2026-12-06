#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" void sq_settop(void* p, int v);
extern "C" void func_001F46C0(void* d);
extern "C" int func_00223870(void);
extern "C" int func_001F4170(void* p, void* s, int n, int a, int b);
extern "C" void CreateFunction_InObject(void* d, void* s, void* f, void* n, int z);
extern "C" void func_001F4700(void* d, int f);
extern "C" void SquirrelObject_CopyConstruct(void* d, void* s);
extern "C" void func_000D42E0(void* d);
extern "C" void func_00223630();
extern "C" u8 D_007C5CE0[];
extern "C" int func_00224690(void* out, void* p, int a, int b) {
    char s[16];
    int old = func_00119AD0(p);
    func_001F46C0(s);
    if (func_001F4170(p, s, func_00223870(), a, b)) {
        char t[16];
        CreateFunction_InObject(t, s, (void*)func_00223630, D_007C5CE0, 0);
        func_001F4700(t, -1);
        char u[16];
        SquirrelObject_CopyConstruct(u, s);
        func_000D42E0(u);
        func_001F4700(u, -1);
    }
    sq_settop(p, old);
    SquirrelObject_CopyConstruct(out, s);
    func_001F4700(s, -1);
    return 0;
}
