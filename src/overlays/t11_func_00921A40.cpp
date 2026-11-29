#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
    virtual ~C_008621F8() {}
};
struct O_00921A40 {
    u8 pad0[0x994];
    s32 state;
    u8 pad998[0xC88 - 0x998];
    s32 iC88;
    u8 padC8C[0x1750 - 0xC8C];
    C_008621F8 v1750;
    C_008621F8 v1760;
};
extern "C" void func_00921910(O_00921A40* self, C_008621F8 a, C_008621F8 b, s32 c, s32 d, f32 e, f32 f);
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
