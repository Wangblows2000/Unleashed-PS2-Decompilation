#include "common.h"
// Startup wait loops (TENTATIVE): pumps frames until three loading conditions are met, then advances the state.
class UnkVirt_000D0D10 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 dt);
};
extern UnkVirt_000D0D10* D_00872C6C;
extern f32 D_008709A8;
extern "C" char D_0087F7B0[];
extern "C" void* func_000FE460();
extern "C" void func_000FE470(void* p);
extern "C" int func_000E3100();
extern "C" int func_000E3190(int a, int b);
extern "C" int func_00539510(int a);
extern "C" int func_005395E0(int a, double b);
extern "C" UnkVirt_000D0D10* func_00462120();
extern "C" bool func_00462890(void* p);
extern "C" void func_000D0780();
extern "C" void func_004635A0(void* p);
extern "C" bool StartupDump_UpdateLoad(void* p);
extern "C" bool func_0010D150(void* p);
extern "C" void HeapStack_Push(int n);
extern "C" void func_000D1470(void* self, int n);
extern "C" void HeapStack_Pop();
extern "C" void func_000D0D10(char* self) {
    *(int*)(self + 4) = 0;
    func_000FE470(func_000FE460());
    int t = func_000E3100();
    while (!func_00462890(func_00462120())) {
        if (func_005395E0(func_00539510(func_000E3190(func_000E3100(), t)), 16.6)) {
            D_00872C6C->v3(D_008709A8);
            t = func_000E3100();
        }
    }
    while (!StartupDump_UpdateLoad(D_0087F7B0)) {
        func_00462120()->v3(D_008709A8);
        D_00872C6C->v3(D_008709A8);
        func_000D0780();
        func_004635A0(func_00462120());
    }
    while (!func_0010D150(D_0087F7B0)) {
        func_00462120()->v3(D_008709A8);
        D_00872C6C->v3(D_008709A8);
        func_000D0780();
        func_004635A0(func_00462120());
    }
    HeapStack_Push(0xB);
    func_000D1470(self, 0xC);
    HeapStack_Pop();
}
