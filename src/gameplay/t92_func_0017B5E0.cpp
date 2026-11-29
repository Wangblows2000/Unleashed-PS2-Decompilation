#include "common.h"
class UnkVirt_0017B5E0_A { public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual s32 v7();
};
struct Loc { s32 w[4]; };
class UnkVirt_0017B5E0_B { public: char pad[0x1C];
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
    virtual void v27();
    virtual void v28();
    virtual void v29(Loc* a, s32* b);
};
struct Col { f32 v[3]; };
extern "C" const Col D_0075B010;
extern "C" const Col D_0075B020;
extern "C" const Col D_0075B030;
struct Mgr { char pad0[0x60]; void* f60; };
extern "C" Mgr* D_00872D94;
extern "C" UnkVirt_0017B5E0_A* D_00872CAC;
extern "C" void func_00508D80(void* m, s32 v);
extern "C" void* func_0016C030(void* o);
extern "C" s32 func_001924C0(void* o);
extern "C" s32 func_001856C0(void* o, s32 id);
extern "C" void func_00508CC0(void* m, s32 a, s32 b, s32 c, f32* col, s32 d);
struct Self { char pad0[0x20]; UnkVirt_0017B5E0_B* f20; };
extern "C" void func_0017B5E0(Self* s) {
    if (!s->f20) return;
    void* m = D_00872D94->f60;
    if (!m) return;
    func_00508D80(m, D_00872CAC->v7());
    Loc a;
    s32 b;
    s->f20->v29(&a, &b);
    if (func_001924C0(func_0016C030(s->f20))) {
        Col c = D_0075B010;
        func_00508CC0(m, 0, a.w[0], b, c.v, 0);
    } else if (func_001856C0(func_0016C030(s->f20), 0x36)) {
        Col c = D_0075B020;
        func_00508CC0(m, 0, a.w[0], b, c.v, 0);
    } else {
        Col c = D_0075B030;
        func_00508CC0(m, 1, a.w[0], b, c.v, 0);
    }
}
