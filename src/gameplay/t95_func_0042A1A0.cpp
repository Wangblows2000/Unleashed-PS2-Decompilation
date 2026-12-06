#include "common.h"
class B { public: char pad[0x1C]; virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14(); virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19(); virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24(); virtual int v25(); virtual int v26(); virtual int v27(); virtual int v28(); virtual int v29(); virtual int v30(); virtual int v31(); virtual int v32(); virtual int v33(); virtual int v34(); };
class UnkVirt_0042A1A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
struct R { char pad[0x14]; int a; int b; };
struct T { char b[16]; };
extern "C" int D_00872FA0;
extern "C" void* func_001F7D20(int a);
extern "C" R* func_000FDA10(void* a, int b);
extern "C" void func_00108D70(void* a, int b, int c);
extern "C" void func_00109110(void* a, int b, int c);
extern "C" UnkVirt_0042A1A0* func_001090D0(void* a, int n);
extern "C" UnkVirt_0042A1A0* func_00109540(void* a, int n);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_001FE260(void* a, void* b);
extern "C" T* func_001FE690(T* o);
extern "C" T* Bitset128_ConstructWithBit(T* o, int n);
extern "C" void* func_001FEE70(T* a, T* b);
extern "C" void func_0042A1A0(B* t) {
    char* c = (char*)t;
    T t50, t40;
    void* s = func_001F7D20(t->v34());
    int b = func_000FDA10(func_000FDA10(s, 3), 0)->b;
    func_00108D70(t, func_000FDA10(func_000FDA10(s, 3), 0)->a, b);
    func_001090D0(t, 0)->v3((void*)D_00872FA0);
    func_002152F0(func_001090D0(t, 0), c + 0xC0);
    b = func_000FDA10(func_000FDA10(s, 3), 1)->b;
    func_00109110(t, func_000FDA10(func_000FDA10(s, 3), 1)->a, b);
    UnkVirt_0042A1A0* o = func_00109540(t, 0);
    T* p = func_001FE690(&t50);
    o->v3(func_001FEE70(p, Bitset128_ConstructWithBit(&t40, 0x10)));
    func_001FE260(func_00109540(t, 0), c + 0xC0);
}
