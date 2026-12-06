#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct V3 { f32 x, y, z; };
struct Blk { V3 a; V3 b; V3 c; s32 d; V3 e; V3 f; f32 g; };
struct Sub50 { char pad[0x14]; s32 m14; char pad2[0x38]; };
struct SF5 {
    s32 m0; char pad0[0x48]; u8 m4C[0x58]; void* mA4; s32 mA8; char padAC[4]; s32 mB0; s32 mB4[7]; s32 mD0; s32 mD4; s32 mD8; char padDC[4];
    u8 mE0[0x6C]; Blk b14C; Blk b190; char pad1D4[0x10]; s32 m1E4; s32 m1E8; s32 m1EC; Sub50 arr[4]; s32 m330x[4]; s32 m340; s32 m344; s32 m348; s32 m34C; s32 m350; s32 m354;
};
extern s32 D_008709EC;
extern s32 D_008709F4;
extern s32 D_008709F8;
extern s32 D_00872D58;
extern f32 D_008709FC;
extern f32 D_00870A00;
extern u8 D_00872D54;
extern "C" const V3 D_007A68B0;
extern void* D_00872D88;
extern s8 D_00872D50;
extern u8 D_0087C7C0[];
extern u8 D_0087C7B0[];
extern "C" {
void func_000F62A0(SF5* s, s32* p, s32 n, f32 a, f32 b, f32 c, f32 d);
void func_000F6260(SF5* s);
void func_000F6280(SF5* s);
void func_000F68F0(SF5* s, s32 n);
void func_000F2950(SF5* s);
void func_00163D30(void* p, SF5* s);
void func_001641B0(void* p, void* q);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 n);
void func_00109ED0(void* p, void* q);
void func_00168B10(void* p, SF5* s);
}
static inline void* inst() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            __register_global_object(D_0087C7C0, (void*)CMessageManager_Destruct, D_0087C7B0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
extern "C" void TObjCamera_Initialize(SF5* s) {
    s->m0 = D_008709EC;
    s->mB0 = 0;
    func_000F62A0(s, &D_008709F8, 0, D_008709FC, D_00870A00, (f32)D_00872D58, -1.0f);
    if (D_00872D54) {
        func_000F6260(s);
    } else {
        func_000F6280(s);
    }
    s->b14C.a.z = 0.0f; s->b14C.a.y = 0.0f; s->b14C.a.x = 0.0f;
    s->b14C.b = D_007A68B0;
    s->b14C.c.z = 0.0f; s->b14C.c.y = 0.0f; s->b14C.c.x = 0.0f;
    s->b14C.d = D_008709F4;
    func_000F68F0(s, 0);
    s->b190 = s->b14C;
    s->m1E4 = 0;
    s->m1E8 = -1;
    s->m1EC = 0;
    for (int i = 0; i < 4; i++) s->arr[i].m14 = -1;
    s->m340 = 0;
    for (int j = 0; j < 7; j++) s->mB4[j] = 0;
    s->mD4 = 0;
    s->mD0 = 0;
    s->m354 = 0;
    func_000F2950(s);
    func_00163D30(s->m4C, s);
    func_001641B0(s->m4C, s->mA4);
    s->mD8 = 0;
    s->mA8 = 0;
    char* p = (char*)s;
    if (s) p = (char*)s + 0x20;
    func_00109ED0(inst(), p);
    s->m344 = 0;
    s->m348 = -1;
    s->m34C = 0;
    s->m350 = 0;
    func_00168B10(s->mE0, s);
}
/* TObjCamera_Initialize was func_000F5D60 (address 0x000F5D60); evidence: analysis/naming/names.csv */
