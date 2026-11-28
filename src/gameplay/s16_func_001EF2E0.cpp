#include "common.h"
extern "C" void func_001FA390(void* d, void* s);
extern "C" void func_001FA1B0(void* d, void* s);
extern "C" void func_001FA410(void* d, void* s);
extern "C" void func_001FA500(void* d, void* a, void* b);
struct M { char b[0x40]; };
extern "C" void func_001EF2E0(void* self, char* o) {
    M d, c, b, a;
    func_001FA390(&a, o + 0x70);
    func_001FA1B0(&b, o + 0x60);
    func_001FA410(&c, o + 0x50);
    func_001FA500(&d, &c, &b);
    func_001FA500(self, &d, &a);
}
