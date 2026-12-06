#include "common.h"
extern "C" void func_001F94C0(void* d);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct Hit_008D2560 {
    u8 hit;
    u8 pad[0xF];
    CVector_ENM_NIGH p;
    CVector_ENM_NIGH n;
    u32 extra[4];
    Hit_008D2560() : hit(0), p(0.0f, 1.0f, 0.0f), n(0.0f, 0.0f, 0.0f) {}
};
struct StaticVec { f32 x; f32 y; f32 z; void* vptr; };
extern "C" {
extern StaticVec D_00983270;
extern u8 D_00983258[];
extern u8 D_00866548[];
extern s8 D_00874140;
extern s32 D_0087413C;
extern f32 D_008709B4;
void func_00539F80(void* obj, void* dtor, void* chain);
void CVector_vfunc00_ENM_NIGH(void* p, s32 f);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_00212DD0(void* a, CVector_ENM_NIGH* v);
void func_002119A0(void* a, CVector_ENM_NIGH* v);
f32 func_001EC4E0(f32 v);
void func_0020F470(void* a, f32 v);
CVector_ENM_NIGH func_00212E20(void* a);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F93B0(CVector_ENM_NIGH* v);
void func_00361250(void* a, void* b);
CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
void func_00211A00(void* a, Hit_008D2560* h, const CVector_ENM_NIGH& v, s32 n, f32 k);
f32 func_001F96E0(void* a, void* b);
void func_001F9A70(void* a, void* b, void* c);
void func_001F94D0(void* v, f32 k);
s32 func_00278A50(void* s);
s32 func_00405D70(void* p);
void func_008D4B80(void* s, s32 a, s32 b, CVector_ENM_NIGH* v);
void func_008D2A70(void* s, s32 a);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 k);
void func_001F92E0(CVector_ENM_NIGH* d, const CVector_ENM_NIGH& s);
u8* func_00212E80(void* a);
CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH& v, f32 k);
void func_00278B40(void* s, const CVector_ENM_NIGH& v);
}
extern "C" void func_008D2560(u8* s, f32 dt) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b;
    func_008D0250(&a, *(CVector_ENM_NIGH*)(s + 0x520));
    CVector_ENM_NIGH c = func_008D1D10(*(CVector_ENM_NIGH*)(s + 0xCC0), *(CVector_ENM_NIGH*)(s + 0xD20));
    func_00212DD0(*(void**)(s + 0xA6C), &a);
    func_002119A0(*(void**)(s + 0xA6C), &c);
    D_0087413C = 1;
    func_0020F470(*(void**)(s + 0xA6C), func_001EC4E0(dt));
    func_008D0250(&b, func_00212E20(*(void**)(s + 0xA6C)));
    D_0087413C = 0;
    {
        CVector_ENM_NIGH d = func_008D2A00(b, a);
        func_001F93B0(&d);
    }
    func_00361250(*(void**)(s + 0xA6C), s + 0xD20);
    Hit_008D2560 h;
    func_00211A00(*(void**)(s + 0xA6C), &h, func_008D29C0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (h.hit) {
        if (s[0xA10] == 0 && func_001F96E0(&h.p, s + 0xCC0) < 0.0f) {
            {
                func_001F9A70(s + 0xCC0, s + 0xCC0, &h.p);
                if (s[0xA21] == 1) {
                    func_001F94D0(s + 0xCC0, 0.4f);
                    if (func_001F96E0(s + 0xCC0, &h.p) < 4.0f) {
                        if (func_00278A50(s) && *(s32*)(s + 0xA88) != 0 && s[0xA10] == 0) {
                            func_008D4B80(s, func_00405D70(*(void**)(s + 0x10E8)), 1, &b);
                        }
                        s[0xA10] = 1;
                        s[0xA21] = 0;
                        func_008D2A70(s, 0);
                    } else {
                        s[0xA10] = 0;
                    }
                } else {
                    func_001F94D0(s + 0xCC0, 0.2f);
                    s[0xA10] = 1;
                    func_008D2A70(s, 0);
                }
                func_001F92E0(&b, func_008D29B0(*(CVector_ENM_NIGH*)(s + 0xCC0), D_008709B4));
            }
        }
        func_008D0250(s + 0xCD0, h.p);
    } else {
        s[0xA10] = 0;
        *(f32*)(s + 0xCD0) = 0.0f;
        *(f32*)(s + 0xCD4) = 1.0f;
        *(f32*)(s + 0xCD8) = 0.0f;
        if (s[0xA21]) {
            if (*(s32*)(func_00212E80(*(void**)(s + 0xA6C)) + 4) > 0) {
                u8* t = *(u8**)func_00212E80(*(void**)(s + 0xA6C));
                CVector_ENM_NIGH n(*(f32*)(t + 0x10), *(f32*)(t + 0x14), *(f32*)(t + 0x18));
                f32 dd = func_001F96E0(&n, s + 0xCC0);
                if (dd < 0.0f) {
                    CVector_ENM_NIGH e = func_008D2A00(*(CVector_ENM_NIGH*)(s + 0xCC0), func_008D29A0(n, 1.2f * dd));
                    func_008D0250(s + 0xCC0, e);
                }
            }
        }
    }
    if (!D_00874140) {
        D_00983270.vptr = D_00866548;
        D_00983270.x = 0.0f;
        D_00983270.y = 1.0f;
        D_00983270.z = 0.0f;
        func_00539F80(&D_00983270, (void*)CVector_vfunc00_ENM_NIGH, D_00983258);
        D_00874140 = 1;
    }
    func_00278B40(s, b);
}
