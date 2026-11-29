#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
class UnkVirt_0017A2E0 {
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
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36(s32);
};
typedef UnkVirt_0017A2E0 P;
struct Str { s32 a; s32 b; s32 c; };
struct Msg { char pad[0x30]; V v30; f32 f40; u8 b44; char pad45[3]; s32 w48; s32 w4C; };
struct G { char pad[0x30]; f32 f30; };
extern char* D_00870B84;
extern char* D_00870B88;
extern G* D_00872F48;
extern "C" s32 D_0087F7B0[];
extern "C" P* func_0016C030(void*);
extern "C" s32 func_0018A450(P*);
extern "C" void func_001832D0(P*, V*);
extern "C" void func_00183560(P*, V*);
extern "C" void func_0018BCE0(P*);
extern "C" void func_000DCC90(Str*, char*);
extern "C" void func_0016E760(P*, Str*);
extern "C" void func_000D2760(Str*, s32);
extern "C" void func_00183660(P*);
extern "C" void func_001856D0(P*, s32);
extern "C" void func_00185B60(P*, f32);
extern "C" void func_00185AB0(P*, f32);
extern "C" void func_001859B0(P*, V*);
extern "C" void func_001903F0(P*, s32, f32);
extern "C" void func_0017A2E0(void* self, Msg* m) {
    P* pl = func_0016C030(self);
    if (func_0018A450(pl)) return;
    V v(m->v30);
    if (m->b44) func_001832D0(pl, &v);
    else func_00183560(pl, &v);
    switch (m->w48) {
    case 1: {
        func_0018BCE0(pl);
        Str s;
        func_000DCC90(&s, D_00870B84);
        func_0016E760(pl, &s);
        func_000D2760(&s, -1);
        pl->v36(0x1C);
        break;
    }
    case 2: {
        func_00183660(pl);
        Str s;
        func_000DCC90(&s, D_00870B88);
        func_0016E760(pl, &s);
        func_000D2760(&s, -1);
        if (D_0087F7B0[0] == 0x28) func_001856D0(pl, 0x28);
        break;
    }
    }
    if (m->w48 == 2) func_00185B60(pl, m->f40);
    else func_00185AB0(pl, m->f40);
    func_001859B0(pl, &v);
    func_001903F0(pl, m->w4C, D_00872F48->f30);
}
