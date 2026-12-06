#include "common.h"
struct CVector_RAYBIRD { f32 x; f32 y; f32 z; CVector_RAYBIRD() {} virtual ~CVector_RAYBIRD() {} };
struct G { u8 p[0xD0]; u8 uD0[4]; };
struct A { u8 p[0x10]; CVector_RAYBIRD* p10; };
struct S { u8 p0[0xA70]; u8 uA70[0x44]; s32 uAB4; };
extern "C" s32 func_00278A50();
extern "C" CVector_RAYBIRD func_001F9D00(void*);
extern "C" CVector_RAYBIRD func_00985180(const CVector_RAYBIRD&, const CVector_RAYBIRD&);
extern "C" f32 func_001F94F0(const CVector_RAYBIRD&, void*);
extern G* D_00872F48;
extern "C" s32 func_0098B200(S* s, A* a) {
    if (s->uAB4 == 0 || (func_00278A50() & 0xFF) == 0) return 0;
    CVector_RAYBIRD t = func_001F9D00(s->uA70);
    func_00985180(*a->p10, t);
    f32 d = func_001F94F0(t, D_00872F48->uD0);
    if (!(d < 12.0f)) return 0;
    return 1;
}
