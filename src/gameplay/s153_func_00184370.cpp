#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000ED300(void* a, void* b);
extern "C" CVector func_000DB420(void* a, void* b);
extern "C" void func_00184370(char* s) {
  {
    CVector t1 = func_000ED300(s + 0x190, s + 0x1A0);
    func_000DB420(s + 0x130, &t1);
  }
  s[0x465] = 0;
  s[0x464] = 0;
}
