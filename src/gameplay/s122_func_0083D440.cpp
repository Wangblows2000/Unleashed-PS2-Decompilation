#include "common.h"
extern "C" char D_008979F0[];
extern "C" char D_008979E0[];
extern "C" char D_007FA328[];
extern "C" void func_000FD090(void*);
extern "C" void func_000FD190(void*);
extern "C" void func_00681230(void*, void*);
extern "C" void func_0043D650();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083D440() {
    char* p = D_008979F0;
    func_000FD090(p + 4);
    func_000FD090(p + 0x34);
    *(int*)p = 0;
    func_000FD190(p + 4);
    *(int*)(p + 0x30) = 0;
    func_000FD190(p + 0x34);
    *(int*)(p + 0x60) = 0;
    func_00681230(p + 0x64, D_007FA328);
    func_00681230(p + 0x74, D_007FA328);
    func_00681230(p + 0x84, D_007FA328);
    func_00539F80(D_008979F0, func_0043D650, D_008979E0);
}
