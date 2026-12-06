#include "common.h"
struct S60 { s32 w[15]; };
struct V4 { f32 x, y, z, w; };
class UnkVirt_00396A60 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
};
struct T396A60 {
    char pad0[0x1C];
    void* vt1C;
    char pad20[0x48 - 0x20];
    void* vt48;
    char pad4C[0x170 - 0x4C];
    u8 b170;
    char pad171[3];
    S60 s174;
    char pad1B0[0x270 - 0x1B0];
    u8 b270;
    u8 b271;
    char pad272[2];
    s32 w274;
    char pad278[0x280 - 0x278];
    V4 v280;
    V4 v290;
    s32 w2A0;
    s32 w2A4;
    s32 w2A8;
    s32 w2AC;
    s32 w2B0;
    s32 w2B4;
};
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00890E90[];
extern "C" u8 D_008560B0[];
extern "C" u8 D_008560E0[];
extern "C" char D_007C2DE0[];
extern "C" V4 D_007C2DC0;
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, s32);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_00398DB0();
extern "C" void func_00396EA0(void*);
extern "C" void func_00396F50(void*);
extern "C" void func_00397080(void*);
extern "C" T396A60* GimSonicRocketSideF_Construct(T396A60* s, S60* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890E90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(s, src, func_000E5540(D_00872CD8, 8));
    s->vt1C = D_008560B0;
    s->vt48 = D_008560E0;
    s->b170 = 0;
    s->s174 = *src;
    NNModel_Construct((char*)s + 0x1B0);
    NNTexList_Construct((char*)s + 0x1D0);
    func_001FA490((char*)s + 0x1F0, D_007C2DE0);
    func_001FA490((char*)s + 0x230, D_007C2DE0);
    s->b270 = 0;
    s->b271 = 0;
    s->w274 = 0;
    s->v280 = D_007C2DC0;
    s->v290 = D_007C2DC0;
    s->w2A0 = 0;
    s->w2A4 = 0;
    s->w2A8 = 0;
    s->w2AC = -1;
    s->w2B0 = -1;
    s->w2B4 = -1;
    func_00398DB0();
    func_00396EA0(s);
    func_00396F50(s);
    func_00397080(s);
    ((UnkVirt_00396A60*)s)->v19(2, 2000);
    return s;
}
/* GimSonicRocketSideF_Construct was func_00396A60 (address 0x00396A60); evidence: analysis/naming/names.csv */
