#include "common.h"
extern "C" void func_002859A0(char** out, void* tree, int* key);
extern "C" void func_00285930(char** out, void* tree, int* key);
extern "C" void func_00286410(void* p);
extern "C" void CsdmRCPtr_Assign(void* p, void* v);
extern "C" void func_00286560(void* p, void* v);
extern "C" u8 D_00850390[];
extern "C" void func_002843D0(void* ret, char* m, int key) {
    int k = key;
    char* b;
    char* a;
    func_002859A0(&a, m + 0x10, &k);
    func_00285930(&b, m + 0x10, &k);
    char* n = b;
    if (n != a) {
        func_00286410(ret);
        *(void**)ret = D_00850390;
        CsdmRCPtr_Assign(ret, n + 0x10);
    } else {
        func_00286410(ret);
        *(void**)ret = D_00850390;
        func_00286560(ret, 0);
    }
}
