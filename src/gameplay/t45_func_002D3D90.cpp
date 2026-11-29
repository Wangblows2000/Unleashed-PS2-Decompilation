#include "common.h"
struct It { char* p; };
extern "C" int func_002D4230(void* a, void* b, char* buf);
extern "C" void func_002D3ED0(void* a0, It a1, void* a2, void* a3, char* e, int z, char* buf, int r);
extern "C" void func_002D3D90(void* a0, It a1, void* a2, void* a3, void* t0) {
    char buf[0x30];
    int r = func_002D4230(a2, t0, buf);
    func_002D3ED0(a0, a1, a2, a3, buf + 0x2F, 0, buf, r);
}
