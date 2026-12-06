#include "common.h"
extern "C" void func_00284CA0(void*, void*);
extern "C" void func_00284C90(void*, void*);
extern "C" void func_000FEA60(void*);
class CD_00286430 { public: virtual ~CD_00286430(); };
class CSDLIB_RCPtr_CSDLIB_CScene : public CD_00286430 { public: virtual ~CSDLIB_RCPtr_CSDLIB_CScene() {} char pad[4]; };
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_002171D0(void*);
extern "C" void* func_002864C0(void*);
extern "C" void func_00287DA0(void*, s32);
struct It { s32 p; };
struct O { void* h; };
extern "C" void func_002172B0(O* o) {
    if (o->h) {
        It e; It b;
        func_00284CA0(&e, o->h);
        func_00284C90(&b, o->h);
        while (b.p != e.p) {
            { CSDLIB_RCPtr_CSDLIB_CScene t = func_002171D0(&b);
            func_00287DA0(func_002864C0(&t), 0); }
            func_000FEA60(&b);
        }
    }
}
