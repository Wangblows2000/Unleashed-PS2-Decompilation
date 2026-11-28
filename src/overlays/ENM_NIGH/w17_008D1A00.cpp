/* w17: ENM_NIGH 0x008D1A00, 204 bytes. Switch on a mode 0..7 selecting a packed id passed to a helper; roles TENTATIVE. */
#include "common.h"
extern "C" void func_008D1AD0(u8* self, s32 id);
extern "C" void func_008D1A00(u8* self, u32 mode) {
    switch (mode) {
    case 0: func_008D1AD0(self, 0x82AAE); break;
    case 1: func_008D1AD0(self, 0x92AAE); break;
    case 2: func_008D1AD0(self, 0xA2AAE); break;
    case 3: func_008D1AD0(self, 0x42AAE); break;
    case 4: func_008D1AD0(self, 0x31CAE); break;
    case 5: func_008D1AD0(self, 0x2AAE); break;
    case 6: func_008D1AD0(self, 0xB2AAE); break;
    case 7: func_008D1AD0(self, 0xC2AAE); break;
    }
}
