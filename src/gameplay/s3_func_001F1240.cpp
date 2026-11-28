#include "common.h"
struct V4 { f32 x, y, z, w; V4() {} V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" V4 func_001F8890();
extern "C" V4 func_001F1240() {
    V4 t = func_001F8890();
    return V4(t.x, t.y, t.z, t.w);
}
