#include "common.h"
struct S { char pad[0x650]; char v650[0x10]; f32 f660; };
extern "C" s32 func_00189340(S*);
extern "C" void func_001F94C0(void*);
extern "C" void func_00187500(S*, f32);
extern "C" void func_00187760(S*, f32, f32);
extern "C" void func_001873A0(S* s, f32 a, f32 b) {
    if (!func_00189340(s)) { func_001F94C0(s->v650); return; }
    f32 m = s->f660;
    f32 t = (0.0f > m) ? 0.0f : m;
    a = (a < t) ? a : t;
    func_00187500(s, a);
    func_00187760(s, a, b);
}
