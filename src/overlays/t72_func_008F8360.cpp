#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" {
extern u8 D_009764D8[];
extern u8 D_009764B0[];
extern u8 D_009764F0[];
extern u8 D_009764E8[];
u8* func_00164070(void* s);
f32* func_00164090(void* s);
V func_008D2A00(const V& a, const V& b);
f32 func_001F93B0(const V& a);
void Vec3_Normalize(V* a);
s32 func_008F1A90(u8* o);
u8 func_00278A50(u8* o);
s32 func_008F2460(u8* o, f32 f);
void func_008F0970(u8* o, void* p);
void func_008F1960(u8* o, s32 a, s32 b, s32 c, f32 f);
s32 func_008F2790(u8* o, s32 a);
void func_008F1B80(u8* o, s32 a);
}
extern "C" void EnmKillerBee_CStateDamage_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(f32*)(self + 0x5C) += 0.016666668f * *func_00164090(self);
    if (*(s32*)(o + 0xA18) != 0) {
        *(f32*)(o + 0xA90) *= 0.9f;
        *(f32*)(o + 0xA98) *= 0.9f;
    }
    if (*(s32*)(self + 0x80) != 0) {
        *(f32*)(self + 0x60) += 0.016666668f * *func_00164090(self);
        V d = func_008D2A00(*(V*)(o + 0x520), *(V*)(self + 0x90));
        d.y = 0.0f;
        f32 r = *(f32*)(o + 0xC68);
        if (*(f32*)(self + 0x60) > 1.0f || func_001F93B0(d) >= r * r) {
            *(s32*)(self + 0x80) = 0;
        }
    }
    if (*(s32*)(self + 0x80) != 0) {
        V c(*(V*)(o + 0xA90));
        c.y = 0.0f;
        Vec3_Normalize(&c);
        *(f32*)(o + 0xA90) = c.x * *(f32*)(o + 0xC6C);
        *(f32*)(o + 0xA98) = c.z * *(f32*)(o + 0xC6C);
    }
    if (func_008F1A90(o)) {
        if (func_00278A50(o)) {
        s32 st = *(s32*)(self + 0x64);
        if (st == 0) {
            switch (*(s32*)(o + 0xC54)) {
            case 0:
                if (*(s32*)(self + 0x80) == 0) {
                    if (func_008F2460(o, *(f32*)(o + 0x9F8))) {
                        func_008F0970(o, D_009764D8);
                        return;
                    } else {
                        func_008F0970(o, D_009764B0);
                    }
                    return;
                }
                break;
            case 1:
                if (*(s32*)(o + 0xA18) != 0 || *(f32*)(o + 0x524) < *(f32*)(self + 0x74) - 2.0f) {
                    func_008F1960(o, 0x17, 0, 0, 0.2f);
                    *(s32*)(self + 0x64) = 1;
                }
                break;
            case 2:
                func_008F1960(o, 6, 0, 0, 0.2f);
                *(s32*)(self + 0x64) = 2;
                break;
            case 4:
                if (*(s32*)(o + 0xA18) != 0 || *(f32*)(o + 0x524) < *(f32*)(self + 0x74) - 2.0f) {
                    func_008F1960(o, 0x17, 0, 0, 0.2f);
                    *(s32*)(self + 0x64) = 3;
                }
                break;
            case 3:
                func_008F0970(o, D_009764F0);
                return;
            }
        } else if (st == 1) {
            if (func_008F2460(o, *(f32*)(o + 0x9F8))) {
                func_008F0970(o, D_009764D8);
                        return;
            } else {
                func_008F0970(o, D_009764B0);
            }
            return;
        } else if (st == 2) {
            if (*(s32*)(o + 0xA18) != 0 || *(f32*)(o + 0x524) < *(f32*)(self + 0x74) - 2.0f) {
                if (func_008F2460(o, *(f32*)(o + 0x9F8))) {
                    func_008F0970(o, D_009764D8);
                        return;
                } else {
                    func_008F0970(o, D_009764B0);
                }
                return;
            }
        } else if (st == 3) {
            if (func_008F2460(o, *(f32*)(o + 0x9F8))) {
                func_008F0970(o, D_009764D8);
                        return;
            } else {
                func_008F0970(o, D_009764B0);
            }
            return;
        }
        } else {
            func_008F0970(o, D_009764E8);
            return;
        }
    }
    if (*(f32*)(self + 0x5C) > 0.5f && *(s32*)(self + 0x6C) != 0 && *(s32*)(o + 0xA14) != 0) {
        if (*(s32*)(self + 0x68) == 0xA1CAE) {
            if (func_008F2790(o, 1)) {
                func_008F1B80(o, *(s32*)(self + 0x68));
                *(s32*)(self + 0x6C) = 0;
                *(f32*)(self + 0x5C) = 0.0f;
            }
        } else if (*(f32*)(o + 0xA94) < 0.0f && func_008F2790(o, 0)) {
            func_008F1B80(o, *(s32*)(self + 0x68));
            *(s32*)(self + 0x6C) = 0;
            *(f32*)(self + 0x5C) = 0.0f;
        }
    }
    if (*(s32*)(o + 0xA2C) != 0) {
        if (*(s32*)(o + 0xC54) == 2 && *(s32*)(self + 0x64) == 0) *(s32*)(o + 0xA18) = 0;
        if (*(s32*)(o + 0xA18) == 0) *(f32*)(o + 0xAF4) = 30.0f;
    }
}
