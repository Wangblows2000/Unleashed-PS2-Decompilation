/* w17: ENM_NIGH 0x008F1B80, 156 bytes. When a global manager exists, pass the argument id and a vector copy of the member at +0x520 to a state helper with a strength of 100 for two special ids and 0 otherwise; returns the helper result, or -1 without a manager; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* v, void* src);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(void* src) { func_001F9760(this, src); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void* D_008713BC;
extern "C" s32 func_002C5D30(s32 id, const CVector_ENM_NIGH& v, f32 f, s32 a, s32 b);
extern "C" s32 func_008F1B80(u8* self, s32 id) {
    if (!D_008713BC) return -1;
    f32 f = 0.0f;
    if (id == 0x35AE || id == 0x235AE) f = 100.0f;
    return func_002C5D30(id, CVector_ENM_NIGH(self + 0x520), f, 0, 0);
}
