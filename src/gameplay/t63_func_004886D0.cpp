#include "common.h"
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
extern "C" It func_00109B10(void* self, It f, It l);
extern "C" void* func_00109540(void* s, int k);
extern "C" void func_001FD0F0(void* p, void* a, int k);
extern "C" void func_00488830(void* s);
extern "C" void func_00487D90(void* s);
extern "C" void func_00488820(void* s, int k);
class CC_00109CA0 {
public:
    int f0; char f4[4]; void* f8;
    CC_00109CA0();
    ~CC_00109CA0() { func_00109B10(this, It(f8), It(f4)); }
};
struct S { char pad[0x28C]; int f28C; };
extern "C" void func_004886D0(S* s) {
    CC_00109CA0 a;
    func_001FD0F0(func_00109540(s, 0), &a, 0);
    if (a.f0) func_00488830(s);
    if ((s->f28C == 0) != 0) {
        func_00487D90(s);
        func_00488820(s, 0);
    }
}
