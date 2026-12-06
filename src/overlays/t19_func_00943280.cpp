#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" s32 D_008713BC;
extern "C" void* D_00873270;
extern "C" void func_002C5000(void* m, s32 id, void* a, s32 b);
extern "C" s32 func_002C5D30(void* a, CVector_ENM_NIGH v, s32 b, s32 c, f32 d);
extern "C" s32 func_00943280(char* self, void* a, s32 b, s32 c) {
    if (D_008713BC == 0) return -1;
    if (b != 0) {
        if (c == -1) return -1;
        func_002C5000(D_00873270, c, a, -1);
        return -1;
    }
    return func_002C5D30(a, *(CVector_ENM_NIGH*)(self + 0x520), 0, 0, 0.0f);
}
