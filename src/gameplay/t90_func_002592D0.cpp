#include "common.h"
struct M_002592D0 { char b[0x40]; };
struct CO_000DCC90_000D2760 {
    u32 w[3];
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class CC_CObjHangPath {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2)
    virtual void v24(void*, void*, const M_002592D0*, s32, s32, u8);
    char pad2[0x1D0 - 0x20];
    CC_CObjHangPath(void*, const CO_000DCC90_000D2760&, const CO_000DCC90_000D2760&, f32, s32, const M_002592D0&);
};
struct C_002592D0 { s32 u0; u8 b4; char p5[3]; const char* u8; };
struct O_002592D0 { s32 u0; s32 n; CC_CObjHangPath** data; char pC[0x1C - 0xC]; char m1C[4]; };
extern s32 D_00873014;
extern "C" void func_001FA490(M_002592D0*, const M_002592D0*);
extern "C" void func_000D71D0(O_002592D0*, CC_CObjHangPath**, s32, CC_CObjHangPath* const*);
extern "C" void func_002592D0(O_002592D0* s, void* a, const char* name, const M_002592D0* mp, C_002592D0* c) {
    M_002592D0 m;
    func_001FA490(&m, mp);
    CC_CObjHangPath* p = new CC_CObjHangPath(s->m1C, CO_000DCC90_000D2760(name), CO_000DCC90_000D2760(c->u8), 1.0f, D_00873014, m);
    p->v24(a, s->m1C, mp, 0, c->u0, c->b4);
    func_000D71D0(s, s->data + s->n, 1, &p);
}
