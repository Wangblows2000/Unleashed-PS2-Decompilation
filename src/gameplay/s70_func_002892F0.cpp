#include "common.h"
extern "C" {
extern char D_007CB7F8[];
int func_00681AF0(void*);
void* func_0028DEF0(int, char*, int);
void func_006819D8(void*, void*);
char* func_00681700(void*, int);
int func_00681DD8(void*, int, int);
void func_002893C0(void*);
int func_00289450(void*, int, int*);
void func_0028DF20(void*);
}
struct S70P { int a; int b; };
extern "C" int func_002892F0(void* s, S70P* p, int* out) {
  if (out) *out = 0;
  int n = func_00681AF0(s);
  char* buf = (char*)func_0028DEF0(n + 1, D_007CB7F8, 0x29B);
  func_006819D8(buf, s);
  char* sl = func_00681700(buf, 0x2F);
  if (func_00681DD8(buf, p->b, sl - buf) != 0) return 0;
  func_002893C0(buf);
  int r = func_00289450(buf, p->a, out);
  func_0028DF20(buf);
  return r;
}
