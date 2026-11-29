#include "common.h"
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_000F98C0(void*, const void*);
extern "C" void func_000D2760(void*, s32);
struct Str {
    char b[16];
    Str(const char* s) { func_000DCC90(this, s); }
    Str(const Str& o) { func_000F98C0(this, &o); }
    ~Str() { func_000D2760(this, -1); }
};
extern "C" s32 func_00119AD0(void*);
extern "C" void func_001192E0(void*, s32, const char**);
extern "C" void func_0036D590(void*, Str, s32*);
extern "C" void func_003692E0(void*, Str, s32*);
extern "C" char* func_00420340();
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" s32 D_007605CC[];
extern "C" s32 D_007605D0[];
static inline void setv(s32 x, s32 y) {
    if (x >= D_0076062C[0] && !(D_00760630[0] < x) && y >= D_007605CC[0] && !(D_007605D0[0] < y)) {
        *(s32*)(func_00420340() + x * 4 + 0x35A8) = y;
    }
}
extern "C" s32 func_00369080(void* self, void* args) {
    s32 n = func_00119AD0(args);
    if (n == 3) {
    s32 r1;
    s32 r2;
    const char* a = 0;
    if (n >= 2) func_001192E0(args, 2, &a);
    Str s1(a);
    const char* b = 0;
    if (n >= 3) func_001192E0(args, 3, &b);
    Str s2(b);
    func_0036D590(self, s1, &r1);
    func_003692E0(self, s2, &r2);
    setv(r1, r2);
    return 0;
    }
    return -1;
}
