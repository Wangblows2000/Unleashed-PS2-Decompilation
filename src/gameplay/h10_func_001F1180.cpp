#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_0016F6D0(f32 f);
struct H10Vec4 { f32 x, y, z; s32 w; };
extern "C" s32 func_001F1180(H10Vec4* self) {
    CVector t = func_0016F6D0(1.0f);
    f32 c = t.z;
    f32 b = t.y;
    f32 a = t.x;
    self->x = a;
    self->y = b;
    self->z = c;
    self->w = 0;
    return 0;
}
