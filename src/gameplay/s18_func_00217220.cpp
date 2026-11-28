#include "common.h"
extern "C" void func_00284CA0(void*, void*);
extern "C" void func_00284C90(void*, void*);
extern "C" void func_000FEA60(void*);
class CD_00286430 { public: virtual ~CD_00286430(); };
class C_00850390 : public CD_00286430 { public: virtual ~C_00850390() {} char pad[4]; };
extern "C" C_00850390 func_002171D0(void*);
extern "C" void* func_002864C0(void*);
extern "C" void func_00287DA0(void*, s32);
struct It { s32 p; };
struct O { void* h; };
extern "C" void func_00217220(O* o) {
    if (o->h) {
        It e; It b;
        func_00284CA0(&e, o->h);
        func_00284C90(&b, o->h);
        while (b.p != e.p) {
            { C_00850390 t = func_002171D0(&b);
            func_00287DA0(func_002864C0(&t), 1); }
            func_000FEA60(&b);
        }
    }
}
