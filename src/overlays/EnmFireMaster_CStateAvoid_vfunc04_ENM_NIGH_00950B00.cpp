#include "common.h"
class CVector_ENM_NIGH { public: char pad[0xC]; virtual ~CVector_ENM_NIGH() {} };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839A0[];
extern u8 D_007C2DD0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFCB0(void* m, s32 id, s32 f);
u8* func_00164070(void* p);
CVector_ENM_NIGH func_008D0250(void* a, void* b);
void func_00921BE0(void* p, s32 n);
void func_00921CA0(void* p, s32 n);
CVector_ENM_NIGH func_00922820(void* p);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, void* b);
s32 func_00279020(void* p, const CVector_ENM_NIGH& v);
s32 func_00921890(void* p, s32 a, s32 b, s32 c);
void func_009218E0(void* p);
void func_00922D30(void* p, s32 a, s32 b, s32 c);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839A0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmFireMaster_CStateAvoid_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x80) = 0;
    *(s32*)(self + 0x88) = 0;
    *(s32*)(self + 0x84) = 0x40000000;
    *(s32*)(self + 0x8C) = 0;
    func_008D0250(self + 0x60, o + 0x520);
    func_008D0250(self + 0x70, self + 0x60);
    func_008D0250(o + 0xCD0, D_007C2DD0);
    *(s32*)(o + 0xD80) = 0;
    func_00921BE0(o, 3);
    func_00921CA0(o, 6);
    if (func_002AF860(GetMgr(), *(s32*)(o + 0x10A4))) {
        func_002AFCB0(GetMgr(), *(s32*)(o + 0x10A4), 1);
    }
    *(s32*)(o + 0xD9C) = 0;
    *(s32*)(o + 0xDA0) = 0;
    s32 r = func_00279020(o, func_008D2A00(func_00922820(o), o + 0x520));
    *(s32*)(o + 0xD5C) += func_00921890(o, *(s32*)(o + 0xD5C), r, 0x7FFF);
    func_009218E0(o);
    func_00922D30(o, 0xA33AE, 0, -1);
}
