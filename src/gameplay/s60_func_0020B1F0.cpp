#include "common.h"
class N { public: virtual void v0(); virtual int* v1(); };
struct Node { char pad[0x18]; N* o; };
struct Str { char pad[12]; };
struct It { Node* n; };
extern "C" char D_007C4B20[];
extern "C" int D_007A6000[];
extern "C" int D_007BC2C0[];
extern "C" void func_00164070();
extern "C" void func_0020AB00(void*);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_00176AD0(It*, void*, Str*);
extern "C" int func_00681890(int, int);
extern "C" int func_0020AA60(void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0020AC50(void*, int);
extern "C" void func_0020B1F0(char* t) {
  func_00164070();
  func_0020AB00(t);
  *(int*)(t + 0x70) = 1;
  Str s; It it;
  func_000DCC90(&s, D_007C4B20);
  func_00176AD0(&it, t + 0x38, &s);
  if (it.n != (Node*)(t + 0x3C)) {
    N* o = it.n->o;
    int* r = o ? o->v1() : D_007A6000;
    if (!func_00681890(*r, D_007BC2C0[0])) *(int*)(t + 0x70) = func_0020AA60((char*)it.n + 0x18);
  }
  func_000D2760(&s, -1);
  func_0020AC50(t, *(int*)(t + 0x70));
  *(char*)(t + 0x74) = 1;
  *(char*)(t + 0x75) = 0;
}
