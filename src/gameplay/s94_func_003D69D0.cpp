#include "common.h"
struct S94W { char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 x); virtual void v4(); virtual void v5(); };
struct S94X { char pad[0x24]; s32 f24; char pad2[4]; s32 f2C; };
extern "C" {
void func_000E1670(void* p);
void TMainTask_Construct(void* p);
void func_000D0230(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0(); void TMainTask_Destruct(); void func_000D02D0();
}
extern u8 D_00874C40[]; extern u8 D_00877120[]; extern u8 D_00874500[];
extern u8 D_008913A0[]; extern u8 D_008913B0[]; extern u8 D_008913C0[];
extern void* D_00872CC0; extern S94W* D_00872CD8; extern S94X* D_00872C08;
extern s8 D_00872C34; extern s8 D_00872C48; extern s8 D_00872C04;
extern f32 D_008709A8;
#define ACC_C() if (!D_00872CC0) { if (!D_00872C34) { func_000E1670(D_00874C40); func_00539F80(D_00874C40, (void*)func_000E16E0, D_008913B0); D_00872C34 = 1; } D_00872CC0 = D_00874C40; }
#define ACC_W() if (!D_00872CD8) { if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0); D_00872C48 = 1; } D_00872CD8 = (S94W*)D_00877120; }
#define ACC_X() if (!D_00872C08) { if (!D_00872C04) { func_000D0230(D_00874500); func_00539F80(D_00874500, (void*)func_000D02D0, D_008913C0); D_00872C04 = 1; } D_00872C08 = (S94X*)D_00874500; }
extern "C" { void* func_000E5540(void* w, s32 n); void __construct_array(void* a, void* b, void* c, s32 d, s32 e); void NNModel_Construct(); void NNModel_Destruct(); void NNTexList_Construct(); void NNTexList_Destruct(); void func_003D8560(); void func_003D8580(); void func_003D6C40(void* p); }
extern u8 D_00891400[];
static inline void* w94() {
    if (!D_00872CD8) { if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891400); D_00872C48 = 1; } D_00872CD8 = (S94W*)D_00877120; }
    return func_000E5540(D_00872CD8, 3);
}
class CC_000E4520 { public: char pad[0x1C]; virtual void v0() {} CC_000E4520(void* a); };
class StaticGimSonicDashPanel : public CC_000E4520 {
public:
    char pad2[0x94];
    StaticGimSonicDashPanel();
    virtual void v0() {}
};
StaticGimSonicDashPanel::StaticGimSonicDashPanel() : CC_000E4520(w94()) {
    __construct_array(pad2, (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, 2);
    __construct_array(pad2 + 0x40, (void*)NNTexList_Construct, (void*)NNTexList_Destruct, 0x18, 2);
    __construct_array(pad2 + 0x70, (void*)func_003D8560, (void*)func_003D8580, 0x10, 2);
    *(s32*)(pad2 + 0x90) = 0;
    func_003D6C40(this);
}
/* StaticGimSonicDashPanel_Construct was func_003D69D0 (address 0x003D69D0); evidence: analysis/naming/names.csv */
