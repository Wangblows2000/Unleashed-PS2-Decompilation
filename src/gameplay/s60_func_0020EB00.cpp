#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CC_000E2BC0 { char pad[0x124]; CC_000E2BC0(); };
struct CC_000E2DF0 { char pad[0x118]; CC_000E2DF0(); };
struct CC_004DD6D0 { char pad[0x118]; CC_004DD6D0(); };
struct CC_004E19E0 { char pad[0x118]; CC_004E19E0(); };
struct H { char pad[0x2C0]; void** arr; };
extern "C" void func_0020EB00(H* h) {
  h->arr[0] = new CC_000E2BC0;
  h->arr[1] = new CC_000E2DF0;
  h->arr[2] = new CC_004DD6D0;
  h->arr[3] = new CC_004E19E0;
}
