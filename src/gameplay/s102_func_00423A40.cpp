#include "common.h"
extern "C" int func_002173B0(void* a, int b);
extern "C" int func_00424470(void* a);
struct In { char pad[0x68]; void* q; };
struct T { char pad[4]; u8 b; char pad2[0x13]; In* in; };
static inline bool chk(T* t) {
    int a[4] = { 0x7F8760, 0x7F8730, 0x7F8720, 0 };
    int i = 0;
    while (a[i]) {
        if (!func_002173B0(t->in->q, a[i])) return false;
        i++;
    }
    return true;
}
extern "C" int func_00423A40(T* t) {
    if (!(t->b & 1)) return 0;
    if (!chk(t)) return 0;
    return func_00424470(t);
}
