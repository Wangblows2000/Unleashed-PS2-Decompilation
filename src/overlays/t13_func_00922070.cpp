#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, void* src);
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548() { func_001F94C0(this); }
    C_00866548(void* src) { func_001F9760(this, src); }
    C_00866548(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~C_00866548() {}
};
extern "C" void* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(void* h, void* p);
extern "C" s32 func_00201E90(void* h, C_00866548& c, C_00866548& a, C_00866548& b, C_00866548& d, s32 k);
extern "C" C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_008D0250(void* p, C_00866548& c);
extern "C" C_00866548 func_00922820(u8* self);
extern "C" s32 func_00922070(u8* self, void* src) {
    C_00866548 a;
    C_00866548 b(src);
    C_00866548 d = func_008D1D10(b, C_00866548(0.0f, -5.0f, 0.0f));
    C_00866548 c;
    u32 h;
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    if (func_00201E90(&h, c, a, b, d, D_00872FAC)) {
        func_008D0250(self + 0xCF0, c);
    } else {
        *(f32*)(self + 0xCF4) = func_00922820(self).y;
    }
    return 1;
}
