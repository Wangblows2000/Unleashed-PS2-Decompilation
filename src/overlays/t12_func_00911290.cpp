/* t12: ENM_NIGH 0x00911290, 64 bytes. Call virtual slot 1 on the embedded objects at +0x5A0 and +0xD70; roles TENTATIVE. */
#include "common.h"
class UnkVirt_00911290 { public: virtual void v0(); virtual void v1(); };
extern "C" void func_00911290(u8* self) {
    ((UnkVirt_00911290*)(self + 0x5A0))->v1();
    ((UnkVirt_00911290*)(self + 0xD70))->v1();
}
