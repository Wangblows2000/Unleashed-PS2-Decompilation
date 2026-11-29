/* t12: ENM_NIGH 0x00908E20, 64 bytes. Delete the owned object at +0xC60 (virtual dtor, vptr at +0x1C) and clear the pointer; roles TENTATIVE. */
#include "common.h"
class UnkVirt_00908E20 { public: char pad[0x1C]; virtual ~UnkVirt_00908E20(); };
extern "C" void func_00908E20(u8* self) {
    delete *(UnkVirt_00908E20**)(self + 0xC60);
    *(void**)(self + 0xC60) = 0;
}
