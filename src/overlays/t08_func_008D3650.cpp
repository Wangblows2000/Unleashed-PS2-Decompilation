#include "common.h"
class CVector_ENM_NIGH { public: char pad[0xC]; virtual ~CVector_ENM_NIGH() {} };
extern "C" CVector_ENM_NIGH func_00214E20(s32);
extern "C" CVector_ENM_NIGH func_008D0250(s32, const CVector_ENM_NIGH&);
extern "C" s32 func_008D3650(u8* self, u8* msg) {
    CVector_ENM_NIGH a = func_00214E20(*(s32*)(self + 0xD0));
    func_008D0250(*(s32*)(msg + 0x10), a);
    return 1;
}
