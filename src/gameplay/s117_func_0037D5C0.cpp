#include "common.h"
class UnkVirt_0037D5C0 { public:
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
    virtual int v24();
};
struct Obj { u8 pad[4]; u16 h; };
struct Str16 { char b[16]; };
struct V4 { f32 a, b, c, d; };
extern "C" void* func_001FE730(void* out, int a);
extern "C" void* func_001FE6E0(void* out);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" Obj* func_00552A30(void* g, int a, int b);
extern "C" Obj* hkpCapsuleShape_Construct(Obj* p, V4* a, V4* b, f32 x);
extern "C" void func_0023AD20(void* self);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_0023AD70(void* self, void* s, void* a, void* b, int c);
extern "C" void func_000D2760(void* s, int f);
extern "C" void func_0023B0A0(void* self, int a);
extern void* D_00872F58;
extern "C" f32 D_008705D0;
extern "C" f32 D_008705D8;
extern "C" f32 D_008705DC;
extern "C" u8 D_007ECEC0[];
extern "C" void func_0037D5C0(UnkVirt_0037D5C0* self) {
    char* c = (char*)self;
    if (*(Obj**)(c + 0xD8C) != 0) return;
    Str16 u;
    V4 t, s;
    Str16 t1, t2;
    void* s1 = func_001FEE70(func_001FE730(&t1, 0x23), func_001FE6E0(&t2));
    t.a = 0; t.b = D_008705D8; t.c = 0; t.d = 0;
    s.a = 0; s.b = D_008705D0; s.c = 0; s.d = 0;
    if (*(Obj**)(c + 0xD8C) == 0) {
        Obj* p = func_00552A30(D_00872F58, 0x40, 0x26);
        Obj* q = p;
        p->h = 0x40;
        if (p) q = hkpCapsuleShape_Construct(p, &t, &s, D_008705DC);
        *(Obj**)(c + 0xD8C) = q;
    }
    func_0023AD20(self);
    func_000DCC90(&u, D_007ECEC0);
    func_0023AD70(self, &u, *(void**)(c + 0xD8C), s1, self->v24());
    func_000D2760(&u, -1);
    func_0023B0A0(self, 1);
}
