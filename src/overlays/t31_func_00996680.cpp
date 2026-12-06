#include "common.h"
class CVector_GAIA_2ND { public: f32 x, y, z; virtual ~CVector_GAIA_2ND() {} };
extern "C" CVector_GAIA_2ND func_009866C0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern "C" CVector_GAIA_2ND func_009967F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern "C" CVector_GAIA_2ND func_009853F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
inline void Set(CVector_GAIA_2ND* d, const CVector_GAIA_2ND& v) { func_009853F0(d, v); }
struct S { f32 max; f32 cur; f32 pad[2]; CVector_GAIA_2ND v10, v20, v30, v40, v50, v60; };
extern "C" void func_00996680(void*, S* s, f32 dt) {
    f32 m = s->max;
    s->cur += dt;
    if (s->cur > s->max) s->cur = s->max;
    else if (s->cur < 0.0f) s->cur = 0.0f;
    f32 t;
    if (m == 0.0f) t = 1.0f;
    else {
        t = s->cur / m;
        if (t > 1.0f) t = 1.0f;
    }
    CVector_GAIA_2ND d = func_009866C0(s->v50, s->v30);
    func_001F94D0(&d, t);
    Set(&s->v10, func_009967F0(s->v30, d));
    func_009853F0(&d, func_009866C0(s->v60, s->v40));
    func_001F94D0(&d, t);
    Set(&s->v20, func_009967F0(s->v40, d));
}
