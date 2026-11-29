#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Q { char pad[4]; };
extern "C" Q* func_00164070();
extern "C" int func_001DD110(Q*, void*);
extern "C" C_0084A2C0 func_0016E610(Q*);
extern "C" C_0084A2C0 func_001835B0(Q*);
extern "C" float func_001F9300(C_0084A2C0*, C_0084A2C0*);
extern "C" void func_0016E330(Q*, int);
extern "C" void func_00176D90(void*);
extern "C" void func_0020DA50(void* a) {
  Q* q = func_00164070();
  if (func_001DD110(q, a)) return;
  C_0084A2C0 x = func_0016E610(q);
  C_0084A2C0 y = func_001835B0(q);
  float d = func_001F9300(&x, &y);
  if (d > 0.25f) func_0016E330(q, 2);
  else if (d < -0.25f) func_0016E330(q, 1);
  else func_0016E330(q, 0);
  func_00176D90(a);
}
