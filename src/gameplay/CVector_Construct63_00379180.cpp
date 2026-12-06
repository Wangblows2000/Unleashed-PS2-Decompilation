#include "common.h"
extern "C" u8 D_00855170[];
extern "C" u8 D_008551A0[];
extern "C" u8 D_0084A2C0[];
extern "C" char D_007ECCA0[];
extern "C" void* D_008733D0;
extern "C" s32 D_00871B7C;
extern "C" void* D_00872D88;
extern s8 D_00872D50;
extern u8 D_0087C7C0[];
extern u8 D_00890C60[];
extern "C" void TObject_Construct(void*, void*);
extern "C" void CMessageActor_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_002DAB00(char*, void*);
extern "C" void func_000E5580(void*, s32);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, s32);
extern "C" void func_00109F00(void*, s32, void*);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct O_00379180 {
    s32 u0; char p4[0x1C - 4]; void* vt1C; char m20[0x48 - 0x20]; void* vt48; u8 b4C; char p4D[3];
    s32 u50, u54, u58, u5C, u60, u64, u68, u6C, u70, u74, u78, u7C; char m80[0xC]; void* vt8C;
    char p90[0xA4 - 0x90]; s32 uA4, uA8;
};
static inline void* Mgr() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            __register_global_object(D_0087C7C0, (void*)CMessageManager_Destruct, D_00890C60);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
extern "C" O_00379180* CVector_Construct63(O_00379180* s, s32 a, void* b) {
    TObject_Construct(s, b);
    CMessageActor_Construct(s->m20);
    s->vt1C = D_00855170;
    s->vt48 = D_008551A0;
    s->b4C = 0;
    s->vt8C = D_0084A2C0;
    func_001F94C0(s->m80);
    func_002DAB00(D_007ECCA0, b);
    D_008733D0 = s;
    s->u50 = a;
    s->u54 = 0;
    s->u58 = 0;
    s->u5C = 0;
    s->u60 = 0;
    s->u68 = 0;
    s->u70 = 0;
    s->u64 = 0;
    s->uA4 = 0;
    s->u0 = D_00871B7C;
    func_000E5580(s, 5);
    char* p = (char*)s;
    if (p) p += 0x20;
    func_00109F00(Mgr(), 1, p);
    s->u7C = -1;
    s->u78 = -1;
    s->uA8 = 0;
    return s;
}
/* CVector_Construct63 was func_00379180 (address 0x00379180); evidence: analysis/naming/names.csv */
