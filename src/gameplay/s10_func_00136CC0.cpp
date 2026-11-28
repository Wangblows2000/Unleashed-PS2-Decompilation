#include "common.h"
struct T { char pad[0x60]; int e; };
extern "C" void func_00136CC0(T* t, int i, int k, long v) {
    switch (k) {
    case 0: *(char*)(t->e + (i << 3) + 5) = v; break;
    case 1:
    case 4: *(int*)(t->e + (i << 3)) = v; break;
    case 2: *(char*)(t->e + (i << 3) + 6) = v; break;
    case 3: *(char*)(t->e + (i << 3) + 7) = v; break;
    }
}
