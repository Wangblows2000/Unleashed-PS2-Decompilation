#include "common.h"
class C_00866548 { public: char pad[0xC]; virtual ~C_00866548() {} };
extern "C" C_00866548 func_00214E20(s32);
extern "C" C_00866548 func_008D0250(s32, const C_00866548&);
extern "C" s32 func_008D3650(u8* self, u8* msg) {
    C_00866548 a = func_00214E20(*(s32*)(self + 0xD0));
    func_008D0250(*(s32*)(msg + 0x10), a);
    return 1;
}
