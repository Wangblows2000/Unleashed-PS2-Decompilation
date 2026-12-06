#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_00866548() {}
};
struct M40 { f32 m[16]; M40() {} M40(const M40&); };
extern "C" {
u8* func_00164070(void* p);
C_00866548 func_009691D0(void* o, s32 a);
C_00866548 func_008D0250(void* a, const C_00866548& b);
M40 func_001FA1B0(void* p);
C_00866548 func_008D0240(const M40& m, const C_00866548& v);
C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
C_00866548 func_008D2A00(const C_00866548& a, const C_00866548& b);
void func_00278B40(void* o, C_00866548* v);
void func_009695F0(void* o, s32 a);
void func_00969BF0(void* o, s32 a, s32 b, s32 c, f32 k);
void func_00969990(void* o, const C_00866548& v, s32 n);
}
extern "C" void EnmSpooky_CStateReleased_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    *(s32*)(self + 0x68) = 0;
    func_008D0250(self + 0x70, func_009691D0(o, 0));
    switch (*(s32*)(o + 0xBB4)) {
    case 0:
        M40 m = func_001FA1B0(o + 0x530);
        C_00866548 up(0.0f, 0.14999999105930328f, 0.0f);
        C_00866548 a = func_008D0240(m, up);
        C_00866548 b = func_008D2A00(func_008D1D10(*(C_00866548*)(o + 0x520), up), a);
        func_00278B40(o, &b);
        *(s32*)(self + 0x64) = 0;
        break;
    case 10:
    case 8:
    case 9:
        *(s32*)(self + 0x64) = 1;
        *(s32*)(o + 0xA1C) = 1;
        break;
    case 6:
    case 4:
        *(s32*)(self + 0x64) = 2;
        *(s32*)(o + 0xA10) = 0;
        func_009695F0(o, 2);
        func_00969BF0(o, 0x1A, 0, 0, 1.0f);
        break;
    default:
        *(s32*)(self + 0x64) = 2;
        func_00969990(o, func_008D2A00(*(C_00866548*)(o + 0x520), func_009691D0(o, 0)), 0x7FFF);
        *(s32*)(o + 0xA10) = 0;
        func_00969BF0(o, 7, 0, 1, 1.0f);
        break;
    }
}
