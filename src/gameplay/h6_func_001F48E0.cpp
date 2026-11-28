#include "common.h"
class H6G;
extern H6G* D_00872F70;
struct H6T {
    s32 i;
    f32 f;
};
extern "C" void func_0011A930(H6G* a, void* b, H6T* out);
extern "C" void func_00116B70(H6G* a, H6T* b);
extern "C" void func_00116BB0(H6G* a, void* b);
extern "C" void func_001F48E0(u8* self, void* a1) {
    H6T t;
    func_0011A930(D_00872F70, a1, &t);
    func_00116B70(D_00872F70, &t);
    func_00116BB0(D_00872F70, self + 4);
    *(s32*)(self + 4) = t.i;
    *(f32*)(self + 8) = t.f;
}
