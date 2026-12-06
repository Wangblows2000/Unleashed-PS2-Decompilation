#include "common.h"
struct O502A30;
typedef void (O502A30::*PM502A30)(const int&);
struct O502A30 { char pad[0x260]; PM502A30 pm; char pad2[0x288 - 0x26C]; s32 a; s32 b; };
extern "C" int func_0066E578(s32, s32);
extern "C" void CAnalysisPad_vfunc04(O502A30* s) {
    if (s->pm) {
        (s->*(s->pm))(func_0066E578(s->a, s->b));
    }
}
/* CAnalysisPad_vfunc04 was func_00502A30 (address 0x00502A30); evidence: analysis/naming/names.csv */
