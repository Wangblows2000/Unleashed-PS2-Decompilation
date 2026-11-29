#include "common.h"
extern "C" s32 func_00100740(char*, char*);
extern char D_007EAFE0[];
extern char D_007EAFE8[];
extern char D_007EAFF0[];
extern char D_007EAFF8[];
extern char D_007EB000[];
extern char D_007EB010[];
extern char D_007EB020[];
extern char D_007EB030[];
extern char D_007EB038[];
extern "C" void func_00365E60(void* self, char* s, s32* out) {
    if (!func_00100740(s, D_007EAFE0)) { *out = 0; return; }
    if (!func_00100740(s, D_007EAFE8)) { *out = 1; return; }
    if (!func_00100740(s, D_007EAFF0)) { *out = 2; return; }
    if (!func_00100740(s, D_007EAFF8)) { *out = 3; return; }
    if (!func_00100740(s, D_007EB000)) { *out = 4; return; }
    if (!func_00100740(s, D_007EB010)) { *out = 5; return; }
    if (!func_00100740(s, D_007EB020)) { *out = 6; return; }
    if (!func_00100740(s, D_007EB030)) { *out = 7; return; }
    func_00100740(s, D_007EB038);
    *out = 9;
}
