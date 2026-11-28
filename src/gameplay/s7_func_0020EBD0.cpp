#include "common.h"
class B { public: char pad[0x110]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int v6(); };
class D : public B { public: char pad2[0x2C0-0x114]; int* arr; };
extern "C" int func_0020EBD0(D* d, int i) { if (i == -1) return d->v6(); return d->arr[i]; }
