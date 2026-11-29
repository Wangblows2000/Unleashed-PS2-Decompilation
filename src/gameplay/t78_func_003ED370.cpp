#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct O_003ED370 { f32 a, b, x, y, z; };
extern "C" int func_003ED370(O_003ED370* o, f32* p) {
    if (o->a > 0.0f) {
        C_0084A2C0 d;
        d.x = p[0] - o->x;
        d.z = p[2] - o->z;
        if (d.x * d.x + d.z * d.z < 0.0399999954f) {
            if (p[1] < o->y) p[1] = o->y;
            return 1;
        }
        if (o->a < o->b) o->a = 0.0f;
        else if (p[1] < o->y) p[1] = o->y;
    }
    return 0;
}
