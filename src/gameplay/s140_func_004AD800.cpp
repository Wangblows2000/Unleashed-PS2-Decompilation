#include "common.h"
extern "C" void func_001EC8F0(void*, f32);
extern "C" f32 func_001ECB90(void*, f32);
extern "C" void func_001EC990(void*, f32);
extern "C" void TMainTask_Construct(void*);
extern "C" void func_000D0230(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void func_000D02D0(void*);
extern "C" s32 func_004ADBE0(void*, f32);
extern "C" f32 D_008709A8;
extern "C" void* D_00872F48;
class UnkA { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct UnkB { char pad[0x24]; s32 cnt; };
extern "C" char D_00877120[];
extern "C" char D_00874500[];
extern "C" char D_008983C0[];
extern "C" char D_00898400[];
extern "C" UnkA* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" UnkB* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" s32 func_004AD800(s32 s) {
    func_001EC8F0(D_00872F48, D_008709A8);
    f32 f = func_001ECB90(D_00872F48, D_008709A8);
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008983C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (UnkA*)D_00877120;
    }
    D_00872CD8->v3(f);
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00898400);
            D_00872C04 = 1;
        }
        D_00872C08 = (UnkB*)D_00874500;
    }
    void* t = (void*)s;
    UnkB* b = D_00872C08;
    s = 0;
    b->cnt++;
    if ((s8)func_004ADBE0(t, f) >= 2) s = 2;
    func_001EC990(D_00872F48, D_008709A8);
    return s;
}
