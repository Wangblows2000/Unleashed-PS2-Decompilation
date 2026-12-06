#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct B16 { char b[16]; };
extern "C" CVector func_0016DE60(void* p);
extern "C" void func_001F97A0(B16* out, CVector* in);
extern "C" void func_001908C0(void* p) {
  B16 out;
  CVector t = func_0016DE60(p);
  func_001F97A0(&out, &t);
}
