#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct O_00921A40 {
    u8 pad0[0x994];
    s32 state;
    u8 pad998[0xC88 - 0x998];
    s32 iC88;
    u8 padC8C[0x1750 - 0xC8C];
    CVector_ENM_DAY v1750;
    CVector_ENM_DAY v1760;
};
extern "C" void func_00921910(O_00921A40* self, CVector_ENM_DAY a, CVector_ENM_DAY b, s32 c, s32 d, f32 e, f32 f);
extern "C" void func_00921BB0(O_00921A40* self, s32 n);
extern "C" void func_00921B10(O_00921A40* self, f32 f);
extern "C" void func_00921A40(O_00921A40* self, f32 f) {
    if (self->iC88 == 0 && self->state != 10) {
        func_00921910(self, self->v1750, self->v1760, 0, 0, f, 1.0f);
        func_00921BB0(self, 1);
    } else {
        func_00921B10(self, f);
    }
}
