#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct V3 { u8 raw[0xC]; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    CVector_ENM_NIGH(const V3* in);
    CVector_ENM_NIGH(f32 s) : x(s), y(s), z(s) {}
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" void func_001F94C0(CVector_ENM_NIGH* p);
extern "C" void func_00517E30(CVector_ENM_NIGH* out, const V3* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const V3* in) { func_00517E30(this, in); }
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983580[];
extern u8*** D_00872D68;
extern u8 D_00975650[];
extern void* D_00975600[];
extern void* D_00975610[];
extern void* D_009755E0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
s32 func_002AF860(void* mgr, s32 id);
s32 func_002AFA30(void* mgr, s32 id, M40* m);
u8* func_002AFD00(void* mgr, s32 id);
u8* func_00164070(void* s);
s32 func_00278A00(u8* o);
void func_001FA0A0(M40* m);
void func_001F9D70(M40* m, const V& v);
V func_001F9D00(const M40* m);
V func_001F9CF0(const M40* m);
V func_008D29B0(const V& a, f32 k);
V func_008D1D10(const V& a, const V& b);
V func_008D0240(const M40& m, const V& v);
V func_008D0250(void* a, const void* b);
V func_008D2A00(const V& a, const V& b);
V func_008DEE50(void* a, const void* b);
void Vec3_Normalize(void* v);
V func_008D29A0(const V& a, f32 k);
M40 func_001FA410(const V& v);
void func_008E00F0(u8* o, s32 a);
void func_002F9510(void* a, u8* o);
void func_008DEEA0(u8* o, void* p);
void func_008E5A70(u8* o, void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983580);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
inline u8* GetPl() {
    u8** q = *D_00872D68;
    return q ? *q : 0;
}
extern "C" void EnmDarkFloatCannon_CStateSpawn_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    switch (*(s32*)(self + 0x80)) {
    case 0:
        if (func_00278A00(o)) {
            if (*(s32*)(o + 0x9E8) == 1) {
                *(s32*)(o + 0xBC4) = 1;
                *(s32*)(self + 0x80) = 200;
                break;
            }
            M40 m;
            V a;
            V b((V3*)(GetPl() + 0x14C));
            func_001FA0A0(&m);
            func_001F9D70(&m, *(V*)(o + 0x520));
            func_001F9D70(&m, func_008D1D10(func_001F9D00(&m), func_008D29B0(func_001F9CF0(&m), 0.5f)));
            func_008D0250(self + 0x60, &func_008D0240(m, V(0.0f)));
            func_008D0250(self + 0x70, &func_008D2A00(b, *(V*)(self + 0x60)));
            Vec3_Normalize(self + 0x70);
            m = func_001FA410(func_008D1D10(*(V*)(self + 0x60), func_008D29A0(*(V*)(self + 0x70), *(f32*)(self + 0x8C))));
            *(s32*)(self + 0x84) = func_002AF780(GetMgr(), 0x34, &m, 0, 0);
            func_008E00F0(o, 0x1CAE);
            *(s32*)(self + 0x80) = 100;
        }
        break;
    case 100: {
        *(s32*)(o + 0xBC4) = 1;
        *(f32*)(self + 0x8C) -= 0.2f;
        M40 r = func_001FA410(func_008D1D10(*(V*)(self + 0x60), func_008D29A0(*(V*)(self + 0x70), *(f32*)(self + 0x8C))));
        func_002AFA30(GetMgr(), *(s32*)(self + 0x84), &r);
        if (*(f32*)(self + 0x8C) < -1.0f) {
            if (func_002AF860(GetMgr(), *(s32*)(self + 0x84))) {
                u8* r = func_002AFD00(GetMgr(), *(s32*)(self + 0x84));
                *(u8*)(*(u8**)(r + 4) + 0x23) = 1;
                if (*(void**)(o + 0xA20)) func_002F9510(*(void**)(o + 0xA20), o);
                *(s32*)(self + 0x80) = 200;
            }
        }
        break;
    }
    case 200:
        if (!func_002AF860(GetMgr(), *(s32*)(self + 0x84))) {
            func_008DEEA0(o, D_00975650);
            *(s32*)(self + 0x80) = 1;
        }
        break;
    case 1:
        if (*(s32*)(o + 0xBCC) == 0) {
            if (*(s32*)(o + 0x9F8) == 1) {
                func_008E5A70(o, D_00975600[0]);
            } else if (*(s32*)(o + 0x9F8) == 2) {
                func_008E5A70(o, D_00975610[0]);
            } else {
                func_008DEE50(o + 0xB70, o + 0x9A4);
                *(s32*)(self + 0x80) = 2;
            }
        } else {
            *(s32*)(self + 0x80) = 2;
        }
        break;
    case 2:
        *(s32*)(o + 0xBC0) = 1;
        func_008E5A70(o, D_009755E0[0]);
        break;
    }
}
