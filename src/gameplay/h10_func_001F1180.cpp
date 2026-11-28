#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016F6D0(f32 f);
struct H10Vec4 { f32 x, y, z; s32 w; };
extern "C" s32 func_001F1180(H10Vec4* self) {
    C_0084A2C0 t = func_0016F6D0(1.0f);
    f32 c = t.z;
    f32 b = t.y;
    f32 a = t.x;
    self->x = a;
    self->y = b;
    self->z = c;
    self->w = 0;
    return 0;
}
