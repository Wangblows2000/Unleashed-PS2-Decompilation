#include "common.h"
class UnkVirt_0025CE60 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(f32 t);
};
struct Cnt { char pad[0x24]; s32 n; };
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00881000[];
extern void* D_008730B0;
extern s8 D_008730B4;
extern u8 D_00880E70[];
extern u8 D_00881030[];
extern UnkVirt_0025CE60* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00881020[];
extern Cnt* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_00881050[];
extern f32 D_008709A8;
void func_00539F80(void* obj, void* dtor, void* chain);
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
void MovieManager_Construct(void* p);
void MovieManager_Destruct(void* p, s32 f);
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_000D0230(void* p);
void func_000D02D0(void* p, s32 f);
void func_000E1A70(void* p, f32 t);
void func_0023BC90(void* p);
s8 func_0025D6A0(s32* p, f32 t);
void func_000D9250(s32 a, s32 b);
}
static inline void* Get1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00881000);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void* Get4() {
    if (!D_008730B0) {
        if (!D_008730B4) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, (void*)MovieManager_Destruct, D_00881030);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
static inline UnkVirt_0025CE60* Get3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00881020);
            D_00872C48 = 1;
        }
        D_00872CD8 = (UnkVirt_0025CE60*)D_00877120;
    }
    return D_00872CD8;
}
static inline Cnt* Get5() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00881050);
            D_00872C04 = 1;
        }
        D_00872C08 = (Cnt*)D_00874500;
    }
    return D_00872C08;
}
extern "C" s32 func_0025CE60(s32* p) {
    func_000E1A70(Get1(), D_008709A8);
    func_0023BC90(Get4());
    Get3()->v3(D_008709A8);
    Get5()->n++;
    if (func_0025D6A0(p, D_008709A8) >= 2) {
        func_000D9250(*p, 0xC);
        return 2;
    }
    return 0;
}
