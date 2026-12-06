#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" f32 func_00517E70(f32*);
extern "C" C_0084A2C0 func_000DB420(f32*, void*);
extern char D_007C2DD0[];
extern "C" f32 Vec3_Normalize(f32* v) {
    f32 l = func_00517E70(v);
    if (l < 0.000001f) {
        func_000DB420(v, D_007C2DD0);
        return 0.0f;
    }
    v[0] /= l;
    v[1] /= l;
    v[2] /= l;
    return l;
}
/* Vec3_Normalize was func_001F9440 (address 0x001F9440); evidence: analysis/naming/names.csv */
