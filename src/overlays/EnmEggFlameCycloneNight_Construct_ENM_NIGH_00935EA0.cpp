#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Q { f32 x, y, z, w; };
struct P48 { s32 w[0x12]; };
class UnkVirt_00935EA0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
};
extern "C" u8 D_008698C0[];
extern "C" u8 D_008698F0[];
extern "C" u8 D_00866548[];
extern "C" {
extern void* D_00872CD8;
extern s8 D_00874258;
extern u8 D_00983830[];
extern u8 D_00983820[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000E5540(void*, s32);
void Gimmick_Construct2(u8*, P48*, void*);
void func_001F94C0(void*);
void NNModel_Construct(void*);
void NNTexList_Construct(void*);
void __construct_array(void*, void*, void*, s32, s32);
void CVector_Construct3_ENM_NIGH(void*);
void func_00935550(void*, s32);
void func_002F37A0(void*);
s32 func_0010BB70(void*);
void func_00936470(u8*);
void func_00936520(u8*);
CVector_ENM_NIGH func_001F9D00(const void*);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH*, const CVector_ENM_NIGH&);
Q func_001F8B90(const void*);
void func_001F80F0(u8*, const CVector_ENM_NIGH&);
}
inline void* GetMgrX() {
    if (!D_00872CD8) {
        if (!D_00874258) {
            TMainTask_Construct(D_00983830);
            func_00539F80(D_00983830, (void*)TMainTask_Destruct, D_00983820);
            D_00874258 = 1;
        }
        D_00872CD8 = D_00983830;
    }
    return D_00872CD8;
}
static inline void vec(u8* v) {
    *(void**)(v + 0xC) = D_00866548;
    func_001F94C0(v);
}
extern "C" u8* EnmEggFlameCycloneNight_Construct_ENM_NIGH(u8* p, P48* a, s32* out, f32 fa, f32 fb) {
    Gimmick_Construct2(p, a, func_000E5540(GetMgrX(), 8));
    *(void**)(p + 0x1C) = D_008698C0;
    *(void**)(p + 0x48) = D_008698F0;
    p[0x170] = 0;
    *(P48*)(p + 0x174) = *a;
    vec(p + 0x1C0);
    vec(p + 0x1D0);
    NNModel_Construct(p + 0x1F0);
    NNTexList_Construct(p + 0x210);
    *(s32*)(p + 0x228) = 0;
    *(s32*)(p + 0x22C) = 0;
    *(s32*)(p + 0x230) = 0;
    p[0x234] = 0;
    p[0x235] = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23C) = 0;
    *(f32*)(p + 0x240) = fb;
    *(f32*)(p + 0x244) = fa;
    *(s32*)(p + 0x248) = 0;
    __construct_array(p + 0x250, (void*)CVector_Construct3_ENM_NIGH, (void*)func_00935550, 0x90, 0x20);
    vec(p + 0x1450);
    *(s32*)(p + 0x1460) = 0;
    *(s32*)(p + 0x1464) = -1;
    *(s32*)(p + 0x1468) = 0;
    *(s32*)(p + 0x146C) = 0;
    func_002F37A0(p + 0x1470);
    *(f32*)(p + 0x1A8) = 1.0f;
    *out = func_0010BB70(p + 0x20);
    func_00936470(p);
    func_00936520(p);
    func_008D0250((CVector_ENM_NIGH*)(p + 0x1C0), func_001F9D00(p + 0xC0));
    *(Q*)(p + 0x1E0) = func_001F8B90(p + 0xC0);
    *(f32*)(p + 0x1D0) = 1.0f;
    *(f32*)(p + 0x1D4) = 1.0f;
    *(f32*)(p + 0x1D8) = 1.0f;
    func_001F80F0(p, func_001F9D00(p + 0xC0));
    ((UnkVirt_00935EA0*)p)->v19(4, 0x7D0);
    return p;
}
