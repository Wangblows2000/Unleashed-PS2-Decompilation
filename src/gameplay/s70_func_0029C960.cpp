#include "common.h"
struct T70 { int w[4]; };
struct W70 { int pad[2]; T70 t; };
struct S70O { char p[0x114]; void* f114; };
class UnkVirt_0029C960 { public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
};
struct S70V : UnkVirt_0029C960 { char p[0x110]; void* f114; };
extern "C" {
extern f32 D_00873198;
extern int D_00871434;
S70V* func_00164070();
void func_0016E2C0(void*, int);
void func_001DC4E0(void*, int);
void func_001856D0(void*, int);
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
extern "C" void func_0029C960(S70U* u) {
  S70V* o = func_00164070();
  func_0016E2C0(o, 0xB5);
  func_001856D0(o, 0x50);
  o->v48();
  func_001DC4E0(o, 0);
  u->f70 = 0;
  if (func_00182E50(o)) {
    P70 p;
    f32 f;
    if (func_00167510(o->f114, &p.a, &p.b, 0x105)) {
      f = p.b * func_00167660(p.a);
    } else {
      f = D_00873198;
    }
    if (func_00188110(o) < f) {
      W70 w;
      func_000DCC90(&w.t, D_00871434);
      func_0016E760(o, &w.t);
      func_000D2760(&w.t, -1);
      return;
    }
  }
  func_00176D50(u);
}
