#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
class UnkVirt_008DCD20 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32 a, s32 b);
};
struct S72 { u32 w[18]; };
extern "C" {
extern void* D_00872CD8;
extern s8 D_00873FAC;
extern u8 D_009484D0[];
extern u8 D_009485C0[];
extern u8 D_008627E0[];
extern u8 D_00862810[];
extern u8 D_008621F8[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void* func_000E5540(void* h, s32 n);
void Gimmick_Construct2(void* self, void* src, void* h);
void NNModel_Construct(void* p);
void NNTexList_Construct(void* p);
void CVector_Construct_ENM_DAY(void* p);
void func_008DC580(void* p, s32 f);
void __construct_array(void* p, void* ctor, void* dtor, u32 size, u32 n);
void func_001F94C0(void* p);
u32 func_0010BB70(void* p);
void func_008DD300(void* p);
void func_008DD3B0(void* p);
CVector_ENM_DAY func_001F9D00(void* p);
void func_001F80F0(void* p, const CVector_ENM_DAY& v);
}
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_00873FAC) {
            TMainTask_Construct(D_009484D0);
            func_00539F80(D_009484D0, (void*)TMainTask_Destruct, D_009485C0);
            D_00873FAC = 1;
        }
        D_00872CD8 = D_009484D0;
    }
    return D_00872CD8;
}
extern "C" u8* EnmEggFlameCyclone_Construct_ENM_DAY(u8* self, S72* src, u32* out, f32 a, f32 b) {
    Gimmick_Construct2(self, src, func_000E5540(Heap(), 8));
    *(void**)(self + 0x1C) = D_008627E0;
    *(void**)(self + 0x48) = D_00862810;
    self[0x170] = 0;
    *(S72*)(self + 0x174) = *src;
    NNModel_Construct(self + 0x1BC);
    NNTexList_Construct(self + 0x1DC);
    *(s32*)(self + 0x1F4) = 0;
    *(s32*)(self + 0x1F8) = 0;
    *(s32*)(self + 0x1FC) = 0;
    self[0x200] = 0;
    self[0x201] = 0;
    *(s32*)(self + 0x204) = 0;
    *(s32*)(self + 0x208) = 0;
    *(f32*)(self + 0x20C) = b;
    *(f32*)(self + 0x210) = a;
    *(s32*)(self + 0x214) = 0;
    __construct_array(self + 0x220, (void*)CVector_Construct_ENM_DAY, (void*)func_008DC580, 0x50, 0x30);
    *(void**)(self + 0x112C) = D_008621F8;
    func_001F94C0(self + 0x1120);
    *(s32*)(self + 0x1130) = 0;
    *(s32*)(self + 0x1134) = -1;
    *(f32*)(self + 0x1A8) = 1.0f;
    *out = func_0010BB70(self + 0x20);
    func_008DD300(self);
    func_008DD3B0(self);
    func_001F80F0(self, func_001F9D00(self + 0xC0));
    ((UnkVirt_008DCD20*)self)->v19(4, 0x7D0);
    return self;
}
