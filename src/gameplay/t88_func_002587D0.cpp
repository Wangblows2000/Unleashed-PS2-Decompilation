#include "common.h"
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
extern "C" void* func_000D6BD0(u32 n);
struct Prm { u8 b0; s32 x4; f32 x8; const char* xC; u8 b10; u8 b11; s32 x14; };
class CC_CObjForwardPath {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(void* a, void* b, void* c, s32 d, u8 e);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
    CC_CObjForwardPath(void* a, const CO_000DCC90_000D2760& b, const CO_000DCC90_000D2760& c, s32 d, f32 e, u8 f, u8 g);
    char pad2[0x140 - 0x20];
};
struct Vec { s32 x0; s32 size; CC_CObjForwardPath** data; };
extern "C" void func_000D71D0(Vec* v, CC_CObjForwardPath** pos, s32 n, CC_CObjForwardPath* const* val);
extern "C" void func_002587D0(char* s, void* a, const char* name, void* c, Prm* prm) {
    CC_CObjForwardPath* p;
    p = new CC_CObjForwardPath(s + 0x1C, CO_000DCC90_000D2760(name), CO_000DCC90_000D2760(prm->xC),
                                     prm->x4, prm->x8, prm->b10, prm->b11);
    p->v19(a, s + 0x1C, c, prm->x14, prm->b0);
    Vec* v = (Vec*)s;
    func_000D71D0(v, v->data + v->size, 1, &p);
}
