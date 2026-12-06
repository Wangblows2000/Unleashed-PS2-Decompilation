#include "common.h"
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char*); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 T;
extern "C" void* func_000D6BD0(unsigned int);
struct Prm { u8 b0; u8 b1; char pad[2]; f32 f4; int i8; const char* sC; };
class CC_CObj2DPath {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();  virtual void v19(int, void*, int, int, u8);
    char pad2[0x120];
    CC_CObj2DPath(void*, const T&, const T&, f32, u8);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_000D71D0(void*, void*, int, CC_CObj2DPath* const*);
extern "C" void func_00258210(char* s, int a, const char* b, int c, Prm* p) {
    CC_CObj2DPath* o = new CC_CObj2DPath(s + 0x1C, T(b), T(p->sC), p->f4, p->b0);
    o->v19(a, s + 0x1C, c, p->i8, p->b1);
    func_000D71D0(s, *(char**)(s + 8) + *(int*)(s + 4) * 4, 1, &o);
}
