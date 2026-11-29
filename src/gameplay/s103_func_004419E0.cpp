#include "common.h"
class UnkVirt_004419E0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* p); };
extern "C" char* D_008736C8;
extern "C" f32 D_008708A0;
extern "C" void* D_00873000;
extern "C" void func_00108E40(char*, int, f32, f32, f32);
extern "C" UnkVirt_004419E0* func_001090D0(char*, int);
extern "C" void func_002152F0(void*, char*);
extern "C" void func_004419E0(char* self) {
    int s1 = *(int*)(D_008736C8 + 0x20);
    int i = 0;
    do {
        func_00108E40(self, s1, 1.0f, 0.5f, D_008708A0);
        i++;
    } while (i < 12);
    i = 0;
    do {
        func_001090D0(self, i)->v3(D_00873000);
        func_002152F0(func_001090D0(self, i), self + 0xC0);
        int v = (int)func_001090D0(self, i);
        *(int*)(self + (i << 2) + 0x214) = v;
        i++;
    } while (i < 12);
}
