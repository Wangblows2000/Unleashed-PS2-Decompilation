#include "common.h"
class UnkVirt_0015C430 {
public:
    virtual int v0(void* p, int n);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int v6();
};
extern "C" char D_007ACE00[];
extern "C" char D_007ACE20[];
extern "C" char D_007ACE58[];
extern "C" char D_007ACE68[];
extern "C" int sq_getinstanceup(void*, int, UnkVirt_0015C430**, int);
extern "C" void sq_getinteger(void*, int, int*);
extern "C" int sq_throwerror(void*, char*);
extern "C" void func_00116CB0(void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" f32 func_00689188(double);
extern "C" int _stream_readn(void* a0) {
    UnkVirt_0015C430* x = 0;
    if (sq_getinstanceup(a0, 1, &x, 0x80000000) < 0) return sq_throwerror(a0, D_007ACE00);
    if (x->v6() == 0) return sq_throwerror(a0, D_007ACE20);
    int t;
    sq_getinteger(a0, 2, &t);
    switch (t) {
    case 'l': { int v; if (x->v0(&v, 4) != 4) return sq_throwerror(a0, D_007ACE58); func_00116CB0(a0, v); break; }
    case 'i': { int v; if (x->v0(&v, 4) != 4) return sq_throwerror(a0, D_007ACE58); func_00116CB0(a0, v); break; }
    case 's': { s16 v; if (x->v0(&v, 2) != 2) return sq_throwerror(a0, D_007ACE58); func_00116CB0(a0, v); break; }
    case 'w': { u16 v; if (x->v0(&v, 2) != 2) return sq_throwerror(a0, D_007ACE58); func_00116CB0(a0, v); break; }
    case 'c': { s8 v; if (x->v0(&v, 1) != 1) return sq_throwerror(a0, D_007ACE58); func_00116CB0(a0, v); break; }
    case 'b': { u8 v; if (x->v0(&v, 1) != 1) return sq_throwerror(a0, D_007ACE58); func_00116CB0(a0, v); break; }
    case 'f': { f32 v; if (x->v0(&v, 4) != 4) return sq_throwerror(a0, D_007ACE58); func_00116D90(a0, v); break; }
    case 'd': { double v; if (x->v0(&v, 8) != 8) return sq_throwerror(a0, D_007ACE58); func_00116D90(a0, func_00689188(v)); break; }
    default: return sq_throwerror(a0, D_007ACE68);
    }
    return 1;
}
/* _stream_readn was func_0015C430 (address 0x0015C430); evidence: analysis/naming/names.csv */
