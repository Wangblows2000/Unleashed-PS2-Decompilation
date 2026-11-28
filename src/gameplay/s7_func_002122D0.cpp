#include "common.h"
extern "C" int D_00872F58; 
extern "C" void func_00552AF0(int, int, int, int);
struct B { unsigned n:30; };
struct X { int a; int pad; union { unsigned w; B b; }; };
extern "C" void func_002122D0(X* p) { if (!(*(volatile unsigned*)&p->w & 0x80000000)) func_00552AF0(D_00872F58, p->a, p->b.n << 4, 0x16); }
