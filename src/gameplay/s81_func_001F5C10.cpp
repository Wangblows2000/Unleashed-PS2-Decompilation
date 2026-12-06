#include "common.h"
extern "C" void* D_00872F70;
extern "C" char D_007BFD08[];
extern "C" char D_007BFD10[];
extern "C" char D_007BFD40[];
extern "C" char D_007BFD48[];
extern "C" void sq_pushstring(void* g, int a, int b);
extern "C" void func_00117E60(void* g, int a, int b);
extern "C" void SquirrelObject_Construct(void* p);
extern "C" void func_001F48E0(void* p, int a);
extern "C" void SquirrelObject_Destruct(void* p, int a);
extern "C" void SquirrelObject_CopyConstruct(void* d, void* s);
extern "C" int func_00681140(char* b, int n, const char* f, ...);
extern "C" void func_00680420(const char* s);
extern "C" void sq_setparamscheck(void* g, int a, char* s);
extern "C" void sq_newslot(void* g, int a, int b);
extern "C" int CreateFunction(void* out, int a, int b, char* name) {
    char tmp[16];
    char buf[0x40];
    sq_pushstring(D_00872F70, b, -1);
    func_00117E60(D_00872F70, a, 0);
    SquirrelObject_Construct(tmp);
    func_001F48E0(tmp, -1);
    char* p = buf;
    int c = 0xFFFE7961;
    if (name) {
        if (*name == '*') {
            p = 0;
            c = 0;
        } else {
            if (func_00681140(p, 0x40, D_007BFD08, name) < 0) {
                func_00680420(D_007BFD10);
            }
        }
    } else {
        func_00681140(p, 0x40, D_007BFD40, D_007BFD48);
    }
    if (p) sq_setparamscheck(D_00872F70, c, p);
    sq_newslot(D_00872F70, -3, 0);
    SquirrelObject_CopyConstruct(out, tmp);
    SquirrelObject_Destruct(tmp, -1);
    return 0;
}
/* CreateFunction was func_001F5C10 (address 0x001F5C10); evidence: analysis/naming/names.csv */
