#include "common.h"
struct It { int a; int b; };
extern "C" char* func_0010C500(void* self, int* key);
extern "C" void func_0010C390(It*, int);
extern "C" void func_0010C360(It*, char*);
extern "C" void func_0010C2B0(It*, int);
extern "C" void func_0010C250(void* self, int key, int v) {
    char* q = func_0010C500(self, &key) + 4;
    It it;
    func_0010C390(&it, v);
    func_0010C360(&it, q);
    func_0010C2B0(&it, -1);
}
