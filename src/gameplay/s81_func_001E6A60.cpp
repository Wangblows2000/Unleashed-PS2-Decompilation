#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016DE60(void* a);
extern "C" C_0084A2C0 func_001835D0(void* a);
extern "C" C_0084A2C0 func_00190210(void* a);
extern "C" C_0084A2C0 func_000DB420(int a, const C_0084A2C0& b);
class V {
public:
    virtual void v0(); virtual void v1(); virtual int v2(); virtual f32 v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(f32 f, int a, int b, int c, int d);
};
struct O { char pad[0xDC8]; V* obj; char pad2[8]; f32 f; };
extern "C" int func_001E6A60(O* self, int a, int b, int c, f32* o1, f32* o2) {
    V* p = self->obj;
    if (!p) {
        func_000DB420(a, func_0016DE60(self));
        func_000DB420(b, func_001835D0(self));
        func_000DB420(c, func_00190210(self));
        *o1 = 2.0f;
        *o2 = 0.0f;
        return 0;
    }
    int r = p->v2();
    p->v13(self->f, r, a, b, c);
    *o1 = p->v3();
    *o2 = self->f;
    return 1;
}
