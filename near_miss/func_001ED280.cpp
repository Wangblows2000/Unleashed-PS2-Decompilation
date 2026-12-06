// near miss: 18/69 words, f?0:1 arg compiles to sltu/xori, original uses branches
#include "common.h"
class UnkVirt_001ED280 {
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
    virtual void v20(void* s, s32 idx, s32 flag);
};
struct E_001ED280 { s32 h; UnkVirt_001ED280* o; s32 f; };
struct S_001ED280 { char pad[0x90]; E_001ED280 e[1]; };
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_008802A0[];
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" s32 func_0010BB70(void*);
extern "C" void func_000E1BB0(void*, s32);
extern "C" void func_001ED280(S_001ED280* s, s32 idx, UnkVirt_001ED280* o, s32 f) {
    if (s->e[idx].o == 0) {
        o->v20(s, idx, f ? 0 : 1);
        s->e[idx].h = func_0010BB70((char*)o + 0x20);
        s->e[idx].o = o;
        s->e[idx].f = f;
        if (!D_00872CC0) {
            if (!D_00872C34) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, func_000E16E0, D_008802A0);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        func_000E1BB0(D_00872CC0, idx);
    }
}
