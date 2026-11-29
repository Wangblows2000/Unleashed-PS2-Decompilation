#include "common.h"
class CO_000DCC90_000D2760 { public: char pad[0x10]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
extern "C" int func_00100740(Str*, const char*);
extern "C" char D_007D3568[], D_007D3570[], D_007D3578[], D_007D3580[], D_007D3588[], D_007D3590[], D_007D3598[],
    D_007D35A0[], D_007D35A8[], D_007D35B0[], D_007D35B8[], D_007D35C0[], D_007D35D0[], D_007D35D8[], D_007D35E0[],
    D_007D35E8[], D_007D35F0[], D_007D35F8[], D_007D3600[], D_007D3608[], D_007D3610[];
struct P { u32 f[5]; };
struct T { P* p; };
extern "C" int func_0031B790(T** self, const char* b, const char* a)
{
    if (!(*self)->p) return 0;
    u32 mask;
    u32 bits;
    {
        Str s(a);
        if (func_00100740(&s, D_007D3568) == 0) mask = 0x4000;
        else if (func_00100740(&s, D_007D3570) == 0) mask = 0x1;
        else if (func_00100740(&s, D_007D3578) == 0) mask = 0x2;
        else if (func_00100740(&s, D_007D3580) == 0) mask = 0x4;
        else if (func_00100740(&s, D_007D3588) == 0) mask = 0x8;
        else if (func_00100740(&s, D_007D3590) == 0) mask = 0x10;
        else if (func_00100740(&s, D_007D3598) == 0) mask = 0x20;
        else if (func_00100740(&s, D_007D35A0) == 0) mask = 0x40;
        else if (func_00100740(&s, D_007D35A8) == 0) mask = 0x80;
        else if (func_00100740(&s, D_007D35B0) == 0) mask = 0x100;
        else if (func_00100740(&s, D_007D35B8) == 0) mask = 0x40000;
        else if (func_00100740(&s, D_007D35C0) == 0) mask = 0x80000000;
        else if (func_00100740(&s, D_007D35D0) == 0) mask = 0x400;
        else if (func_00100740(&s, D_007D35D8) == 0) mask = 0x800;
        else if (func_00100740(&s, D_007D35E0) == 0) mask = 0x1000;
        else if (func_00100740(&s, D_007D35E8) == 0) mask = 0x2000;
        else return 0;
    }
    {
        Str s(b);
        if (func_00100740(&s, D_007D35F0) == 0) bits = (*self)->p->f[0];
        else if (func_00100740(&s, D_007D35F8) == 0) bits = (*self)->p->f[1];
        else if (func_00100740(&s, D_007D3600) == 0) bits = (*self)->p->f[2];
        else if (func_00100740(&s, D_007D3608) == 0) bits = (*self)->p->f[3];
        else if (func_00100740(&s, D_007D3610) == 0) bits = (*self)->p->f[4];
        else return 0;
    }
    return (bits & mask) != 0;
}
