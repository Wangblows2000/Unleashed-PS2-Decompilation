#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_007C2DD0[];
extern "C" C_0084A2C0 func_000DB420(void*, void*);
static inline void half(char* p) {
    p[0] = 0;
    func_000DB420(p + 0x10, D_007C2DD0);
    func_000DB420(p + 0x20, D_007C2DD0);
    func_000DB420(p + 0x30, D_007C2DD0);
}
static inline void both(char* p) {
    half(p);
    half(p + 0x40);
}
extern "C" void func_0028FD00(char* s) {
    both(s + 0x40);
    func_000DB420(s + 0x20, D_007C2DD0);
    func_000DB420(s + 0x30, D_007C2DD0);
}
