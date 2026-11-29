#include "common.h"
extern "C" void func_002485E0(char*, int, int);
extern "C" void func_00248680(char*, int);
extern "C" void func_002677B0(char*);
extern "C" void func_002F1700(int);
extern "C" void func_002676B0(char* p, int kind, char* q) {
    *(int*)(p + 4) = kind;
    *(int*)(p + 8) = 0;
    *(int*)(p + 0xC) = 0;
    *(int*)(p + 0x18) = 0;
    p[0x4E] = 0;
    *(int*)(p + 0x190) = 0;
    *(int*)(p + 0x1B4) = 0;
    *(int*)(p + 0x1B8) = 0;
    q[0x399] = 0;
    q[0x395] = 0;
    p[0x3F] = 1;
    *(u16*)(q + 0x43A) &= 0xFFFD;
    func_002485E0(q, 0, 0);
    q[0x380] = 0;
    q[0x2721] = 0;
    q[0x382] = 0;
    *(int*)(p + 0x1A8) = 0;
    func_00248680(q, 0);
    p[0x40] = 0;
    q[0x390] = 0;
    q[0x38C] = 0;
    if (kind != 0x15) p[0x43] = 0;
    func_002677B0(p);
    q[0x381] = 0;
    q[0x383] = 0;
    q[0x384] = 0;
    p[0x52] = 0;
    if (*(f32*)(p + 0x78) > 0.0f) {
        if (kind != 7) {
            func_002F1700(*(int*)(q + 0x424));
            *(int*)(p + 0x78) = 0;
        }
    }
}
