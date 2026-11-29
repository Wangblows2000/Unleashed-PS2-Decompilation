#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED300(void* a, void* b);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" void func_00184370(char* s) {
  {
    C_0084A2C0 t1 = func_000ED300(s + 0x190, s + 0x1A0);
    func_000DB420(s + 0x130, &t1);
  }
  s[0x465] = 0;
  s[0x464] = 0;
}
