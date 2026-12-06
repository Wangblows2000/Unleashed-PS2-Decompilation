#include "common.h"
struct CVector_GAIA_2ND { f32 x, y, z; CVector_GAIA_2ND() {} virtual ~CVector_GAIA_2ND() {} };
struct W { u8 b[0xC]; };
struct S { u8 p[0xB70]; u8 arr[1]; };
struct A { u8 p[0x10]; CVector_GAIA_2ND* p10; void* p14; };
extern "C" s32 func_00986430(S*, s32*);
extern "C" void func_00201C10(W*, void*);
extern "C" s32 func_009941A0(W*, s32);
extern "C" void func_00994490(W*, s32);
extern "C" CVector_GAIA_2ND func_001F9D00(void*);
extern "C" CVector_GAIA_2ND func_009853F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern s32 D_0099D600[];
extern "C" s32 func_00986F70(S* s, A* a) {
    s32 idx;
    if ((func_00986430(s, &idx) & 0xFF) == 0) return 0;
    W w;
    func_00201C10(&w, a->p14);
    s32 r = func_009941A0(&w, D_0099D600[idx]) != 0;
    func_00994490(&w, -1);
    if (r) return 0;
    CVector_GAIA_2ND t = func_001F9D00(s->arr + idx * 64);
    func_009853F0(*a->p10, t);
    return 1;
}
