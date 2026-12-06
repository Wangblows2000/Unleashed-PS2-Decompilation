#include "common.h"
extern "C" u8 D_00873318;
extern "C" int SquirrelObject_Construct(void*);
extern "C" void func_001F5800();
extern "C" void SqVM_Initialize(int);
extern "C" void ScriptBindings_RegisterAll(void*);
extern "C" void SquirrelObject_CompileScript(void*, int, int);
extern "C" int SquirrelObject_OperatorAssign(int, void*);
extern "C" void SquirrelObject_CopyConstruct(void*, int);
extern "C" void SquirrelObject_Destruct(void*, int);
extern "C" int func_0030A580(void* o, int* b, int c, int d) {
    if (D_00873318) {
        return SquirrelObject_Construct(o);
    }
    func_001F5800();
    SqVM_Initialize(0);
    ScriptBindings_RegisterAll(b);
    char tmp[16];
    SquirrelObject_CompileScript(tmp, c, d);
    SquirrelObject_CopyConstruct(o, SquirrelObject_OperatorAssign(*b, tmp));
    SquirrelObject_Destruct(tmp, -1);
    return 0;
}
