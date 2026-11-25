#include "common.h"
struct T { u8 p0[0xC]; u8* unkC; };
extern "C" void func_000D6C10(void* p);
extern "C" void func_00990D90(T* s) {
    if (s->unkC) {
        u8* p = s->unkC;
        if (p) func_000D6C10(p - 0x10);
        s->unkC = 0;
    }
}
