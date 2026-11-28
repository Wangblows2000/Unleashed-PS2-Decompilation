#include "common.h"
extern "C" void func_000D6FB0(void* p);
extern "C" void func_000E0BB0(void* p);
extern "C" void func_000DF610(void* p, int f);
extern "C" void func_000DF680(void* p, int f);
extern "C" void func_000DF6F0(void* p, int f);
extern "C" void func_000D6D80(void* p, int f);
extern "C" void func_000D6BF0(void* p);
static inline void mid(char* t) {
    func_000DF610(t + 0x4C, -1);
    func_000DF680(t + 0x40, -1);
    func_000DF6F0(t + 0x34, -1);
    func_000D6D80(t, -1);
}
static inline void dd(char* t) {
    if (t) { mid(t); func_000D6BF0(t); }
}
extern "C" int func_000DF750(char* self) {
    char* o = *(char**)(self + 0xA00);
    if (o) {
        func_000D6FB0(o);
        func_000E0BB0(o + 0x34);
        *(int*)(o + 0x44) = 0;
        *(int*)(o + 0x50) = 0;
        o = *(char**)(self + 0xA00);
        if (o) {
            dd(o);
            *(char**)(self + 0xA00) = 0;
        }
        return 1;
    }
    return 0;
}
