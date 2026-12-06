#include "common.h"
extern "C" void func_002859A0(char** out, void* tree, int* key);
extern "C" void func_00285930(char** out, void* tree, int* key);
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void CsdmRCPtr_Assign(void* p, void* v);
extern "C" void func_00286560(void* p, void* v);
extern "C" u8 D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void* ret, char* m, int key) {
    int k = key;
    char* b;
    char* a;
    func_002859A0(&a, m + 0x10, &k);
    func_00285930(&b, m + 0x10, &k);
    char* n = b;
    if (n != a) {
        CSDLIB_RCPtrAbs_Construct(ret);
        *(void**)ret = D_00850390;
        CsdmRCPtr_Assign(ret, n + 0x10);
    } else {
        CSDLIB_RCPtrAbs_Construct(ret);
        *(void**)ret = D_00850390;
        func_00286560(ret, 0);
    }
}
/* CsdmProject_GetSceneByKey was func_002843D0 (address 0x002843D0); evidence: analysis/naming/names.csv */
