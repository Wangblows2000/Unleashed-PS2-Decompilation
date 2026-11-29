/* t10: ENM_NIGH 0x008F19F0, 160 bytes. React to an event id: mark the object busy, set the model's channel 3, then for events 6/7 set channel 7, for 0x13 channel 2, and for 0x17 clear the busy mark; roles TENTATIVE. */
#include "common.h"
extern "C" void func_0039C140(s32 h, s32 a);
extern "C" void func_008F19F0(u8* o, s32 k) {
    *(s32*)(o + 0xA4C) = 1;
    func_0039C140(*(s32*)(o + 0x594), 3);
    switch (k) {
    case 6:
        func_0039C140(*(s32*)(o + 0x594), 7);
        break;
    case 7:
        func_0039C140(*(s32*)(o + 0x594), 7);
        break;
    case 0x13:
        func_0039C140(*(s32*)(o + 0x594), 2);
        break;
    case 0x17:
        *(s32*)(o + 0xA4C) = 0;
        break;
    }
}
