#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Prm { u8 pad[0x1C]; f32 f1C; };
extern "C" {
extern const u32 D_00977658[];
u8* func_00164070(void* p);
Prm* func_002EEE00();
void func_008DF9D0(u8* o);
CVector_ENM_NIGH func_008D0250(void* a, const void* b);
CVector_ENM_NIGH func_001F93C0(const void* v);
s32 func_00278A50(u8* o);
CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
s32 func_008DF940(u8* o, const CVector_ENM_NIGH& v);
s32 func_008DF980(u8* o, s32 a, s32 b, s32 c);
void func_008FBF00(u8* o, s32 a, s32 b, s32 c, f32 t);
void func_001F94D0(void* v, f32 s);
s32 func_00680488();
void func_008E00F0(u8* o, s32 id);
void func_008FBD00(u8* o, u32 a);
f32 func_001F96E0(const void* a, const void* b);
}
inline s32 Rand(f32 m) { return (s32)(m * (4.656613e-10f * (f32)func_00680488())); }
extern "C" void EnmThunderFloat_CStateDamage_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    func_008DF9D0(o);
    *(s32*)(o + 0xBF4) = 1;
    *(s32*)(o + 0xC80) = 0;
    *(s32*)(o + 0xC8C) = 0;
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    func_008D0250(o + 0xB10, o + 0xB60);
    CVector_ENM_NIGH n = func_001F93C0(o + 0xB10);
    if (func_00278A50(o)) {
        switch (*(s32*)(o + 0xA64)) {
        case 0: {
            if (*(s32*)(o + 0xBD8) != 0 && func_00278A50(o)) {
                *(s32*)(self + 0x64) = *(u8*)(o + 0xA74);
            } else {
                *(s32*)(self + 0x64) = 0;
            }
            func_008D0250(self + 0x70, o + 0x520);
            f32 dot = func_001F96E0(o + 0xB60, o + 0xAF0);
            s32 z = 0;
            if (*(f32*)(o + 0xB60) == 0.0f && *(f32*)(o + 0xB68) == 0.0f && *(f32*)(o + 0xB64) == 0.0f) z = 1;
            if (dot > 0.0f) {
                if (!z) {
                    func_008FBF00(o, 7, 0, 1, 0.2f);
                } else if (z) {
                    func_008FBF00(o, 0, 0, 1, 0.2f);
                }
            } else {
                if (!z) {
                    func_008FBF00(o, 8, 0, 1, 0.2f);
                } else if (z) {
                    func_008FBF00(o, 0, 0, 1, 0.2f);
                }
            }
            if (Rand(2.0f) == 0) func_008E00F0(o, 0x33DAE);
            break;
        }
        default: {
            s32 a = func_008DF940(o, func_008D29C0(n));
            s32 d = func_008DF980(o, *(s32*)(o + 0xBBC), a, 0x8000);
            *(s32*)(o + 0xBBC) = *(s32*)(o + 0xBBC) + d;
            func_008DF9D0(o);
            func_008FBF00(o, 0, 0, 1, 0.2f);
            func_001F94D0(o + 0xB10, 0.5f);
            if (Rand(2.0f) == 0) func_008E00F0(o, 0x23DAE);
            break;
        }
        }
    } else {
        func_008E00F0(o, 0x93DAE);
        func_008FBD00(o, D_00977658[0]);
        return;
    }
    *(s32*)(o + 0xBE4) = 1;
    *(s32*)(o + 0xBD0) = 1;
    *(s32*)(o + 0xBD4) = 1;
    *(f32*)(o + 0xB24) = func_002EEE00()->f1C;
}
