#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" s32 func_001192E0(void*, s32, void*);
extern "C" void func_00119170(void*, s32, void*);
extern "C" s32 func_00119400(void*, s32);
extern "C" char* func_00682150(char*, char*);
extern "C" void func_00116CB0(void*, s32);
extern "C" s32 func_0011AB80(void*, const char*);
extern "C" char D_007AB108[];
extern "C" s32 func_0011F500(void* self) {
    s32 x3c = 0;
    char* p38;
    char* p34;
    s32 n = func_00119AD0(self);
    if (n > 1) {
        if (func_001192E0(self, 1, &p38) >= 0) {
            if (func_001192E0(self, 2, &p34) >= 0) {
                if (n > 2) func_00119170(self, 3, &x3c);
                s32 idx = x3c;
                if (idx < func_00119400(self, 1)) {
                    if (idx >= 0) {
                        char* r = func_00682150(p38 + idx, p34);
                        if (r) {
                            func_00116CB0(self, r - p38);
                            return 1;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return func_0011AB80(self, D_007AB108);
}
