#include "common.h"
struct It { char* n; It() {} It(const It& o) : n(o.n) {} };
extern "C" It func_002AFE00(void* m, const int& key);
extern "C" void func_002B08A0(void* p);
extern "C" void func_000D6700(void* p);
extern "C" void func_002B0110(void* m, It it);
extern "C" void func_002AFBD0(char* m, int key) {
    It it = func_002AFE00(m, key);
    if (it.n == m + 4) return;
    func_002B08A0(*(void**)(it.n + 0x14));
    if (*(void**)(it.n + 0x14) != 0) {
        func_000D6700(*(void**)(it.n + 0x14));
        *(void**)(it.n + 0x14) = 0;
    }
    func_002B0110(m, it);
}
