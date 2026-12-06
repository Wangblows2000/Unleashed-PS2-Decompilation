#include "common.h"
extern "C" int func_001F5280(int a, int b);
extern "C" void sq_getuserdata(void* p, int a, int b, int c);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
extern "C" int func_001F4F10(int a, int b, int c, int d) {
    int ret = 0;
    if (func_001F5280(a, b)) {
        sq_getuserdata(D_00872F70, -1, c, d);
        func_00119B60(D_00872F70, 1);
        ret = 1;
    }
    func_00119B60(D_00872F70, 1);
    return ret;
}
