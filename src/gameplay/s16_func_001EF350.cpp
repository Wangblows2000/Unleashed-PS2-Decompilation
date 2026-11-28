#include "common.h"
extern "C" void func_001FA390(void* d, void* s);
extern "C" void func_001F8840(void* d, void* a, void* b);
extern "C" void func_001FA1B0(void* d, void* s);
extern "C" void func_001FA410(void* d, void* s);
extern "C" void func_001FA500(void* d, void* a, void* b);
struct M { char b[0x40]; };
struct V { char b[0x10]; };
extern "C" void func_001EF350(void* self, char* o) {
    M e, d, c;
    V v;
    M a;
    func_001FA390(&a, o + 0x70);
    func_001F8840(&v, o + 0x60, o + 0x100);
    func_001FA1B0(&c, &v);
    func_001FA410(&d, o + 0x50);
    func_001FA500(&e, &d, &c);
    func_001FA500(self, &e, &a);
}
