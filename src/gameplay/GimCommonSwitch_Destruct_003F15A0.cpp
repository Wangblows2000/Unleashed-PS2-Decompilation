#include "common.h"
class UnkVirt_003F15A0 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
};
struct P3F { s32 a; s32 b; };
struct Snd3F { u8 b0; char pad[3]; void* p4; };
struct T3F15A0 {
    char pad0[0x1C];
    void* vt1C;
    char pad20[0x48 - 0x20];
    void* vt48;
    char pad4C[0x250 - 0x4C];
    P3F arr[1];
};
extern "C" u8 D_00857770[];
extern "C" u8 D_008577A0[];
extern "C" Snd3F* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00891550[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" void func_003F1C20(void*);
extern "C" void func_003F19A0(void*);
extern "C" void NNMotion_Destruct(void*, s32);
extern "C" void func_005396D0(void*, void*, u32, u32);
extern "C" void NNTexList_Destruct(void*, s32);
extern "C" void NNModel_Destruct(void*, s32);
extern "C" void Gimmick_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
static inline Snd3F* sndinst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00891550);
            D_00872C2C = 1;
        }
        D_00873264 = (Snd3F*)D_00874A00;
    }
    return D_00873264;
}
static inline P3F* findp(T3F15A0* s, s32 key) {
    for (s32 i = 0; i < 1; i++) {
        P3F* p = &s->arr[i];
        if (key == p->a) return p;
    }
    return 0;
}
static inline void stopsnd(s32 h) {
    if (h != -1) {
        Snd3F* p = sndinst();
        if (p && p->b0 && p->p4) func_002C5000(p->p4, h, -1, -1);
    }
}
extern "C" T3F15A0* GimCommonSwitch_Destruct(T3F15A0* s, s16 flag) {
    if (s) {
        s->vt1C = D_00857770;
        s->vt48 = D_008577A0;
        ((UnkVirt_003F15A0*)s)->v26();
        func_003F1C20(s);
        func_003F19A0(s);
        if (s->arr) {
            P3F* f = findp(s, s->arr[0].a);
            if (f) {
                stopsnd(f->b);
                f->b = -1;
                f->a = -1;
            }
        }
        NNMotion_Destruct((char*)s + 0x218, -1);
        func_005396D0((char*)s + 0x1E8, (void*)NNTexList_Destruct, 0x18, 2);
        func_005396D0((char*)s + 0x1A8, (void*)NNModel_Destruct, 0x20, 2);
        Gimmick_Destruct(s, 0);
        if (flag > 0) func_000D6BF0(s);
    }
    return s;
}
/* GimCommonSwitch_Destruct was func_003F15A0 (address 0x003F15A0); evidence: analysis/naming/names.csv */
