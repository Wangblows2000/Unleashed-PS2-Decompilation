#include "common.h"
struct Out { s32 a; s32 pad; s32 b; s32 c; s32 d; s32 e; s32 f; s32 g; s16 h; char p[6]; s8 i; s8 j; };
struct Src { char pad[0x1C]; s32 v; };
extern "C" s32 func_0034E520(void* t, s32 i);
extern "C" s32 func_0034E500(void* t, s32 i);
extern "C" s32 func_0034E4E0(void* t, s32 i);
extern "C" s32 func_0034E4C0(void* t, s32 i);
extern "C" s32 func_0034E4A0(void* t, s32 i);
extern "C" s32 func_0034E480(void* t, s32 i);
extern "C" s32 func_0034E440(void* t, s32 i);
extern "C" s32 func_0034E420(void* t, s32 i);
extern "C" s32 func_0034E400(void* t, s32 i);
extern "C" void func_0034E320(char* t, s32 i, Out* o) {
    int j = i * 0x5490;
    o->a = *(s32*)(j + (int)t + 0x1C);
    o->b = func_0034E520(t, i);
    o->c = func_0034E500(t, i);
    o->d = func_0034E4E0(t, i);
    o->e = func_0034E4C0(t, i);
    o->f = func_0034E4A0(t, i);
    o->g = func_0034E480(t, i);
    o->h = func_0034E440(t, i);
    o->i = func_0034E420(t, i);
    o->j = func_0034E400(t, i);
}
