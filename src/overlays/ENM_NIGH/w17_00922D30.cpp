/* w17: ENM_NIGH 0x00922D30, 140 bytes. When a global manager exists, either release an entry through the cached manager (flag set) or pass a vector copy of a member to a state helper; returns -1 on the other paths; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* v, void* src);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(void* src) { func_001F9760(this, src); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void* D_008713BC;
extern "C" void* D_00873270;
extern "C" void func_002C5000(void* m, s32 id, void* t, s32 c);
extern "C" s32 func_002C5D30(void* t, const CVector_ENM_NIGH& v, f32 f, s32 a, s32 b);
extern "C" s32 func_00922D30(u8* self, void* t, s32 flag, s32 id) {
    if (!D_008713BC) return -1;
    if (flag) {
        func_002C5000(D_00873270, id, t, -1);
        return -1;
    }
    return func_002C5D30(t, CVector_ENM_NIGH(self + 0x520), 0.0f, 0, 0);
}
