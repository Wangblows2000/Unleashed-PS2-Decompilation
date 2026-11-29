#include "common.h"
extern "C" void func_001192E0(void* o, s32 k, char** out);
extern "C" s32 func_00119400(void* o, s32 k);
extern "C" s32 func_0067DB18(char c);
extern "C" void func_00116C00(void* o, char* s, s32 n);
extern "C" s32 func_0015D8A0(void* o) {
    char* str;
    func_001192E0(o, 2, &str);
    s32 n = func_00119400(o, 2);
    char* e;
    char* b = str;
    while (*b != 0 && func_0067DB18(*b)) b++;
    char* s = str;
    if (n == 0) {
        e = s;
    } else {
        char* p = s + (n - 1);
        while (p != s && func_0067DB18(*p)) p--;
        e = p + 1;
    }
    func_00116C00(o, b, e - b);
    return 1;
}
