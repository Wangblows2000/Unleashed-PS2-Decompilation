#include "common.h"
class UnkVirt_003EA270 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a);
};
struct Obj { u8 pad[4]; u16 h; };
struct Str16 { char b[16]; };
struct V4 { f32 a, b, c, d; };
struct Node { char pad[0x14]; void* m14; void* m18; };
struct S3E { char pad[0xC0]; u8 mC0[0xE0]; u32 m1A0; char pad2[0xC0]; Obj* m264; f32 m268; };
extern "C" void* func_001FE730(void* out, int a);
extern "C" void* func_001FE7A0(void* out, int a, int b);
extern "C" void* func_001FE6E0(void* out);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" Obj* func_00552A30(void* g, int a, int b);
extern "C" Obj* hkpCylinderShape_Construct(Obj* p, V4* a, V4* b, f32 x, f32 y);
extern "C" void* func_003EA670(S3E* s);
extern "C" void* func_001F7D20(void* p);
extern "C" Node* func_000FDA10(void* p, int i);
extern "C" void func_00108D70(S3E* s, void* a, void* b);
extern "C" void func_00108E40(S3E* s, Obj* o, f32 a, f32 b, f32 c);
extern "C" UnkVirt_003EA270* func_001090D0(S3E* s, int i);
extern "C" void func_003EA560(S3E* s, void* p);
extern void* D_00872F58;
extern f32 D_008708A0;
extern "C" void func_003EA270(S3E* self) {
    void* m = func_001F7D20(func_003EA670(self));
    self->m268 = self->m1A0;
    V4 s, t;
    Str16 a1, a2, b1, b2, c1, c2;
    Obj* p = func_00552A30(D_00872F58, 0x60, 0x26);
    Obj* q = p;
    p->h = 0x60;
    if (p) {
        s.b = self->m268; s.a = 0; s.c = 0; s.d = 0;
        t.a = 0; t.b = 0; t.c = 0; t.d = 0;
        q = hkpCylinderShape_Construct(p, &t, &s, D_008708A0, 0.05f);
    }
    self->m264 = q;
    {
        void* b = func_000FDA10(func_000FDA10(m, 3), 0)->m18;
        func_00108D70(self, func_000FDA10(func_000FDA10(m, 3), 0)->m14, b);
    }
    {
        void* b = func_000FDA10(func_000FDA10(m, 3), 1)->m18;
        func_00108D70(self, func_000FDA10(func_000FDA10(m, 3), 1)->m14, b);
    }
    func_00108E40(self, self->m264, 1.0f, 0.5f, D_008708A0);
    UnkVirt_003EA270* o;
    o = func_001090D0(self, 0);
    o->v3(func_001FEE70(func_001FE730(&a1, 0xB), func_001FE6E0(&a2)));
    o = func_001090D0(self, 1);
    o->v3(func_001FEE70(func_001FE730(&b1, 0xB), func_001FE6E0(&b2)));
    o = func_001090D0(self, 2);
    o->v3(func_001FEE70(func_001FE7A0(&c1, 0x27, 0xB), func_001FE6E0(&c2)));
    func_003EA560(self, self->mC0);
}
