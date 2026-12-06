#include "common.h"
extern "C" char D_0086F070[];
extern "C" char D_0086F430[];
extern "C" char D_0086F090[];
struct T { void* vt0; u8 p0[0xC]; u8 unk10[0xC]; void* vt1C; };
extern "C" void func_001F94C0(void* p);
extern "C" T* CSSonicFlyAttackCam_Construct_GAIA_2ND(T* s) {
    s->vt0 = D_0086F070;
    s->vt0 = D_0086F430;
    s->vt1C = D_0086F090;
    func_001F94C0(s->unk10);
    return s;
}
