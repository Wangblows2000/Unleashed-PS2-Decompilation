#include "common.h"
extern u32 D_00872F48;
extern int D_0087F7B0[6];
class UnkVirt_003A73A0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(f32 f); };
extern UnkVirt_003A73A0* D_00873444;
extern f32 D_008709B0;
extern "C" int func_00216E60(void* a);
extern "C" void func_00216E70(void* a);
extern "C" void* func_000D6BD0(int n);
extern "C" void* TResult_Construct(void* p);
extern "C" int func_0010D340(void* a);
extern "C" int func_001ED7D0(u32 a, int b, int c);
extern "C" void* func_000FDA10(void* a, int b);
extern "C" void func_0033BDF0(void* a, void* b);
extern "C" void func_0033BEA0(void* a, void* b);
extern "C" void ResultWindowUi_LoadScene(void* a, void* b);
extern "C" void func_0033BAD0(void* a, void* b);
extern "C" void ResultUi_LoadProject(void* a, void* b);
extern "C" void func_003A73A0(char* self, char* o) {
    void* h = *(void**)(*(char**)(self + 0x50) + 0x86C);
    if (func_00216E60(h)) func_00216E70(*(void**)(*(char**)(self + 0x50) + 0x86C));
    void* p = func_000D6BD0(0x1F4);
    if (p) p = TResult_Construct(p);
    D_00873444 = (UnkVirt_003A73A0*)p;
    if (func_0010D340(D_0087F7B0)) {
        if (!func_001ED7D0(D_00872F48, 0, 0)) func_0033BDF0(D_00873444, func_000FDA10(o, 4));
        else func_0033BDF0(D_00873444, func_000FDA10(o, 2));
    }
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        if (*(int*)(o + 0x1C) >= 6) func_0033BEA0(D_00873444, func_000FDA10(o, 5));
    } else {
        if (*(int*)(o + 0x1C) >= 4) func_0033BEA0(D_00873444, func_000FDA10(o, 3));
    }
    if (func_0010D340(D_0087F7B0) && func_001ED7D0(D_00872F48, 0, 0) == 1) {
        ResultWindowUi_LoadScene(D_00873444, func_000FDA10(o, 0));
        func_0033BAD0(D_00873444, func_000FDA10(o, 1));
    } else {
        ResultUi_LoadProject(D_00873444, func_000FDA10(o, 0));
        ResultWindowUi_LoadScene(D_00873444, func_000FDA10(o, 1));
        if (func_0010D340(D_0087F7B0)) func_0033BAD0(D_00873444, func_000FDA10(o, 3));
        else func_0033BAD0(D_00873444, func_000FDA10(o, 2));
    }
    D_00873444->v2(D_008709B0);
}
