#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
extern "C" f32 D_00873230;
struct O2A9120 { char pad[0x114]; void* p114; };
extern "C" void func_00176D50(void* s);
extern "C" O2A9120* func_00164070(void* s);
extern "C" void func_0016E2C0(O2A9120* o, s32 v);
extern "C" void func_00185AB0(O2A9120* o, f32 v);
extern "C" s32 func_00167510(void* p, s32* a, f32* b, s32 id);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_00184230(O2A9120* o);
extern "C" C_0084A2C0 func_00184270(O2A9120* o);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 s);
extern "C" void func_00183320(O2A9120* o, const C_0084A2C0& v);
extern "C" void func_001DC470(O2A9120* o);
inline f32 getParam(O2A9120* o, s32 id) {
    s32 p;
    f32 s;
    if (func_00167510(o->p114, &p, &s, id)) return s * func_00167660(p);
    return D_00873230;
}
extern "C" void func_002A9120(void* self) {
    func_00176D50(self);
    O2A9120* o = func_00164070(self);
    func_0016E2C0(o, 0xA8);
    func_00185AB0(o, -1.0f);
    f32 a = (1.0f - getParam(o, 0x10D)) * func_00184230(o);
    f32 b = getParam(o, 0x10C);
    b = (b > a) ? b : a;
    func_00183320(o, func_0016F6D0(func_00184270(o), b));
    func_001DC470(o);
}
