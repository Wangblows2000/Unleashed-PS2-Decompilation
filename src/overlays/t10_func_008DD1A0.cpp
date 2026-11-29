/* t10: ENM_NIGH 0x008DD1A0, 380 bytes. State-machine switch: leave the current state object (virtual exit with the owner), store the new state id at +0x13C, select one of 21 embedded state objects and enter it (virtual enter); roles TENTATIVE. */
#include "common.h"
class UnkVirt_008DD1A0 {
public:
    virtual void v0(s32 o);
    virtual void v1();
    virtual void v2(s32 o);
};
typedef UnkVirt_008DD1A0 S;
extern "C" void func_008DD1A0(u8* t, u32 s) {
    S* c = *(S**)t;
    if (c) {
        c->v2(*(s32*)(t + 0x140));
        *(S**)t = 0;
    }
    *(u32*)(t + 0x13C) = s;
    switch (s) {
    case 0: *(S**)t = (S*)(t + 0x8); break;
    case 1: *(S**)t = (S*)(t + 0x14); break;
    case 2: *(S**)t = (S*)(t + 0x30); break;
    case 3: *(S**)t = (S*)(t + 0x50); break;
    case 4: *(S**)t = (S*)(t + 0x58); break;
    case 5: *(S**)t = (S*)(t + 0x60); break;
    case 6: *(S**)t = (S*)(t + 0x6C); break;
    case 7: *(S**)t = (S*)(t + 0x74); break;
    case 8: *(S**)t = (S*)(t + 0x7C); break;
    case 9: *(S**)t = (S*)(t + 0x90); break;
    case 10: *(S**)t = (S*)(t + 0xB0); break;
    case 11: *(S**)t = (S*)(t + 0xBC); break;
    case 12: *(S**)t = (S*)(t + 0xC4); break;
    case 13: *(S**)t = (S*)(t + 0xCC); break;
    case 14: *(S**)t = (S*)(t + 0xDC); break;
    case 15: *(S**)t = (S*)(t + 0xFC); break;
    case 16: *(S**)t = (S*)(t + 0x108); break;
    case 17: *(S**)t = (S*)(t + 0x110); break;
    case 18: *(S**)t = (S*)(t + 0x118); break;
    case 19: *(S**)t = (S*)(t + 0x124); break;
    case 20: *(S**)t = (S*)(t + 0x134); break;
    }
    (*(S**)t)->v0(*(s32*)(t + 0x140));
}
