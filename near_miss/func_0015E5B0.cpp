// near miss: 11/57, V3 temp stack slot (0x40 vs 0x20), beql vs beqz null check
#include "common.h"

inline void* operator new(unsigned int, void* p) { return p; }

struct V3 { f32 e[3]; V3() {} };
struct F { V3 v; s32 w; F() {} F(V3 a, s32 b) : v(a), w(b) {} };

extern "C" void func_0015E240(void);
extern "C" void func_0015E2F0(void);
extern "C" F* func_0015FA60(F* f);
extern "C" s32 func_0015E530(F* f);

struct VT {
    void* manager;
    void* invoker;
    VT(void* m, void* i) : manager(m), invoker(i) {}
    bool assign_to(F f, void* functor)
    {
        if (!func_0015E530(func_0015FA60(&f))) {
            new (functor) F(f.v, f.w);
            return true;
        }
        return false;
    }
};

struct Fn {
    VT* vtable;
    F functor;
    void assign(F f)
    {
        static VT stored_vtable((void*)func_0015E240, (void*)func_0015E2F0);
        if (stored_vtable.assign_to(f, &functor)) vtable = &stored_vtable;
        else vtable = 0;
    }
};

extern "C" void func_0015E5B0(Fn* self, F* f)
{
    self->assign(*f);
}
