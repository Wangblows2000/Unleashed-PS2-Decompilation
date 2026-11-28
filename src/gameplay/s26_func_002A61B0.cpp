#include "common.h"
struct V16 { char b[16]; } __attribute__((aligned(16)));
struct Q { u64 a, b; };
extern "C" u8 D_008731A0[4];
extern "C" void* func_002A6140(void*);
extern "C" void* func_002A6390(void*, int);
extern "C" void func_002A6340(void*);
extern "C" void func_002A62F0(void*, void*, V16*);
extern "C" void func_002A62D0(void*, void*);
extern "C" void func_002A6230(void*);
extern "C" void func_002A61B0(int a0, Q* a1) {
    Q k = *a1;
    V16 v = *(V16*)&k;
    void* s0 = func_002A6390(func_002A6140(D_008731A0), a0);
    char t30[0x10];
    char t20[0x10];
    func_002A6340(t30);
    func_002A62F0(t20, s0, &v);
    func_002A62D0(t30, t20);
    func_002A6230(t30);
}
