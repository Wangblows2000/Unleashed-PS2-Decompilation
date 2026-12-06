#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct G { char pad[0xD0]; CVector_ENM_NIGH vD0; char pad1[0xF0 - 0xE0]; CVector_ENM_NIGH vF0; };
extern "C" G* D_00872F48;
extern "C" CVector_ENM_NIGH func_009691D0(void* self, s32 flag) {
    if (flag) return D_00872F48->vF0;
    return D_00872F48->vD0;
}
