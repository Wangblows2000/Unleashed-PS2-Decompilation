#include "common.h"
struct T70 { int w[4]; };
struct W70 { int pad[2]; T70 t; };
struct S70O { char p[0x114]; void* f114; };
extern "C" {
extern f32 D_00873194;
extern int D_00871424;
S70O* func_00164070();
void func_0016E2C0(void*, int);
void func_001DC4E0(void*, int);
int func_00182E50(void*);
int func_00167510(void*, int*, f32*, int);
f32 func_00167660(int);
f32 func_00188110(void*);
void func_000DCC90(T70*, int);
void func_0016E760(void*, T70*);
void func_000D2760(T70*, int);
void func_00176D50(void*);
}
struct P70 { f32 b; int a; };
struct S70U { char p[0x70]; u8 f70; };
extern "C" void func_0029C320(S70U* u) {
  S70O* o = func_00164070();
  func_0016E2C0(o, 0xB4);
  func_001DC4E0(o, 1);
  if (func_00182E50(o)) {
    P70 p;
    f32 f;
    if (func_00167510(o->f114, &p.a, &p.b, 0x105)) {
      f = p.b * func_00167660(p.a);
    } else {
      f = D_00873194;
    }
    if (func_00188110(o) < f) {
      W70 w;
      func_000DCC90(&w.t, D_00871424);
      func_0016E760(o, &w.t);
      func_000D2760(&w.t, -1);
      return;
    }
  }
  u->f70 = 0;
  func_00176D50(u);
}
