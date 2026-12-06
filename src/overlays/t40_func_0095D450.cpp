#include "common.h"
extern "C" void func_00517E30(void*, const void*);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const void* p) { func_00517E30(this, p); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct Q { f32 x, y, z, w; };
struct M40 { f32 m[16]; };
struct K34 { u8 pad[0x34]; f32 f34; };
extern "C" {
extern CVector_ENM_NIGH D_00880F30;
extern CVector_ENM_NIGH D_007C2DD0;
extern CVector_ENM_NIGH D_007A7090;
K34* func_002EE590();
K34* func_002EE3E0();
void func_00278A30(void* s, f32 k);
Q func_00516E40(const void* p);
void func_001FA130(void* m, const CVector_ENM_NIGH& t, const Q& r, const CVector_ENM_NIGH& sc);
void func_00278B20(void* s, void* p);
void func_00278B80(void* s, void* p);
void func_00278B10(void* s, f32 a, f32 b, f32 c);
M40 func_001F8A30(const void* q);
CVector_ENM_NIGH func_008D0240(const M40& m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
s32 func_0095EC00(void* s, void* p);
void func_00279180(void* s);
void func_0095F6A0(void* s);
}
extern "C" void func_0095D450(u8* s) {
    func_00278A30(s, *(s32*)(s + 0x9EC) ? func_002EE590()->f34 : func_002EE3E0()->f34);
    func_001FA130(s + 0x4D0, CVector_ENM_NIGH(s + 0x99C), func_00516E40(s + 0x9A8),
                  CVector_ENM_NIGH(*(f32*)(s + 0x9D4), *(f32*)(s + 0x9D4), *(f32*)(s + 0x9D4)));
    func_00278B20(s, s + 0x99C);
    func_00278B80(s, s + 0x9A8);
    func_00278B10(s, *(f32*)(s + 0x9D4), *(f32*)(s + 0x9D4), *(f32*)(s + 0x9D4));
    func_008D0250(s + 0xA70, func_008D0240(func_001F8A30(s + 0x530), D_00880F30));
    *(s32*)(s + 0xA6C) = func_0095EC00(s, s + 0xA70);
    func_00279180(s);
    func_0095F6A0(s);
    func_008D0250(s + 0xA80, D_007C2DD0);
    func_008D0250(s + 0xA90, D_007C2DD0);
    func_008D0250(s + 0xAA0, D_007A7090);
    *(s32*)(s + 0xAB0) = 0;
    *(f32*)(s + 0xAB4) = 1.0f;
    *(s32*)(s + 0xAB8) = 0;
    *(s32*)(s + 0xB00) = 0;
    *(s32*)(s + 0xB04) = 0;
    *(s32*)(s + 0xB08) = 0;
    *(s32*)(s + 0xA20) = 1;
    *(s32*)(s + 0xA40) = 1;
    *(s32*)(s + 0xA34) = 0;
    *(s32*)(s + 0xA2C) = 0;
    *(s32*)(s + 0xA48) = 0;
    *(s32*)(s + 0xA4C) = 0;
    *(s32*)(s + 0xA3C) = 0;
    *(s32*)(s + 0xA30) = 0;
    *(s32*)(s + 0xA28) = 0;
    *(s32*)(s + 0xA24) = 0;
    *(u8*)(s + 0xB20) = 0;
    *(s32*)(s + 0xA44) = 0;
    *(s32*)(s + 0xA38) = 0;
    *(s32*)(s + 0xA60) = 0;
    *(s32*)(s + 0xA64) = 0;
    *(s32*)(s + 0xA68) = 0;
    *(s32*)(s + 0xB24) = 0;
    *(s32*)(s + 0xB30) = *(s32*)(s + 0x9DC);
    *(s32*)(s + 0xB10) = 0;
    *(f32*)(s + 0xB1C) = 0.5f;
    *(s32*)(s + 0xC98) = 0;
    *(s32*)(s + 0xCA0) = 0;
    *(s32*)(s + 0xCA4) = 0;
    *(s32*)(s + 0xA1C) = 0;
}
