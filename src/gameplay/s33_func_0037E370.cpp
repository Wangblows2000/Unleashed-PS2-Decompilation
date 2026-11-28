#include "common.h"
extern "C" char D_007ECE38[], D_007ECE68[], D_007ECE58[], D_007ECE70[], D_007ECED8[], D_007ECE78[], D_007ECE90[], D_007ECE98[];
extern "C" s32 func_00681890(void* a, const char* b);
extern "C" s32 func_0037E370(void* self, void* s) {
    const char* names[8] = { D_007ECE38, D_007ECE68, D_007ECE58, D_007ECE70, D_007ECED8, D_007ECE78, D_007ECE90, D_007ECE98 };
    for (int i = 0; i < 8; i++) {
        if (!func_00681890(s, names[i])) return 0;
    }
    return 1;
}
