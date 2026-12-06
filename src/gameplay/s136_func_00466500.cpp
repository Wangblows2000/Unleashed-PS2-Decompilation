#include "common.h"
extern "C" int func_001F7D20(int);
extern "C" char* func_000FDA10(void*, int);
extern "C" void* func_000D6BE0(int);
extern "C" void* func_00539830(void*, void (*)(void*), void (*)(void*), int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNModel_Destruct(void*);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
struct Ent { short a; char pad[0x16]; };
extern Ent D_007FC740[];
extern "C" void func_00466500(char* t) {
    void* s1 = (void*)func_001F7D20(D_007FC740[*(int*)(t + 0x1A0)].a);
    s16 n = *(int*)(func_000FDA10(s1, 0) + 0x1C);
    *(s16*)(t + 0x1CC) = n;
    int c = n;
    *(void**)(t + 0x1B0) = func_00539830(func_000D6BE0(c * 32 + 0x10), NNModel_Construct, NNModel_Destruct, 0x20, c);
    for (int i = 0; i < *(s16*)(t + 0x1CC); i++) {
        func_003D7B70(*(char**)(t + 0x1B0) + i * 32, *(int*)(func_000FDA10(func_000FDA10(s1, 0), i) + 0x14), 1);
    }
    func_000DA540(t + 0x1B4, *(void**)(t + 0x1B0), func_000FDA10(s1, 1));
    *(void**)(t + 0x1AC) = *(void**)(t + 0x1B0);
}
