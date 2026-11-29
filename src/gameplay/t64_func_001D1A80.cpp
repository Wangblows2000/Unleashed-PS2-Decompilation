#include "common.h"
extern "C" char D_007BC830[];
extern "C" char D_007BC848[];
extern "C" char D_007BC858[];
extern "C" char D_007BC870[];
extern "C" char D_007BC888[];
extern "C" char D_007BC8A0[];
extern "C" char D_007BC8C0[];
extern "C" char D_007BC8E0[];
extern "C" char D_007BC8F8[];
extern "C" char D_007BC908[];
extern "C" char D_007BC918[];
extern "C" char D_007BC928[];
extern "C" char D_007BC940[];
extern "C" char D_007BC958[];
extern "C" char D_007BC970[];
extern "C" char D_007BC990[];
extern "C" char D_007BC9B0[];
extern "C" char D_007BC9D0[];
extern "C" char D_007BC9F0[];
extern "C" char D_007BCA10[];
struct Str { char b[0x10]; };
extern "C" void func_0017FA00(void* s);
extern "C" s32 func_002E1840(void* t, s32 id);
extern "C" void func_000DCC90(Str* s, const char* n);
extern "C" void func_002E1730(void* t, s32 id, Str* s);
extern "C" void func_000D2760(Str* s, s32 f);
extern "C" void func_001D1A80(char* self) {
    func_0017FA00(self);
    Str s;
    const char* names[20] = { D_007BC830, D_007BC848, D_007BC858, D_007BC870, D_007BC888, D_007BC8A0, D_007BC8C0, D_007BC8E0, D_007BC8F8, D_007BC908, D_007BC918, D_007BC928, D_007BC940, D_007BC958, D_007BC970, D_007BC990, D_007BC9B0, D_007BC9D0, D_007BC9F0, D_007BCA10 };
    for (s32 i = 0; i < 20; i++) {
        if (func_002E1840(self + 0xD68, i + 30) == 0) {
            func_000DCC90(&s, names[i]);
            func_002E1730(self + 0xD68, i + 30, &s);
            func_000D2760(&s, -1);
        }
    }
}
