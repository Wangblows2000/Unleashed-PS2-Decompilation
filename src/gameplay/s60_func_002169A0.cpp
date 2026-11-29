#include "common.h"
class O { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct T { char pad[0x38]; void* m; O* o; };
extern "C" void* func_000E62E0(void*, int);
extern "C" void func_000F6200(void*);
extern "C" void func_000F6280(void*);
extern "C" void func_000F6260(void*);
extern "C" int func_000E67B0(void*);
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void*, int);
extern "C" void func_002169A0(T* t) {
  if (func_000E62E0(t->m, 0)) func_000F6200(func_000E62E0(t->m, 0));
  u8 s = 0;
  if (func_000E62E0(t->m, 0)) {
    if (func_000E67B0(func_000E62E0(t->m, 0))) {
      s = 1;
      func_000F6280(func_000E62E0(t->m, 0));
    }
  }
  func_000D3120(func_000E59B0(), 0xB);
  if (s) func_000F6260(func_000E62E0(t->m, 0));
  if (t->o) t->o->v1();
}
