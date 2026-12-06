#include "common.h"
class H6G;
extern H6G* D_00872F70;
struct H6T {
    s32 i;
    f32 f;
};
extern "C" void func_00116B70(H6G* a, H6T* b);
extern "C" void func_00116BB0(H6G* a, void* b);
extern "C" void* SquirrelObject_OperatorAssign(u8* self, u8* src) {
    H6T t;
    t.i = *(s32*)(src + 4);
    t.f = *(f32*)(src + 8);
    func_00116B70(D_00872F70, &t);
    func_00116BB0(D_00872F70, self + 4);
    *(s32*)(self + 4) = t.i;
    *(f32*)(self + 8) = t.f;
    return self;
}
/* SquirrelObject_OperatorAssign was func_001F4810 (address 0x001F4810); evidence: analysis/naming/names.csv */
