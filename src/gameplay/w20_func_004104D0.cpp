// Squirrel n>=2 getter, call, call with saved value
// Names unknown.
#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, int i, int* out);
extern "C" void func_004CA960();
extern "C" void func_00215B80(int x);
extern "C" int func_004104D0(void* o, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        int x = 0;
        if (n >= 2) sq_getinteger(L, 2, &x);
        int t = x;
        func_004CA960();
        func_00215B80(t);
        return 0;
    }
    return -1;
}
