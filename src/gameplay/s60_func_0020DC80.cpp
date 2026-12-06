#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct Q { char pad[0x114]; int f114; };
extern "C" float D_00873074;
extern "C" void func_00176D50(void*);
extern "C" Q* func_00164070(void*);
extern "C" void func_0016E2C0(Q*, int);
extern "C" void func_00185AB0(Q*, float);
extern "C" int func_00167510(int, int*, float*, int);
extern "C" float func_00167660(int);
extern "C" CVector func_00183720(Q*);
extern "C" CVector func_0016F6D0(CVector*, float);
extern "C" void func_00183320(Q*, CVector*);
extern "C" void func_001DC470(Q*);
extern "C" void func_0020DC80(void* a) {
  func_00176D50(a);
  Q* q = func_00164070(a);
  func_0016E2C0(q, 0xA7);
  func_00185AB0(q, -1.0f);
  int p; float f;
  float r;
  if (func_00167510(q->f114, &p, &f, 0x107)) r = f * func_00167660(p);
  else r = D_00873074;
  { CVector x = func_00183720(q);
  CVector y = func_0016F6D0(&x, 1.0f - r);
  func_00183320(q, &y); }
  func_001DC470(q);
}
