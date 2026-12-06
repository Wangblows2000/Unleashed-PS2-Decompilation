#include "common.h"
class CVector_ENM_NIGH { public: f32 x, y, z; CVector_ENM_NIGH() {} virtual ~CVector_ENM_NIGH() {} };
extern "C" void func_001F9760(CVector_ENM_NIGH* v, void* p);
extern "C" f32 func_001F94F0(void* out, CVector_ENM_NIGH* v);
extern "C" u8 func_00921960(char* self, char* out, f32 thr) {
    CVector_ENM_NIGH v;
    func_001F9760(&v, self + 0x520);
    v.y = 0.0f;
    *(s32*)(out + 4) = 0;
    f32 r = func_001F94F0(out, &v);
    return thr <= r;
}
