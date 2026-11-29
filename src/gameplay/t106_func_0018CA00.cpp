#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_0018CA00 {
public:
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
    virtual void v28(void*, void*, s32, f32);
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(void*);
};
struct E18 { u8 b0; char pad1[0xF]; C_0084A2C0 v10; C_0084A2C0 v20; void* p30; char pad34[0xC]; };
struct T18CA00 {
    UnkVirt_0018CA00 base;
    char pad4[0x240 - 4];
    u8 b240;
    char pad241[0x250 - 0x241];
    C_0084A2C0 v250;
    C_0084A2C0 v260;
    char pad270[0x280 - 0x270];
    s32 i280;
    char pad284[0x6E0 - 0x284];
    E18 ent[1];
};
extern "C" char D_007B1928[];
extern "C" char D_007B19A8[];
extern "C" char D_007A8FC0[];
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" s32 func_0018F4C0(void*, void*);
extern "C" void* func_00539940(void*, s32, void*, void*, s32);
extern "C" C_0084A2C0 func_002157E0(void*, C_0084A2C0*);
extern "C" s32 func_0018F720(void*, void*, f32*);
extern "C" void func_00190460(void*);
extern "C" void func_00191FD0(void*);
extern "C" s32 func_0018F7B0(void*, void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_0018CA00(T18CA00* s, s32 k) {
    s->b240 = s->ent[k].b0;
    func_000DB420(&s->v250, s->ent[k].v10);
    s->i280 = func_0018F4C0(s, s->ent[k].p30);
    void* d1 = func_00539940(s->ent[k].p30, 0, D_007B1928, D_007A8FC0, 0);
    void* d2 = func_00539940(s->ent[k].p30, 0, D_007B19A8, D_007A8FC0, 0);
    if (d1) {
        f32 out;
        func_000DB420(&s->v260, func_002157E0(d1, &s->ent[k].v20));
        s32 r = func_0018F720(s, s->ent[k].p30, &out);
        if (r) {
            s->base.v28(s->ent[k].p30, &s->ent[k].v10, r, out);
        } else {
            func_00190460(s);
        }
        func_00191FD0(s);
    } else if (d2) {
        if (func_0018F7B0(s, s->ent[k].p30)) {
            s->base.v34(s->ent[k].p30);
        } else {
            func_00191FD0(s);
        }
        func_00190460(s);
    } else {
        func_001F94C0(&s->v260);
        func_00190460(s);
        func_00191FD0(s);
    }
}
