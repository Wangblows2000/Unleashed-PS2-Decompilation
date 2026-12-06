#include "common.h"
extern "C" void func_000DCC90(void*, const char*);
extern "C" void BasicString_AssignCStr(void*, const char*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_00232C20(void*, const char*);
struct Str {
    u32 w[3];
    Str() { for (u32 i = 0; i < 3; i++) w[i] = 0; }
    Str(const char* s) { func_000DCC90(this, s); }
    ~Str() { func_000D2760(this, -1); }
    const char* c_str() { return (w[0] & 1) ? (const char*)w[2] : (const char*)this + 1; }
};
struct E { Str name; u8 a; u8 b; f32 f; };
struct It { void* p; It(void* q) : p(q) {} };
extern "C" char D_007CCAE0[];
extern "C" s32 func_000DBBD0(void*);
extern "C" void func_0029EF00(void*, const char*, u8, u8, f32);
extern "C" s32 func_002E2AC0(void*, const Str&);
extern "C" It func_002A3140(void*, const It&, E*);
extern "C" s32 func_0029F010(char* s, const char* name, u8 a, u8 b, f32 f) {
    if (!*(u8*)(s + 6)) return 0;
    if (!func_000DBBD0(s + 0x20)) {
        func_0029EF00(s, name, a, b, f);
        return 1;
    }
    Str k(name);
    func_00232C20(&k, D_007CCAE0);
    s32 r = func_002E2AC0(s + 0x14, Str(k.c_str()));
    if (r < 0) return 0;
    E e;
    BasicString_AssignCStr(&e.name, name);
    e.a = a;
    e.b = b;
    e.f = f;
    func_002A3140(s + 0x1E8, It(s + 0x1EC), &e);
    return 1;
}
