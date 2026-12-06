#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_008E9B50_B {
public:
    virtual ~UnkVirt_008E9B50_B();
};
class UnkVirt_008E9B50 : public UnkVirt_008E9B50_B {
public:
    u16 unk4;
    s16 unk6;
};
extern "C" {
extern u8 D_00866FC0[];
extern u8 D_00866FF0[];

extern void* D_00873234;
extern s8 D_00874144;
extern s32 D_0087416C;
extern s8 D_00874168;
extern u8 D_00983290[];
extern u8 D_00983560[];
extern u8 D_00983550[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
void func_002C5D30(s32 id, const CVector_ENM_NIGH& v, s32 a, s32 b, f32 k);
void func_008D7790(void* p);
void DisplayerBase_Destruct(void* p, s32 a);
void Enemy_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983560);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" u8* EnmDarkFloatCannonShot_Destruct_ENM_NIGH(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00866FC0;
        *(void**)(self + 0x48) = D_00866FF0;
        {
        CVector_ENM_NIGH v(*(CVector_ENM_NIGH*)(self + 0x520));
        func_002C5D30(0x83DAE, v, 0, 0, 500.0f);
        if (func_002AF860(GetMgr(), *(s32*)(self + 0x700))) {
            func_002AFBD0(GetMgr(), *(s32*)(self + 0x700));
        }
        UnkVirt_008E9B50* p = *(UnkVirt_008E9B50**)(self + 0x644);
        if (p) {
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) {
                    delete p;
                }
            }
            *(UnkVirt_008E9B50**)(self + 0x644) = 0;
        }
        UnkVirt_008E9B50* p2 = *(UnkVirt_008E9B50**)(self + 0x648);
        if (p2) {
            if (p2->unk4 != 0) {
                if (--p2->unk6 == 0) {
                    delete p2;
                }
            }
        }
        UnkVirt_008E9B50_B* q = *(UnkVirt_008E9B50_B**)(self + 0x640);
        if (q) delete q;
        if (self[0x590]) {
            if (D_0087416C > 0) {
                if (--D_0087416C == 0) {
                    func_008D7790(D_00983550);
                    D_00874168 = 0;
                }
                self[0x590] = 0;
            }
        }
        }
        ((CVector_ENM_NIGH*)(self + 0x6F0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        ((CVector_ENM_NIGH*)(self + 0x6E0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        ((CVector_ENM_NIGH*)(self + 0x6D0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        ((CVector_ENM_NIGH*)(self + 0x6C0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        ((CVector_ENM_NIGH*)(self + 0x6B0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        ((CVector_ENM_NIGH*)(self + 0x6A0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        DisplayerBase_Destruct(self + 0x660, -1);
        ((CVector_ENM_NIGH*)(self + 0x650))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
        if (self + 0x5A0) {
            ((CVector_ENM_NIGH*)(self + 0x610))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
            ((CVector_ENM_NIGH*)(self + 0x600))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
            if (self + 0x5A0) {
                ((CVector_ENM_NIGH*)(self + 0x5B0))->CVector_ENM_NIGH::~CVector_ENM_NIGH();
            }
        }
        Enemy_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
