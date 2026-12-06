#include "common.h"
struct CVector_LANCER { f32 x; f32 y; f32 z; CVector_LANCER() {} virtual ~CVector_LANCER() {} };
struct W { u8 b[0x10]; };
struct S { u8 p0[0xA60]; u8 uA60[0x4C0]; u8 uF20[4]; };
struct A { u8 p[0x10]; CVector_LANCER* p10; };
extern "C" void* func_00164120(void*);
extern "C" void func_00996930(W*, void*);
extern "C" s32 func_00996600(W*, s32);
extern "C" void func_009968C0(W*, s32);
extern "C" CVector_LANCER func_001F9D00(void*);
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
extern s32 D_0099D108[]; extern s32 D_0099D130[];
extern "C" s32 func_0098B6E0(S* s, A* a) {
    W w;
    func_00996930(&w, func_00164120(s->uA60));
    if (!func_00996600(&w, D_0099D108[0]) || !func_00996600(&w, D_0099D130[0])) {
        func_009968C0(&w, -1);
        return 0;
    }
    {
        CVector_LANCER t = func_001F9D00(s->uF20);
        CVector_LANCER r = func_00985EE0(*a->p10, t);
    }
    func_009968C0(&w, -1);
    return 1;
}
