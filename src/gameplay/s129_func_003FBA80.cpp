#include "common.h"
#define SINGLE(P, G, OBJ, CTOR, DTOR, A2) \
    if (!P) { \
        if (!G) { CTOR(OBJ); func_00539F80(OBJ, (void*)DTOR, A2); G = 1; } \
        P = (__typeof__(P))OBJ; \
    }
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_000E1A70(void*, f32);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0();
extern "C" s8 MovieScript_Update(void*, f32);
class UnkVirt_003FBA80 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct S24 { char pad[0x24]; s32 n; };
extern "C" char D_00874C40[]; extern "C" char D_00877120[]; extern "C" char D_00874500[];
extern "C" char D_00891608[]; extern "C" char D_008915F8[]; extern "C" char D_00891EA0[];
extern "C" void* D_00872CC0; extern "C" s8 D_00872C34;
extern "C" UnkVirt_003FBA80* D_00872CD8; extern "C" s8 D_00872C48;
extern "C" S24* D_00872C08; extern "C" s8 D_00872C04;
extern "C" f32 D_008709A8;
extern "C" s32 func_003FBA80(char* self) {
    void* s0 = *(void**)(self + 0xC);
    SINGLE(D_00872CC0, D_00872C34, D_00874C40, func_000E1670, func_000E16E0, D_00891608);
    func_000E1A70(D_00872CC0, D_008709A8);
    SINGLE(D_00872CD8, D_00872C48, D_00877120, TMainTask_Construct, TMainTask_Destruct, D_008915F8);
    D_00872CD8->v3(D_008709A8);
    SINGLE(D_00872C08, D_00872C04, D_00874500, func_000D0230, func_000D02D0, D_00891EA0);
    D_00872C08->n = D_00872C08->n + 1;
    s8 r = MovieScript_Update(s0, D_008709A8);
    if (r < 2) return 0;
    return 2;
}
