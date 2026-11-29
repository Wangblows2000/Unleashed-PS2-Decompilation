/* t12: ENM_NIGH 0x00913810, 292 bytes. Attach the two effect emitters at +0xFC0/+0xFC4 to their model nodes, rotated by a fixed quarter turn about a constant axis; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct Q16 { f32 v[4]; Q16() {} };
class UnkVirt_00913810 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern const M40 D_007C2DE0;
extern u8 D_00880F30[];
extern u8 D_009790D0[];
extern u8 D_009790E0[];
Q16 func_001F8AC0(const void* axis, s32 ang);
s32 func_0039CCF0(void*, void*, M40*, M40*);
void func_001F9E80(M40* m, Q16* q);
void func_002152F0(void* p, M40* m);
}
extern "C" void func_00913810(UnkVirt_00913810* self) {
    u8* s = (u8*)self;
    M40 w(D_007C2DE0);
    M40 a(D_007C2DE0);
    M40 b(D_007C2DE0);
    M40 c(D_007C2DE0);
    Q16 q = func_001F8AC0(D_00880F30, -0x3FFF);
    if (*(void**)(s + 0xFC0) != 0) {
        w = self->v24();
        func_0039CCF0(*(void**)(s + 0x594), D_009790D0, &a, &w);
        func_001F9E80(&a, &q);
        func_002152F0(*(void**)(s + 0xFC0), &a);
    }
    if (*(void**)(s + 0xFC4) != 0) {
        w = self->v24();
        func_0039CCF0(*(void**)(s + 0x594), D_009790E0, &b, &w);
        func_001F9E80(&b, &q);
        func_002152F0(*(void**)(s + 0xFC4), &b);
    }
}
