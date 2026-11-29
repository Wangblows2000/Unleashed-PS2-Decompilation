#include "common.h"
struct M { char b[0x40]; };
extern "C" void func_001FA450(M*, f32, f32, f32);
extern "C" void func_001FA500(M*, void*, M*);
extern "C" void func_001FA490(void*, M*);
extern "C" void func_00253210(void* a0, char* a1, void* a2) {
    M m2, m1;
    func_001FA450(&m1, 0.0f, 0.7999999523162842f, 1.0f);
    func_001FA500(&m2, a1 + 0x80, &m1);
    func_001FA490(a2, &m2);
}
