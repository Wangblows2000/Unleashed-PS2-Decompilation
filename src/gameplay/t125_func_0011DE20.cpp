#include "common.h"
class RC { public: virtual void v0(); virtual void destroy(); s32 ref; };
union VU { f32 f; RC* p; };
struct Val {
    u32 type;
    VU u;
    Val(u32 t) { type = t; u.p = 0; }
    Val(const Val& o) {
        type = o.type;
        u = o.u;
        if (type & 0x08000000) u.p->ref++;
    }
    ~Val() {
        if (type & 0x08000000) {
            if (--u.p->ref == 0) u.p->destroy();
        }
    }
    Val& operator=(const Val& o) {
        u32 ot = type;
        VU ou = u;
        u.f = o.u.f;
        type = o.type;
        if (type & 0x08000000) u.p->ref++;
        if (ot & 0x08000000) {
            if (--ou.p->ref == 0) ou.p->destroy();
        }
        return *this;
    }
};
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void* func_0013EAE0(void* p, u32 oldsz, u32 newsz);
struct Vec {
    Val* data;
    u32 size;
    u32 cap;
    void reserve(u32 n) {
        if (cap < n) {
            u32 nc = n ? n : 4;
            data = (Val*)func_0013EAE0(data, cap * sizeof(Val), nc * sizeof(Val));
            cap = nc;
        }
    }
    void resize(u32 n, Val d) {
        reserve(n);
        if (size < n) {
            while (size < n) {
                Val* p = &data[size];
                new (p) Val(d);
                size++;
            }
        } else {
            for (u32 i = n; i < size; i++) {
                Val* p = &data[i];
                p->~Val();
            }
            size = n;
        }
    }
};
extern "C" void func_0011DE20(Vec* v, u32 pos, const Val& x) {
    {
        Val d(0x01000001);
        u32 n = v->size + 1;
        v->reserve(n);
        if (v->size < n) {
            while (v->size < n) {
                Val* p = &v->data[v->size];
                new (p) Val(d);
                v->size++;
            }
        } else {
            for (u32 i = n; i < v->size; i++) {
                Val* p = &v->data[i];
                p->~Val();
            }
            v->size = n;
        }
    }
    for (u32 i = v->size - 1; pos < i; i--) v->data[i] = v->data[i - 1];
    v->data[pos] = x;
}
