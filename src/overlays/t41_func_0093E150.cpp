#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(void* p);
extern "C" u8 D_00866548[];
struct V { f32 x, y, z; void* vt; };
struct Q2 { f32 x, y, z, w; };
struct S {
    u8 pad0[0x1C];
    void* vt1C;
    u8 pad20[0x48 - 0x20];
    void* vt48;
    u8 pad4C[0x50 - 0x4C];
    u8 f50;
    u8 pad51[0x60 - 0x51];
    V v60;
    V v70;
    Q2 q80;
    u8 pad90[0xD0 - 0x90];
    f32 fD0;
    s32 fD4;
    u8 mD8[0x104 - 0xD8];
    f32 f104;
    f32 f108;
    s32 f10C;
};
extern "C" {
extern u8 D_00869EE0[];
extern u8 D_00869F10[];
extern void* D_00872CD8;
extern s8 D_00874258;
extern u8 D_00983830[];
extern u8 D_00983910[];
extern void* D_00872D88;
extern s8 D_00874138;
extern u8 D_00983230[];
extern u8 D_00983920[];
extern u8 D_00972290[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void* func_000E5540(void* r, s32 n);
void CGameObject3D_Construct(void* self, void* p);
void DisplayerBase_Construct2(void* p);
void func_00109ED0(void* reg, void* p);
s32 func_0010BB70(void* p);
void func_000D2990(void* p, void* self, s32 a, void* b, s32 c);
}
extern "C" CVector_ENM_NIGH func_001F9D00(const void* v);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" Q2 func_001F8B90(const void* v);
static inline void* Reg1() {
    if (!D_00872CD8) {
        if (!D_00874258) {
            TMainTask_Construct(D_00983830);
            func_00539F80(D_00983830, (void*)TMainTask_Destruct, D_00983910);
            D_00874258 = 1;
        }
        D_00872CD8 = D_00983830;
    }
    return D_00872CD8;
}
static inline void* Reg2() {
    if (!D_00872D88) {
        if (!D_00874138) {
            CMessageManager_Construct(D_00983230);
            func_00539F80(D_00983230, (void*)CMessageManager_Destruct, D_00983920);
            D_00874138 = 1;
        }
        D_00872D88 = D_00983230;
    }
    return D_00872D88;
}
extern "C" S* EnmEggTyphoonCycloneNight_Construct_ENM_NIGH(S* self, const void* v, s32* out, f32 a, f32 b, f32 c) {
    CGameObject3D_Construct(self, func_000E5540(Reg1(), 7));
    self->vt1C = D_00869EE0;
    self->vt48 = D_00869F10;
    self->f50 = 0;
    self->v60.vt = D_00866548;
    func_001F94C0(&self->v60);
    self->v70.vt = D_00866548;
    func_001F94C0(&self->v70);
    self->fD0 = -1.0f;
    self->fD4 = -1;
    DisplayerBase_Construct2(self->mD8);
    self->f104 = a;
    self->f108 = b;
    self->f10C = 0;
    u8* p = (u8*)self;
    if (self) p += 0x20;
    func_00109ED0(Reg2(), p);
    *out = func_0010BB70((u8*)self + 0x20);
    func_008D0250(&self->v60, func_001F9D00(v));
    self->q80 = func_001F8B90(v);
    f32 s = 2.0f * c;
    self->v70.x = s;
    self->v70.y = s;
    self->v70.z = s;
    func_000D2990(self->mD8, self, 2, D_00972290, 0x10003E8);
    return self;
}
