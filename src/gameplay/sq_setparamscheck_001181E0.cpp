#include "common.h"
union U { f32 f; void* p; int i; };
struct VV { u32 type; U u; };
extern "C" void __dla__FPv_thunk(void*, u32);
extern "C" int* func_0013EAE0(void*, u32, u32);
struct Vec {
    int* data; u32 size; u32 cap;
    Vec() : data(0), size(0), cap(0) {}
    ~Vec() { if (cap) __dla__FPv_thunk(data, cap << 2); }
};
inline void* operator new(unsigned int, void* p) { return p; }
struct Obj { char p0[0x18]; int n18; int* data; u32 size; u32 cap; };
extern "C" int D_00870A64;
extern "C" char D_007AAB10[];
extern "C" char D_007AAB30[];
extern "C" VV* func_00157770(void*, int);
extern "C" int sq_throwerror(void*, char*);
extern "C" int func_001458A0(Vec*, void*);
extern "C" int sq_setparamscheck(void* L, int p2, void* p3) {
    VV v = *func_00157770(L, -1);
    if (v.type != 0x08000200) return sq_throwerror(L, D_007AAB10);
    Obj* o = (Obj*)v.u.p;
    o->n18 = p2;
    if (p3) {
        Vec t;
        if (!func_001458A0(&t, p3)) return sq_throwerror(L, D_007AAB30);
        u32 n = t.size;
        if (o->cap < n) {
            u32 nc = n ? n : 4;
            o->data = func_0013EAE0(o->data, o->cap << 2, nc << 2);
            o->cap = nc;
        }
        if (o->size < n) {
            while (o->size < n) {
                new (&o->data[o->size]) int(D_00870A64);
                o->size++;
            }
        } else {
            o->size = n;
        }
        for (u32 i = 0; i < t.size; i++) new (&o->data[i]) int(t.data[i]);
        o->size = t.size;
    } else {
        o->size = 0;
    }
    if (p2 == -99999) o->n18 = o->size;
    return 0;
}
/* sq_setparamscheck was func_001181E0 (address 0x001181E0); evidence: analysis/naming/names.csv */
