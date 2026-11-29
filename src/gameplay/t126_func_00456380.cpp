#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 f; s32 n; char* p;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
    char* cs() { return (f & 1) ? p : (char*)this + 1; }
};
typedef CO_000DCC90_000D2760 Str;
struct CO_00219E90_003171F0 {
    s32 a, b;
    CO_00219E90_003171F0(void* a, char* b, char* c);
    ~CO_00219E90_003171F0();
};
typedef CO_00219E90_003171F0 O8;
extern "C" char D_007FB988[], D_007FB9C0[];
extern "C" f32 D_008721A8, D_008721AC, D_008721B0, D_008721B4;
extern "C" Str func_00456190(void* self);
extern "C" Str func_004562B0(void* self);
extern "C" f32 func_00317400(O8* o);
extern "C" f32 func_00317410(O8* o);
extern "C" void func_00348790(f32 x, f32 y, void* p, const Str& a, const Str& b, int z);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DAA0(void* p);
extern "C" void func_00348F60(void* p, f32 f, const Str& a, const Str& b);
extern "C" void func_00348CD0(void* p, f32 f, const Str& a, const Str& b);
extern "C" void func_00456380(char* self) {
    Str s1 = func_00456190(self);
    Str s2 = func_004562B0(self);
    O8 o(self + 0x124, D_007FB988, D_007FB9C0);
    f32 x = func_00317400(&o);
    f32 y = func_00317410(&o);
    func_00348790(x, y, *(void**)(self + 0x164), Str(s1.cs()), Str(s2.cs()), 0);
    if (func_0047DAA0(func_0047D8A0()) == 0) {
        func_00348F60(*(void**)(self + 0x164), D_008721A8, Str(s1.cs()), Str(s2.cs()));
        func_00348CD0(*(void**)(self + 0x164), D_008721AC, Str(s1.cs()), Str(s2.cs()));
    } else {
        func_00348F60(*(void**)(self + 0x164), D_008721B0, Str(s1.cs()), Str(s2.cs()));
        func_00348CD0(*(void**)(self + 0x164), D_008721B4, Str(s1.cs()), Str(s2.cs()));
    }
}
