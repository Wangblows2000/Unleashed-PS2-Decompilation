#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class B { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(void* a, void* b, int c); };
class CC_FadeAdaptor { public: char b[0x14]; CC_FadeAdaptor(); };
class CC_CSonic : public B { public: char b2[0x540 - 0x20]; CC_CSonic(); };
class CC_CSuperSonic : public B { public: char b2[0x660 - 0x20]; CC_CSuperSonic(); };
class CD_000FD0C0 { public: char b[0x30]; CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); };
struct S { char pad[8]; CC_FadeAdaptor* x8; B* xC; B* x10; B* x14; s32 x18; char pad2[0x124 - 0x1C]; char m124[0x79C - 0x124]; s32 x79C; };
extern "C" char D_0087F7B0[];
extern "C" void func_00680470(u32 seed);
extern "C" s32 CStageDisplay_Create();
extern "C" void func_0010D4D0(void* p, int n);
extern "C" void func_000E83F0(void* p, int n);
extern "C" int func_0010D330(void* p);
extern "C" void* func_00364F90();
extern "C" int func_0036CE50(void* p);
extern "C" int func_000E7490(void* p);
extern "C" void* func_000E77B0();
extern "C" void func_001ED810(void* p, int n);
extern "C" void func_0037A700(int n);
extern "C" int func_000E7D50(void* p);
extern "C" void HeapStack_Push(int n);
extern "C" void HeapStack_Pop();
extern "C" void* func_000FDA10(void* p, int n);
extern "C" void* func_000E5920();
extern "C" void* func_000E5540(void* p, int n);
extern "C" void CBoostOrb_Construct_New(void* p);
extern "C" CD_000FD0C0 func_000FE1A0(void* p);
extern "C" B* CreateEvilSonic(const CD_000FD0C0& t);
extern "C" void func_001ED280(void* p, int a, B* b, int c);
extern "C" int func_000E80E0(S* s) {
    func_00680470(0xDEAD0CAB);
    if (!s->x8) s->x8 = new CC_FadeAdaptor;
    s->x18 = CStageDisplay_Create();
    s->x79C = -1;
    func_0010D4D0(D_0087F7B0, -1);
    func_000E83F0(D_0087F7B0, -1);
    int a = 0, b = 0;
    if (func_0010D330(D_0087F7B0)) {
        b = a = 1;
        int r = func_0036CE50(func_00364F90());
        int m;
        if (func_000E7490(D_0087F7B0) == 0x35 && !r) { func_001ED810(func_000E77B0(), 0); m = 4; }
        else { func_001ED810(func_000E77B0(), 1); m = 0; }
        func_0037A700(m);
    }
    if (!func_000E7D50(D_0087F7B0)) a = 1;
    else b = 1;
    if (func_000E7490(D_0087F7B0) == 0x58) { b = 0; a = 0; }
    if (a) {
        HeapStack_Push(3);
        s->x10 = s->xC = new CC_CSonic;
        void* g = func_000E77B0();
        s->xC->v30(g, func_000FDA10(s->m124, 0), 0);
        HeapStack_Pop();
        CBoostOrb_Construct_New(func_000E5540(func_000E5920(), 0xD));
    }
    if (b) {
        HeapStack_Push(3);
        s->xC = CreateEvilSonic(func_000FE1A0(func_000FDA10(s->m124, 1)));
        s->x14 = s->xC;
        if (a) func_001ED280(func_000E77B0(), 1, s->xC, 1);
        else func_001ED280(func_000E77B0(), 0, s->xC, 1);
        HeapStack_Pop();
    }
    if (!a && !b) {
        HeapStack_Push(3);
        s->x10 = s->xC = new CC_CSuperSonic;
        void* g = func_000E77B0();
        s->xC->v30(g, func_000FDA10(s->m124, 0), 0);
        HeapStack_Pop();
        CBoostOrb_Construct_New(func_000E5540(func_000E5920(), 0xD));
    }
    return 1;
}
