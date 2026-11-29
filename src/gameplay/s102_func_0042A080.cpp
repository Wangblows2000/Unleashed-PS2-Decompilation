#include "common.h"
class B { public: char pad[0x1C]; virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14(); virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19(); virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24(); virtual int v25(); virtual int v26(); virtual int v27(); virtual int v28(); virtual int v29(); virtual int v30(); virtual int v31(); virtual int v32(); virtual int v33(); virtual int v34(); char pad2[0x1A4]; };
struct R { char pad[0x14]; int f; };
extern "C" void* func_001F7D20(int a);
extern "C" R* func_000FDA10(void* a, int b);
extern "C" void func_003D7B70(void* a, int b, int c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003D7F10(void* a, void* b, int c);
extern "C" void func_003D8080(void* a, int b, int c);
extern "C" void func_003D82B0(void* a, int b);
extern "C" void func_003D8320(void* a, f32 b);
extern "C" void func_0042A080(B* t) {
    char* c = (char*)t;
    void* s = func_001F7D20(t->v34());
    func_003D7B70(c + 0x1C0, func_000FDA10(func_000FDA10(s, 0), 0)->f, 1);
    func_000DA540(c + 0x1E0, c + 0x1C0, func_000FDA10(s, 1));
    func_003D7F10(c + 0x210, c + 0x1C0, 1);
    func_003D8080(c + 0x210, 0, func_000FDA10(func_000FDA10(s, 2), 0)->f);
    func_003D82B0(c + 0x210, 0);
    func_003D8320(c + 0x210, 0.0f);
}
