#include "common.h"
extern "C" void func_000E0FC0(void* p);
extern "C" void func_006D5510(void* p);
extern "C" void func_006D7F08(void);
extern "C" void func_000D6700(void* p);
extern "C" void func_00240990(int* self) {
    self[0x70 / 4] = 0;
    func_000E0FC0(self + 4);
    if (self[0]) {
        func_006D5510((void*)self[0]);
        func_006D7F08();
        self[0] = 0;
    }
    if (self[1]) {
        func_000D6700((void*)self[1]);
        self[1] = 0;
    }
    if (self[0x74 / 4]) {
        func_000D6700((void*)self[0x74 / 4]);
        self[0x74 / 4] = 0;
    }
    if (self[0x78 / 4]) {
        func_000D6700((void*)self[0x78 / 4]);
        self[0x78 / 4] = 0;
    }
}
