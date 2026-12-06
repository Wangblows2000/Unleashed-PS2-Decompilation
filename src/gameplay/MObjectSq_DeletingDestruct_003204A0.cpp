#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
class UnkVirt_003204A0 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(f32 a);
};
extern "C" UnkVirt_003204A0* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" u8 D_00877120[];
extern "C" u8 D_008771D0[];
extern "C" u8 D_00886840[];
extern "C" u8 D_00886830[];
extern "C" u8 D_008540F0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90(void*);
extern "C" void func_000FC870();
extern "C" void func_000E5460(void*);
extern "C" void func_000E53B0(void*);
extern "C" void func_000D3100(void*);
extern "C" void func_000D9040(s32);
extern "C" void func_0030A500(void*, s32);
extern "C" void func_00222E30(void*, s32);
extern "C" void func_002E4B50(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D85F0(void*, s32);
inline UnkVirt_003204A0* instB() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00886840);
            D_00872C48 = 1;
        }
        D_00872CD8 = (UnkVirt_003204A0*)D_00877120;
    }
    return D_00872CD8;
}
inline void* instC() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00886830);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
struct P {
    s32 m0;
    char pad4[0x8 - 0x4];
    char m8[4];
    char mC[0x20 - 0xC];
    char m20[4];
};
struct S {
    void* vt;
    P* p;
};
extern "C" S* MObjectSq_DeletingDestruct(S* self, s16 flag) {
    if (self) {
        *(void**)self = D_008540F0;
        P* p = self->p;
        if (p) {
            func_000FC870();
            instB()->v3(1.0f);
            func_000E5460(instB());
            func_000E53B0(instB());
            func_000D3100(instC());
            func_000D9040(p->m0);
            func_0030A500(p->m20, -1);
            func_00222E30(p->mC, -1);
            func_002E4B50(p->m8, -1);
            func_000D6BF0(p);
        }
        func_000D85F0(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* MObjectSq_DeletingDestruct was func_003204A0 (address 0x003204A0); evidence: analysis/naming/names.csv */
