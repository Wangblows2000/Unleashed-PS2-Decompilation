#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
class UnkVirt_0013F9F0_b { public: virtual void v0(); virtual void v1(); };
class Obj13 : public UnkVirt_0013F9F0_b { public: int rc; };
struct V13 {
    u32 type;
    union U { f32 f; Obj13* p; } u;
    V13(const V13& o) : type(o.type), u(o.u) {
        if (type & 0x08000000) u.p->rc++;
    }
    ~V13() {
        if (type & 0x08000000) {
            if (--u.p->rc == 0) u.p->v1();
        }
    }
};
extern "C" V13* func_0013EAE0(V13*, u32, u32);
struct Vec13 {
    char pad[0x18];
    V13* data;
    u32 n;
    u32 cap;
    void push_back(const V13& v) {
        if (cap <= n) {
            u32 nc = n * 2;
            nc = nc ? nc : 4;
            data = func_0013EAE0(data, cap * 8, nc * 8);
            cap = nc;
        }
        V13* d = data + n++;
        new (d) V13(v);
    }
};
extern "C" void func_0013F9F0(Vec13* dst, Vec13* src) {
    int n = src->n;
    if (n == 0) return;
    for (int i = 0; i < n; i++) {
        V13 t(src->data[i]);
        dst->push_back(t);
    }
}
