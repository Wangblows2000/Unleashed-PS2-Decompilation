#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Q_004D05A0 { f32 x, y, z, w; Q_004D05A0() {} Q_004D05A0(const Q_004D05A0& o) { x = o.x; y = o.y; z = o.z; w = o.w; } };
extern "C" C_0084A2C0 func_001F9D00(void* m);
extern "C" Q_004D05A0 func_001F8B90(void* m);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* d, const C_0084A2C0& s);
extern "C" void func_00211690(void* o, Q_004D05A0* q);
extern "C" void func_00212DD0(void* o, C_0084A2C0* v);
extern "C" void func_002119A0(void* o, C_0084A2C0* v);
extern "C" void func_0020F470(void* o, f32 t);
extern "C" Q_004D05A0 func_00211970(void* o);
extern "C" C_0084A2C0 func_00212E20(void* o);
extern C_0084A2C0 D_007C2DD0;
struct S_004D05A0 { char pad[0xC0]; char m[0x158]; void* o; };
extern "C" void func_004D05A0(S_004D05A0* self, f32 t) {
    C_0084A2C0 pos = func_001F9D00(self->m);
    Q_004D05A0 q = func_001F8B90(self->m);
    C_0084A2C0 v = D_007C2DD0;
    void* o = self->o;
    func_00211690(o, &q);
    func_00212DD0(o, &pos);
    func_002119A0(o, &v);
    func_0020F470(o, t);
    q = func_00211970(o);
    func_000DB420(&pos, func_00212E20(o));
}
