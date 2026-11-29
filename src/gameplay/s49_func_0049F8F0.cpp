#include "common.h"
extern "C" char D_007C2DE0[];
extern "C" f32 D_00870424;
extern "C" void func_001FA490(char*, char*);
extern "C" void func_001F9F50(char*, int);
extern "C" void func_001F9EC0(char*, int);
extern "C" void func_0049F8F0(char* self, f32 a, f32 b) {
    *(f32*)(self + 0x1364) = a;
    *(f32*)(self + 0x1368) = b;
    func_001FA490(self + 0x1370, D_007C2DE0);
    func_001F9F50(self + 0x1370, (int)(D_00870424 * *(f32*)(self + 0x1364)));
    func_001F9EC0(self + 0x1370, (int)(D_00870424 * *(f32*)(self + 0x1368)));
}
