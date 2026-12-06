#include "common.h"
extern "C" void __dla__FPv_thunk(void* p, u32 n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_00139240(void* p, s16 f);
class R { public: virtual void v0(); virtual void v1(); s32 ref; };
struct H {
    u32 f; R* r;
    ~H() { if (f & 0x08000000) { if (--r->ref == 0) r->v1(); } }
};
struct E1 { H h; char pad[0xC]; };
struct E2 { u32 a; H h1; H h2; };
template <class T> struct VT {
    T* p; u32 n; u32 c;
    ~VT() { if (c) __dla__FPv_thunk(p, c * sizeof(T)); }
};
template <class T> struct VD {
    T* p; u32 n; u32 c;
    ~VD() {
        if (c) {
            for (u32 i = 0; i < n; i++) (&p[i])->~T();
            __dla__FPv_thunk(p, c * sizeof(T));
        }
    }
};
class UnkNode_00139240 {
public:
    u32 f0;
    VD<E1> m04;
    VT<u32> m10;
    char pad1c[8];
    VT<u32> m24;
    VT<u32> m30;
    VD<H> m3c;
    VD<H> m48;
    VD<E2> m54;
    VT<u64> m60;
    VD<E1> m6c;
    H h78;
    H h80;
    H h88;
    H h90;
    u32 f98;
    VT<u64> m9c;
    u32 fa8;
    VT<u32> mac;
    VT<u32> mb8;
    char padc4[0x10];
    VT<UnkNode_00139240*> kids;
    char pade0[8];
    static void operator delete(void* p) { func_000D6BF0(p); }
    ~UnkNode_00139240();
};
UnkNode_00139240::~UnkNode_00139240() {
    while (kids.n) {
        UnkNode_00139240* c = kids.p[kids.n - 1];
        func_00139240(c, -1);
        __dla__FPv_thunk(c, sizeof(UnkNode_00139240));
        kids.n--;
    }
}
