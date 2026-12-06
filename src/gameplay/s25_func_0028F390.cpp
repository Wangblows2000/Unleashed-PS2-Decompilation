#include "common.h"
extern "C" void func_006819D8(char* buf, const char* s);
extern "C" s32 func_00681AF0(char* s);
extern "C" void BasicString_AssignCStr(void* o, char* s);
struct S25P { char pad[4]; char sub[4]; };
extern S25P* D_00873180;
extern "C" void func_0028F390(const char* path) {
    char buf[0x200];
    S25P* o = D_00873180;
    func_006819D8(buf, path);
    if (func_00681AF0(buf)) {
        char c = buf[func_00681AF0(buf) - 1];
        switch (c) {
        case '/':
        case '\\':
            buf[func_00681AF0(buf) - 1] = 0;
            break;
        }
    }
    BasicString_AssignCStr(o->sub, buf);
}
