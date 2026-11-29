#include "common.h"
struct K { u64 a, b; };
struct KA { char b[16]; } __attribute__((aligned(16)));
struct It { void* n; It(const It& o) : n(o.n) {} };
struct P { char b[0x20]; };
struct R { It it; s32 ok; };
struct E { char pad[0x10]; s32 v; };
extern "C" s32 D_008731A4;
extern "C" s32 D_008731A0;
extern "C" void* func_002A61A0(void*);
extern "C" It func_002A6190(void*, const KA&);
extern "C" It func_002A6180(void*);
extern "C" s32 func_002A6160(It*, It*);
extern "C" E* func_002A6150(It*);
extern "C" void* func_002A6140(void*);
extern "C" s32 func_002A6130(void*);
extern "C" void func_002A6110(void*, const KA&);
extern "C" P func_002A60E0(const KA&, s32);
struct CC_002A60C0 { char b[0x20]; CC_002A60C0(const P&); };
extern "C" R func_002A60B0(void*, const CC_002A60C0&);
extern "C" s32 func_002A5FC0(K k) {
    KA key = *(KA*)&k;
    It it = func_002A6190(func_002A61A0(&D_008731A4), key);
    It end = func_002A6180(func_002A61A0(&D_008731A4));
    s32 v;
    if (func_002A6160(&it, &end)) {
        v = func_002A6150(&it)->v;
    } else {
        v = func_002A6130(func_002A6140(&D_008731A0));
        func_002A6110(func_002A6140(&D_008731A0), key);
        func_002A60B0(func_002A61A0(&D_008731A4), CC_002A60C0(func_002A60E0(key, v)));
    }
    return v;
}
