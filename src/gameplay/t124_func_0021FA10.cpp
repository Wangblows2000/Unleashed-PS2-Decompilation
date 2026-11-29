#include "common.h"
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
extern "C" {
s32 func_00119AD0(void*);
void func_001192E0(void*, s32, void*);
void func_0021D7D0(void*, s32);
void* func_002864C0(void*);
void func_00286E50(void*, s32);
f32 func_00287840(void*);
void func_00287810(void*, f32);
void func_00287FD0(void*);
s32 func_00100740(Str*, char*);
s32 func_0011AB80(void*, char*);
extern char D_007C54D8[], D_007C54E0[], D_007C54F0[], D_007C5500[], D_007C5510[], D_007C5528[], D_007C5538[], D_007C5540[], D_007C5550[], D_007C5580[];
}
static inline void apply(void* self, s32 mode, s32 x) {
    func_0021D7D0(self, mode);
    func_00286E50(func_002864C0(self), x);
    void* a = func_002864C0(self);
    void* b = func_002864C0(self);
    func_00287810(b, func_00287840(a));
    func_00287FD0(func_002864C0(self));
}
extern "C" s32 func_0021FA10(void* self, void* v) {
    const char* s;
    s32 n = func_00119AD0(v);
    if (n == 2) {
        s32 x = 0;
        if (n >= 2) func_001192E0(v, 2, &x);
        apply(self, 0, x);
        return 0;
    }
    if (n == 3) {
        s = 0;
        if (n >= 3) func_001192E0(v, 3, &s);
        Str str(s);
        s32 mode;
        if (func_00100740(&str, D_007C54D8) == 0) mode = 1;
        else if (func_00100740(&str, D_007C54E0) == 0) mode = 2;
        else if (func_00100740(&str, D_007C54F0) == 0) mode = 3;
        else if (func_00100740(&str, D_007C5500) == 0) mode = 5;
        else if (func_00100740(&str, D_007C5510) == 0) mode = 7;
        else if (func_00100740(&str, D_007C5528) == 0) mode = 6;
        else if (func_00100740(&str, D_007C5538) == 0) mode = 4;
        else if (func_00100740(&str, D_007C5540) == 0) mode = 0;
        else return func_0011AB80(v, D_007C5550);
        s32 x = 0;
        if (n >= 2) func_001192E0(v, 2, &x);
        apply(self, mode, x);
        return 0;
    }
    return func_0011AB80(v, D_007C5580);
}
