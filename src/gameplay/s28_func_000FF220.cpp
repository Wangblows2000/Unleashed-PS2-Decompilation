#include "common.h"
class O { public: char pad[0x24]; virtual void v0(); virtual void v1(); virtual void v2(s32 a, s32 b, s32 c); virtual void v3(s32 a, s32 b, s32 c); };
class T { public:
    s32 f0; u32 n; void** data;
    virtual void v0(); virtual O* v1();
};
extern "C" s32 func_00100740(void* a, void* b);
extern "C" void func_000D71D0(T* t, void** pos, s32 n, O** pp);
extern "C" s32 func_000FF220(T* t, char* name, s32 a2, s32 a3) {
    if (!name || !*name) return -1;
    for (u32 i = 0; i < t->n; i++) {
        if (!func_00100740(t->data[i], name)) return i;
    }
    O* o = t->v1();
    if (o) {
        o->v2((s32)name, a2, a3);
        func_000D71D0(t, t->data + t->n, 1, &o);
        return t->n - 1;
    }
    return -1;
}
