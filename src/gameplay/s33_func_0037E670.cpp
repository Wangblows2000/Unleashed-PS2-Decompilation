#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
extern "C" void func_001F9760(CVector* v, void* p);
extern "C" f32 func_001F94F0(void* out, CVector* v);
extern "C" u8 func_0037E670(char* self, char* out, f32 thr) {
    CVector v;
    func_001F9760(&v, self + 0x520);
    v.y = 0.0f;
    *(s32*)(out + 4) = 0;
    f32 r = func_001F94F0(out, &v);
    return thr <= r;
}
