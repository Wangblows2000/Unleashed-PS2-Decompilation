#include "common.h"
class N { public: virtual void v0(); virtual int* v1(); };
class Q {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25();
};
struct Node { char pad[0x18]; N* o; };
struct Str { char pad[12]; };
struct It { Node* n; };
extern "C" char D_007C4A10[];
extern "C" int D_007A6000[];
extern "C" int D_007BC2C0[];
extern "C" Q* func_00164070();
extern "C" void func_0020AB00(void*);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_00176AD0(It*, void*, Str*);
extern "C" int func_00681890(int, int);
extern "C" int func_0020AA60(void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0020AC50(void*, int);
extern "C" void func_001856D0(Q*, int);
extern "C" void func_0020A880(char* t) {
  Q* q = func_00164070();
  func_0020AB00(t);
  Str s; It it;
  int r2 = 1;
  func_000DCC90(&s, D_007C4A10);
  func_00176AD0(&it, t + 0x38, &s);
  if (it.n != (Node*)(t + 0x3C)) {
    N* o = it.n->o;
    int* r = o ? o->v1() : D_007A6000;
    if (!func_00681890(*r, D_007BC2C0[0])) r2 = func_0020AA60((char*)it.n + 0x18);
  }
  func_000D2760(&s, -1);
  func_0020AC50(t, r2);
  func_001856D0(q, 0x13);
  q->v25();
}
