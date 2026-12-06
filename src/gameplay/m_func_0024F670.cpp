#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_001EF220();
extern "C" CVector func_000DB420(int, int);
extern "C" int func_0024F670(int, char* p) {
    func_000DB420(*(int*)(p + 0x10), func_001EF220());
    return 1;
}
