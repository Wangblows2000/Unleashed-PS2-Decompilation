#include "common.h"
struct S { int p0; char* arr; u32 n; char pad[0x58-0xC]; char sub[1]; };
struct G { char pad[0xC]; void* m; };
extern G* D_0077F760[];
extern char D_007BFDB0[];
extern "C" void* func_001F76B0(void*);
extern "C" void func_001F8050(void*);
extern "C" int func_001F76A0(void*, int);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void func_001F7570(void*, u32, int);
extern "C" void func_001F7120(S* s) {
  u32 i = 0;
  goto test;
body:
  {
    int j = i << 3;
    if (func_001F76B0(s->arr + j)) {
      func_001F8050(func_001F76B0(s->arr + j));
      u16* h = (u16*)((char*)func_001F76B0(s->arr + j) + 4);
      *h |= 1;
      func_001F76A0(s->arr + j, 0);
      i++;
    } else {
      if (!(i < 0x200)) { func_0067D008(D_0077F760[0]->m, D_007BFDB0); func_0067B560(); }
      func_001F7570(s->sub, i, 1);
      i++;
    }
  }
test:
  if (i < s->n) goto body;
}
