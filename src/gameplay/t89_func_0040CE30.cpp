#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
    C_0084A2C0 func_000ED300(const C_0084A2C0& b) const;
};
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_001F8160(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_001F9C80(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_004E6290(C_0084A2C0);
extern "C" void func_004E6300();
extern char D_0087F7B0[];
struct Obj { char pad[0xC0]; char mC0[0xE0]; u32 f1A0; char pad1A4[8]; void* f1AC; char pad1B0[0xDD]; u8 b28D; };
extern "C" void func_0040CE30(Obj* o) {
    if (!func_0010D330(D_0087F7B0)) return;
    s32 s = func_001F8160(o->f1AC);
    C_0084A2C0 e = func_001F9D00(o->mC0).func_000ED300(func_0016F6D0(func_001F93C0(func_001F9C80(o->mC0)), 0.5f * (2.0f * (f32)o->f1A0)));
    if (o->b28D != s) {
        o->b28D = s;
        if (o->b28D) func_004E6290(e);
        else func_004E6300();
    }
}
