#include "common.h"
extern "C" void func_001F94C0(void* a);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
class Z { public:
    virtual void v0(); virtual void v1(); virtual int v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual f32 v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(int, f32, void*, void*, void*);
};
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void* a);
extern "C" void func_001F9760(void* a, void* b);
extern "C" int func_0042EA30(char* self, int unused, Z** pp, f32 a, f32 b) {
    C_0084A2C0 x, y, z;
    Z* o = *pp;
    int i = o->v2();
    f32 f = o->v8();
    o->v13(i, b + f, &x, &y, &z);
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &x);
    return 0;
}
