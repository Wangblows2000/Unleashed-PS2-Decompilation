/* t26: ENM_NIGH 0x008F1170, 424 bytes. Cast a short ray downward from a point; on a hit snap the vector at +0xAE0 to the hit point and return 1, otherwise refresh the height at +0xAE4 when far enough above ground and return 0; roles TENTATIVE. */
#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548();
    C_00866548(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_00866548(const C_00866548* in);
    virtual ~C_00866548() {}
};
extern "C" void func_001F94C0(C_00866548* out);
extern "C" void func_001F9760(C_00866548* out, const C_00866548* in);
inline C_00866548::C_00866548() { func_001F94C0(this); }
inline C_00866548::C_00866548(const C_00866548* in) { func_001F9760(this, in); }
extern "C" void* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(s32* r, void* p);
extern "C" s32 func_00201E90(s32* r, C_00866548* n, C_00866548* p, C_00866548* s, C_00866548* e, s32 m);
extern "C" C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_008D0250(void* a, const C_00866548& b);
extern "C" C_00866548 func_008F0CC0(u8* self);
extern "C" s32 func_008F1170(u8* self, const C_00866548* from) {
    s32 r;
    C_00866548 p;
    C_00866548 n;
    C_00866548 s(from);
    s.y += 0.5f;
    C_00866548 e = func_008D1D10(s, C_00866548(0.0f, -3.0f, 0.0f));
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    if (func_00201E90(&r, &n, &p, &s, &e, D_00872FAC)) {
        func_008D0250(self + 0xAE0, n);
    } else {
        bool b = *(f32*)(self + 0x524) - func_008F0CC0(self).y >= 2.5f;
        if (b) {
            *(f32*)(self + 0xAE4) = func_008F0CC0(self).y;
        }
        return 0;
    }
    return 1;
}
