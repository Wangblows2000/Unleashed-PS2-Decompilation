#include "common.h"
extern "C" char D_007F1AC0[], D_007F1B10[];
extern "C" void PauseMenu_UpdateControlInfoSelection(void* s);
extern "C" int func_002173B0(void* m, void* s);
extern "C" void func_003B9930(void* s);
struct S { char pad[0x3A8]; char m[1]; };
static inline u16 find(S* s) {
    char* arr[3] = { D_007F1AC0, D_007F1B10, 0 };
    int i = 0;
    goto test;
body:
    if (!func_002173B0(s->m, arr[i])) return 1;
    i++;
test:
    if (arr[i]) goto body;
    return 0;
}
extern "C" void func_003B9E40(S* s) {
    PauseMenu_UpdateControlInfoSelection(s);
    if (!find(s)) func_003B9930(s);
}
