#include "common.h"
extern "C" void func_000FEA60(int*);
extern "C" void func_0010B550(int, int);
extern "C" void func_000D6BF0(int);
extern "C" void func_0027FC40(int* self, int* it) {
    int n = *it;
    if (n == self[3]) {
        func_000FEA60(it);
        self[3] = *it;
    }
    func_0010B550(n, self[1]);
    func_000D6BF0(n);
    self[0]--;
}
