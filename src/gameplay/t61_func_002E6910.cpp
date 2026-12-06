#include "common.h"
struct SQVM;
struct Callee {};
template <typename T> struct TW {};
extern "C" void func_000D2760(void*, int);
extern "C" void func_002E1CD0(void*, int);
struct Str { u32 w0; u32 w4; char* data; ~Str() { func_000D2760(this, -1); } };
struct R { char b[4]; R(const R&); ~R() { func_002E1CD0(this, -1); } };
extern "C" Str func_001F4670(TW<Str>, SQVM* L, s32 idx);
extern "C" void func_002E69B0(SQVM* L, const R& r);
extern "C" s32 func_002E6910(Callee* c, R (Callee::*f)(const Str&), SQVM* L, s32 idx) {
    R r = (c->*f)(func_001F4670(TW<Str>(), L, idx));
    func_002E69B0(L, r);
    return 1;
}
