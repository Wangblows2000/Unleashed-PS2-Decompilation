#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548(const C_00866548& o) { func_001F9760(this, &o); }
    virtual ~C_00866548() {}
};
struct G { char pad[0xD0]; C_00866548 vD0; char pad1[0xF0 - 0xE0]; C_00866548 vF0; };
extern "C" G* D_00872F48;
extern "C" C_00866548 func_009691D0(void* self, s32 flag) {
    if (flag) return D_00872F48->vF0;
    return D_00872F48->vD0;
}
