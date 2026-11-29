#include "common.h"
struct V { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_001FA500(V* o, void* a, void* b);
extern "C" void func_0023B040(void* t, int i, V* v);
struct T { char pad[0x5C]; char* o; };
extern "C" void func_0048C6C0(T* t, void* a1) {
    V l1;
    V l2;
    func_001FA490((char*)t + 0x280, a1);
    char* base = (char*)t;
    if (t->o) {
        func_001FA500(&l1, base + 0x240, base + 0x280);
        char* s = t->o;
        func_001FA490(s + 0x3A0, &l1);
        if (*(int*)(s + 0x420) >= 0) {
            func_001FA500(&l2, s + 0x360, s + 0x3A0);
            func_0023B040(s, *(int*)(s + 0x420), &l2);
        }
    }
}
