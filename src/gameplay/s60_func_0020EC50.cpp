#include "common.h"
class E { public: char pad[0x114]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(int a, int b); virtual void v10(); };
class A { public: int id; char pad[0x10C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual int v5(); virtual void v6(); virtual int v7();
  char pad2[0x2C0 - 0x114]; E** arr; int x2C4; };
extern "C" float func_001EC4E0(float);
extern "C" void func_00502D90(A*, float);
extern "C" void func_0020EC50(A* a, float f) {
  if (a->id != -1) {
    if (a->v7()) {
      func_00502D90(a, func_001EC4E0(f));
      a->x2C4 = 0;
      for (int i = 0; i < 4; i++) {
        int r = a->v5();
        a->arr[i]->v9(a->x2C4, r);
      }
    } else {
      for (int i = 0; i < 4; i++) a->arr[i]->v10();
    }
  }
}
