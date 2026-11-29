#include "common.h"
class Q {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void* s); virtual void v36(int n);
};
extern "C" char D_007C4990[];
extern "C" float D_00873058;
extern "C" Q* func_00164070();
extern "C" void func_0016E510(Q*, int);
extern "C" void func_0020A4C0(void*, int);
extern "C" int func_00167510(int, int*, float*, int);
extern "C" float func_00167660(int);
extern "C" void func_0020A4B0(void*, float);
extern "C" void func_00209FB0(void*);
extern "C" int func_0020A4D0(void*);
extern "C" void func_0020A410(void*, int);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_001856E0(Q*, int);
extern "C" void func_001856D0(Q*, int);
struct Bs { long long a; char m[16]; };
extern "C" void func_0020A520(void* self) {
  int p; float f;
  Bs s;
  Q* q = func_00164070();
  func_0016E510(q, 0);
  func_0020A4C0(self, 0);
  float r;
  if (func_00167510(*(int*)((char*)q + 0x114), &p, &f, 0x2E)) r = f * func_00167660(p);
  else r = D_00873058;
  func_0020A4B0(self, r);
  func_00209FB0(self);
  func_0020A410(self, func_0020A4D0(self));
  func_000DCC90(s.m, D_007C4990);
  q->v35(s.m);
  func_000D2760(s.m, -1);
  func_001856E0(q, 0x1A);
  func_001856D0(q, 0x13);
  q->v25();
  q->v36(0x24);
}
