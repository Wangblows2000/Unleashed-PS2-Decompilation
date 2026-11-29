#include "common.h"
extern "C" void func_001F94C0(void* v);
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548();
    virtual ~C_00866548() {}
};
inline C_00866548::C_00866548() { func_001F94C0(this); }
struct M40 { char b[0x40]; };
extern "C" {
s32 func_00680488();
C_00866548 func_001FA620(const M40* m, const C_00866548* v);
C_00866548 func_008D0250(const void* a, const void* b);
C_00866548 func_001F9D00(const M40* m);
C_00866548 func_001F9C80(const M40* m);
C_00866548 func_008D29B0(const C_00866548& a, f32 k);
C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
C_00866548 func_008D2A00(const void* a, const void* b);
C_00866548 func_001F93C0(const void* p);
void func_001F94D0(void* v, f32 k);
f32 func_001F93A0(void* v);
void func_001FA490(void* d, const void* s);
}
extern "C" void func_00935730(u8* s, const M40* m) {
    C_00866548 r;
    C_00866548 a;
    r.x = 0.1f * (f32)(func_00680488() % 5 - 2);
    r.y = 0.1f * (f32)(func_00680488() % 5 - 2);
    r.z = 0.1f * (f32)(func_00680488() % 5 - 2);
    func_008D0250(&r, &func_001FA620(m, &r));
    func_008D0250(&a, &func_008D1D10(func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9C80(m), *(f32*)(s + 8))), r));
    func_008D0250(s + 0x10, &func_001F9D00(m));
    func_008D0250(s + 0x20, s + 0x10);
    func_008D0250(s + 0x30, &func_008D29B0(func_001F93C0(&func_008D2A00(&a, s + 0x10)), 0.05f * (f32)(func_00680488() % 5 + 1)));
    func_001F94D0(s + 0x30, 4.0f);
    if (func_001F93A0(s + 0x30) <= 0.0f) {
        func_008D0250(s + 0x30, &func_008D29B0(func_001F9C80(m), 0.1f));
    }
    *(s32*)(s + 4) = 0;
    *(f32*)(s + 0x40) = 1.0f;
    *(f32*)(s + 0x44) = 0.1f;
    *(s32*)(s + 0xC) = 0;
    func_001FA490(s + 0x50, m);
}
