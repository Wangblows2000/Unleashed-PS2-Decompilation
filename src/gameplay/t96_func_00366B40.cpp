#include "common.h"
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_000F98C0(void*, const void*);
extern "C" void func_000D2760(void*, s32);
struct Str {
    u32 w[3];
    Str(const char* s) { func_000DCC90(this, s); }
    Str(const Str& o) { func_000F98C0(this, &o); }
    ~Str() { func_000D2760(this, -1); }
};
extern "C" s32 func_00119AD0(void*);
extern "C" void func_001192E0(void*, s32, const char**);
extern "C" void func_0036D590(void*, Str, s32*);
extern "C" void func_00366DE0(void*, Str, s32*);
extern "C" void func_00366F70(void*, Str, s32*);
extern "C" void func_00367020(void*, s32, s32, s32);
extern "C" s32 func_00366B40(void* self, void* args) {
    s32 n = func_00119AD0(args);
    if (n == 4) {
        s32 r1;
        s32 r2;
        s32 r3;
        const char* a = 0;
        if (n >= 2) func_001192E0(args, 2, &a);
        Str s1(a);
        const char* b = 0;
        if (n >= 3) func_001192E0(args, 3, &b);
        Str s2(b);
        const char* c = 0;
        if (n >= 4) func_001192E0(args, 4, &c);
        Str s3(c);
        func_0036D590(self, s1, &r1);
        func_00366DE0(self, s2, &r2);
        func_00366F70(self, s3, &r3);
        func_00367020(self, r1, r2, r3);
        return 0;
    }
    return -1;
}
