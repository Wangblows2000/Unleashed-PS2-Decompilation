#include "common.h"
struct A { int f0; int f4; };
struct B { int f0; };
extern "C" void func_001FFFB0(A* p, int v);
extern "C" void func_001FFF20(B* p, int v);
extern "C" void func_000D6BF0(void* p);
inline void midA(A* t) { if (t) { if (t->f4) func_001FFFB0(t, t->f4); } }
inline void delA(A* t) { if (t) { midA(t); func_000D6BF0(t); } }
inline void midB(B* t) { if (t) { func_001FFF20(t, 0); } }
inline void delB(B* t) { if (t) { midB(t); func_000D6BF0(t); } }
struct SPA {
    A* px;
    SPA(A* p) : px(p) {}
    ~SPA() { delA(px); }
    void swap(SPA& o) { A* t = o.px; o.px = px; px = t; }
    void reset(A* p) { SPA(p).swap(*this); }
};
struct SPB {
    B* px;
    SPB(B* p) : px(p) {}
    ~SPB() { delB(px); }
    void swap(SPB& o) { B* t = o.px; o.px = px; px = t; }
    void reset(B* p) { SPB(p).swap(*this); }
};
extern "C" SPA D_00872F8C;
extern "C" SPB D_00872F90;
extern "C" void func_001FF550() {
    D_00872F8C.reset(0);
    D_00872F90.reset(0);
}
