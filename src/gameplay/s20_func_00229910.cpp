#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(int, char*);
extern "C" int func_00229910(char* self, int x, int y, int z) {
    func_000DB420(x, self + 0x20);
    func_000DB420(y, self + 0x30);
    func_000DB420(z, self + 0x40);
    return 1;
}
