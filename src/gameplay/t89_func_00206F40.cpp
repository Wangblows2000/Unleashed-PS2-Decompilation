#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
    C_0084A2C0 func_000ED2F0(const C_0084A2C0& b) const;
};
struct Obj { char pad[0x70]; C_0084A2C0 m70; };
extern "C" void* func_00164070(Obj*);
extern "C" f32 func_00207090(Obj*);
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" f32 func_001F94F0(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_00188FA0(void*);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0&, f32);
C_0084A2C0 func_00206F40(Obj* o) {
    void* e = func_00164070(o);
    f32 k = func_00207090(o);
    f32 t = func_001F94F0(&o->m70, func_0016DE60(e)) / k;
    C_0084A2C0 r = func_0016F6F0(o->m70.func_000ED2F0(func_0016DE60(e)).func_000ED2F0(
        func_0016F6D0(func_0016F6D0(func_0016F6E0(func_00188FA0(e), 0.5f), t), t)), t);
    return r;
}
