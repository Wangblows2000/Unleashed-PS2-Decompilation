#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern u8 D_009764E8[];
u8* func_00164070(void* p);
CVector_ENM_NIGH func_008F0CC0(void* o);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const void* b);
s32 func_008F0C30(void* o, CVector_ENM_NIGH* v);
s32 func_008F1C20(void* o, s32 a, s32 b, s32 c);
void func_008F1C70(void* o);
f32 func_001F96E0(void* a, void* b);
s32 func_00278A50(void* p);
void func_008F1B80(void* o, s32 a);
void func_008F0970(void* o, void* p);
void func_008F1960(void* o, s32 a, s32 b, s32 c, f32 k);
void func_008F1AA0(void* o, s32 a);
}
extern "C" void EnmKillerBee_CStateDamage_vfunc04_ENM_NIGH(u8* self) {
    s32 flag;
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    *(s32*)(self + 0x64) = 0;
    *(s32*)(self + 0x68) = 0x81CAE;
    *(s32*)(self + 0x6C) = 1;
    func_008D0250(self + 0x70, func_008F0CC0(o));
    func_008D0250(o + 0xA90, *(CVector_ENM_NIGH*)(o + 0xAD0));
    CVector_ENM_NIGH d = func_008D2A00(func_008F0CC0(o), o + 0x520);
    *(s32*)(o + 0xA60) += func_008F1C20(o, *(s32*)(o + 0xA60), func_008F0C30(o, &d), 0x8000);
    func_008F1C70(o);
    f32 dist = func_001F96E0(o + 0xAD0, o + 0xA70);
    if (func_00278A50(o)) {
    flag = 0;
    switch (*(s32*)(o + 0xC54)) {
    case 0:
        if (*(s32*)(o + 0xA18) != 0 && func_00278A50(o)) {
            *(u32*)(self + 0x80) = *(u8*)(o + 0xC64);
        } else {
            *(u32*)(self + 0x80) = 0;
        }
        func_008D0250(self + 0x90, *(CVector_ENM_NIGH*)(o + 0x520));
        if (*(f32*)(o + 0xAD0) == 0.0f && *(f32*)(o + 0xAD8) == 0.0f && *(f32*)(o + 0xAD4) == 0.0f) {
            flag = 1;
        }
        if (dist > 0.0f) {
            if (!flag) {
                func_008F1960(o, 4, 0, 0, 0.2f);
            } else if (flag) {
                func_008F1960(o, 5, 0, 0, 0.2f);
            }
        } else {
            if (!flag) {
                func_008F1960(o, 4, 0, 0, 0.2f);
            } else if (flag) {
                func_008F1960(o, 5, 0, 0, 0.2f);
            }
        }
        if (*(s32*)(o + 0xA2C) != 0) {
            *(s32*)(self + 0x68) = 0;
            *(s32*)(self + 0x6C) = 0;
            *(s32*)(o + 0xA14) = 1;
            *(s32*)(o + 0xA18) = 0;
        }
        break;
    case 1:
        *(s32*)(self + 0x68) = 0xA1CAE;
        *(s32*)(o + 0xA14) = 1;
        *(s32*)(o + 0xA18) = 0;
        func_008F1960(o, 3, 0, 0, 0.2f);
        break;
    case 2:
        *(s32*)(o + 0xA14) = 1;
        *(s32*)(o + 0xA18) = 0;
        func_008F1AA0(o, 1);
        func_008F1960(o, 7, 0, 0, 0.2f);
        break;
    case 3:
        func_008F1960(o, 4, 0, 0, 0.2f);
        break;
    case 4:
        *(s32*)(self + 0x68) = 0xA1CAE;
        *(s32*)(o + 0xA14) = 1;
        func_008F1960(o, 8, 0, 0, 0.2f);
        break;
    }
    } else {
        func_008F1B80(o, 0x735AE);
        func_008F0970(o, D_009764E8);
        return;
    }
    *(s32*)(o + 0xA30) = 1;
}
