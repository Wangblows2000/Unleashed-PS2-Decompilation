#include "common.h"
extern "C" char D_007C7470[];
extern "C" void func_006819D8(void* p);
extern "C" void func_00681230(void* d, char* s, void* a, void* b);
extern "C" void func_00240C00(void* p, int f);
extern "C" void func_00240B80(void* p, void* q);
extern "C" int func_0023BD30(u8* self, int flag) {
    if (*self) {
        if (flag) func_006819D8(self + 0x48);
        if (*(int*)(self + 4)) {
            char buf[0x70];
            func_00681230(buf, D_007C7470, self + 8, self + 0x48);
            func_00240C00(*(void**)(self + 4), 0);
            func_00240B80(*(void**)(self + 4), buf);
            return 1;
        }
    }
    return 0;
}
