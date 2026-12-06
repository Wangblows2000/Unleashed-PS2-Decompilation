#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct Q { f32 x, y, z, w; };
struct M { u8 b[0x40]; };
struct N { u8 b[0x50]; };
class O;
extern "C" CVector_MORAY func_001F9D00(const M&);
extern "C" Q func_001F8B90(const M&);
extern "C" void func_00212DD0(O* o, const CVector_MORAY& v);
extern "C" void func_00211690(O* o, const Q& v);
extern "C" void func_002119A0(O* o, const CVector_MORAY& v);
extern "C" void func_0020F470(O* o, f32 v);
extern "C" void func_0034EEC0(N* m);
extern "C" void func_0034EF10(N* m, void* a);
extern "C" void func_001FA490(void* d, const void* s);
class S {
public:
    u8 p0[0x1C];
    virtual void w0();
    virtual f32 w1();
    u8 p20[0xC0 - 0x20]; M uC0;
};
extern "C" O* func_00109970(S* s, s32 i);
extern "C" s32 func_00997860(S* s, void* a) {
    N m;
    func_0034EEC0(&m);
    func_0034EF10(&m, a);
    func_001FA490(&s->uC0, &m);
    func_00212DD0(func_00109970(s, 0), func_001F9D00(s->uC0));
    func_00211690(func_00109970(s, 0), func_001F8B90(s->uC0));
    func_002119A0(func_00109970(s, 0), CVector_MORAY(0.0f, 0.0f, 0.0f));
    func_0020F470(func_00109970(s, 0), s->w1());
    return 1;
}
