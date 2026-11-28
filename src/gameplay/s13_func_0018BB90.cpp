#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_0018FD90(void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" int func_0018BB90(char* self, void* a, void* b) {
    if (func_0018FD90(self)) {
        func_000DB420(a, self + 0x610);
        func_000DB420(b, self + 0x620);
        return 1;
    }
    return 0;
}
