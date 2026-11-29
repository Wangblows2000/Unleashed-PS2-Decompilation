#include "common.h"
extern "C" u32 func_00681AF0(const char*);
extern "C" char* func_000D6BE0(u32);
extern "C" void func_006819D8(char*, const char*);
extern "C" char D_007AD450[];
class CO_00160510_00160490 { public: char* p; CO_00160510_00160490(char*); ~CO_00160510_00160490(); };
struct Str {
    CO_00160510_00160490 h;
    Str(const char* m) : h(func_000D6BE0(func_00681AF0(m) + 1)) { func_006819D8(h.p, m); }
};
class C_0084A6A0 { public: C_0084A6A0() {} virtual ~C_0084A6A0() {} };
class C_0084B350 : public C_0084A6A0 { public: Str s; s32 pad; C_0084B350(const char* m) : s(m) {} virtual ~C_0084B350() {} };
class C_0084B340 : public C_0084B350 { public: C_0084B340() : C_0084B350(D_007AD450) {} virtual ~C_0084B340() {} };
extern "C" void func_000D15C0(const C_0084A6A0&);
struct VT { void* a; void (*invoke)(void*, f32); };
struct Fn {
    VT* vt; char data[4];
    bool empty() const { return !(vt != 0); }
};
extern "C" void func_002C00C0(Fn* f, f32 x) {
    if (f->empty()) {
        func_000D15C0(C_0084B340());
    }
    f->vt->invoke(f->data, x);
}
