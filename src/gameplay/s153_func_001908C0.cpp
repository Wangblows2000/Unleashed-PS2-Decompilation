#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct B16 { char b[16]; };
extern "C" C_0084A2C0 func_0016DE60(void* p);
extern "C" void func_001F97A0(B16* out, C_0084A2C0* in);
extern "C" void func_001908C0(void* p) {
  B16 out;
  C_0084A2C0 t = func_0016DE60(p);
  func_001F97A0(&out, &t);
}
