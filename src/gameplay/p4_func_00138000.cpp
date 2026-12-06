#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
class RC138000 { public: virtual void v0(); virtual void Release(); s32 ref; };
union Val138000 { f32 f; RC138000* p; s32 i; };
struct Obj138000 {
    u32 type;
    Val138000 v;
    Obj138000(const Obj138000& o) {
        type = o.type;
        v = o.v;
        if (type & 0x08000000) v.p->ref++;
    }
    ~Obj138000() {
        if (type & 0x08000000) {
            if (--v.p->ref == 0) v.p->Release();
        }
    }
};
extern "C" Obj138000* func_0013EAE0(void* p, u32 o, u32 n);
struct Arr138000 {
    char pad[0x48]; Obj138000* vals; u32 size; u32 alloc;
    void realloc_(u32 n) {
        n = (n > 0) ? n : 4;
        vals = func_0013EAE0(vals, alloc * 8, n * 8);
        alloc = n;
    }
    Obj138000& push_back(const Obj138000& v) {
        if (alloc <= size) realloc_(size * 2);
        return *(new (&vals[size++]) Obj138000(v));
    }
};
extern "C" void func_00137520(Arr138000* a);
extern "C" void func_00138000(Arr138000* a, const Obj138000& o) {
    func_00137520(a);
    Obj138000 t(o);
    a->push_back(t);
}
