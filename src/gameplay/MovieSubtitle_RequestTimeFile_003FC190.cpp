#include "common.h"
extern "C" char D_007F5D30[];
extern "C" void func_00681230(char* b, const char* f, ...);
extern "C" void* func_004DEE60(char* b);
extern "C" void func_000FD460(void* p, void* r, int a, int b, int c);
extern "C" void MovieSubtitle_RequestTimeFile(char* s, u16 id) {
    if (*(int*)(s + 0x80C) == 0) {
        char buf[0x200];
        func_00681230(buf, D_007F5D30, id);
        func_000FD460(s + 0x814, func_004DEE60(buf), 0xB, 0, 0);
    }
}
/* MovieSubtitle_RequestTimeFile was func_003FC190 (address 0x003FC190); evidence: analysis/naming/names.csv */
