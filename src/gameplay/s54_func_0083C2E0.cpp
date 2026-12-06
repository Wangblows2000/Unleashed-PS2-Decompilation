#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" char D_00885630[];
extern "C" char D_00885620[];
extern "C" char D_00885A40[];
extern "C" char D_00885A30[];
extern "C" void __construct_array(void*, void (*)(), void (*)(), int, int);
extern "C" void CVector_Construct2();
extern "C" void CVector_Destruct();
extern "C" void func_002BDBE0();
extern "C" void func_001F94C0(void*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083C2E0() {
    __construct_array(D_00885630, CVector_Construct2, CVector_Destruct, 0x10, 0x40);
    func_00539F80(0, func_002BDBE0, D_00885620);
    *(void**)(D_00885A40 + 0xC) = D_0084A2C0;
    func_001F94C0(D_00885A40);
    func_00539F80(D_00885A40, CVector_Destruct, D_00885A30);
}
