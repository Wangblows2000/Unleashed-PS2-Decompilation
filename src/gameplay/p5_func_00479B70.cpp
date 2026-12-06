#include "common.h"
class CO_000DCC90_000D2760 {
public:
    char pad[0x10];
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Obj {
    char pad[0x198];
    void* p198;
    s32 id19C;
    s32 w1A0;
    s32 w1A4;
    s32 w1A8;
};
extern "C" {
extern const char D_007FDFF0[];
extern f32 D_008723E4;
extern f32 D_008723EC;
C_0084A2C0 func_0047A6D0(Obj* o);
s32 func_00479AD0(Obj* o, const CO_000DCC90_000D2760& a, const CO_000DCC90_000D2760& b, const C_0084A2C0& v);
s32 func_00346560(void* p, s32 id);
void func_003462C0(void* p, s32 id, s32 a, s32 b);
void* func_0047D8A0();
s32 func_0047DAA0(void* p);
void func_00344200(void* p, s32 id, f32 v);
}
extern "C" void func_00479B70(Obj* o) {
    {
        CO_000DCC90_000D2760 a(D_007FDFF0);
        CO_000DCC90_000D2760 b(D_007FDFF0);
        o->id19C = func_00479AD0(o, a, b, func_0047A6D0(o));
    }
    o->w1A0 = func_00346560(o->p198, o->id19C);
    o->w1A4 = 1;
    o->w1A8 = 0;
    s32 id = o->id19C;
    s32 n = o->w1A4;
    func_003462C0(o->p198, id, 0, -1);
    func_003462C0(o->p198, id, 1, n);
    if (!(s8)func_0047DAA0(func_0047D8A0())) func_00344200(o->p198, *(volatile s32*)&o->id19C, D_008723E4);
    else func_00344200(o->p198, *(volatile s32*)&o->id19C, D_008723EC);
}
