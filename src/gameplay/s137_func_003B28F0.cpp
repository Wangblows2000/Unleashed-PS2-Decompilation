#include "common.h"
extern "C" char D_007F0A58[], D_007F0A68[], D_007F0A78[], D_007F0A88[], D_007EFEE8[], D_007EFED8[], D_007F0A98[], D_007F0AA8[], D_007F1058[], D_007F0AB8[], D_007F0A90[];
extern u8 D_00871C94;
extern "C" int func_00217530(void*, char*, char*);
struct CD_00286430 { virtual ~CD_00286430(); unsigned unk4; };
struct CSDLIB_RCPtr_CSDLIB_CScene : CD_00286430 { ~CSDLIB_RCPtr_CSDLIB_CScene() {} };
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_002194A0(void* s, void* a, void* b, int n);
extern "C" void func_003B28F0(char* self) {
    char* arr1[5] = {D_007F0A58, D_007F0A68, D_007F0A78, D_007F0A88, 0};
    char* arr2[3] = {D_007EFEE8, D_007EFED8, 0};
    for (int i = 0; arr1[i]; i++) {
        for (int j = 0; arr2[j]; j++) {
            if (func_00217530(self + 0x628, arr1[i], arr2[j])) {
                func_002194A0(self + 0x628, arr1[i], arr2[0], 1);
                break;
            }
        }
    }
    for (int j = 0; arr2[j]; j++) {
        if (func_00217530(self + 0x5E4, D_007F0A90, arr2[j])) {
            func_002194A0(self + 0x5E4, D_007F0A90, arr2[0], 1);
        }
    }
    if (D_00871C94) {
        char* arr3[3] = {D_007F0A98, D_007F0AA8, 0};
        char* arr4[3] = {D_007F1058, D_007F0AB8, 0};
        for (int i = 0; arr3[i]; i++) {
            for (int j = 0; arr4[j]; j++) {
                if (func_00217530(self + 0x628, arr3[i], arr4[j])) {
                    func_002194A0(self + 0x628, arr3[i], arr4[0], 1);
                    break;
                }
            }
        }
    }
}
