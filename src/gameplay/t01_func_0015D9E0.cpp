#include "common.h"
extern "C" void func_001192E0(void*, int, char**);
extern "C" int func_00119400(void*, int);
extern "C" int func_0067DB18(int);
extern "C" void func_00116C00(void*, char*, int);
extern "C" int func_0015D9E0(void* self) {
    char* str;
    func_001192E0(self, 2, &str);
    int n = func_00119400(self, 2);
    char* s = str;
    char* e;
    if (n == 0) {
        e = s;
    } else {
        char* p = s + (n - 1);
        while (p != s && func_0067DB18(*p)) p--;
        e = p + 1;
    }
    func_00116C00(self, str, e - str);
    return 1;
}
