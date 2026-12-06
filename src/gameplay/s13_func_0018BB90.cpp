#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_0018FD90(void*);
extern "C" CVector func_000DB420(void*, void*);
extern "C" int func_0018BB90(char* self, void* a, void* b) {
    if (func_0018FD90(self)) {
        func_000DB420(a, self + 0x610);
        func_000DB420(b, self + 0x620);
        return 1;
    }
    return 0;
}
