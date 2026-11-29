#include "common.h"
extern "C" void* const D_0099D148[];
extern "C" void func_006819D8(void*, void*);
struct Z {};
inline void g(void* d, void* p, Z) { func_006819D8(d, p); }
struct T17O989BA0 { u8 pad0[0xAE0]; s32 unkAE0; u8 pad1[0xB00 - 0xAE4]; u8 unkB00[0x20]; u8 unkB20[0x20]; };
extern "C" s32 func_00989BA0(T17O989BA0* s) {
    void* p = D_0099D148[0];
    s->unkAE0 = 0;
    g(s->unkB00, p, Z());
    g(s->unkB20, p, Z());
    return 1;
}
