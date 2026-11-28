#include "common.h"
extern "C" void func_000DBA30(void* obj);
extern "C" void func_00278600(u8* self, void* a1) {
    if (*(void**)(self + 0xE8) != 0) {
        *(void**)(self + 0xE0) = a1;
        func_000DBA30(*(void**)(self + 0xE8));
    }
}
