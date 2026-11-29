#include "common.h"
extern "C" void func_003D99D0(void*);
extern "C" void func_003D9C40(void*);
extern "C" void func_002676B0(void*, int, void*);
extern "C" void func_002AF2C0(void*, f32);
extern "C" void func_002AF310(void*);
extern "C" void func_002676A0(void*, int);
extern "C" void func_0025FAD0(void*, f32);
extern "C" void func_0024BF30(void*, int, int);
extern "C" void func_003ED9C0(void*);
extern "C" void func_003EDCE0(void*);
extern "C" void func_0024ECA0(char* p) {
    p[0x396] = 0; p[0x397] = 0; p[0x39E] = 0; p[0xAA5] = 0;
    *(f32*)(p + 0x404) = 10.0f;
    func_003D99D0(p + 0x2700);
    func_003D9C40(p + 0x2710);
    func_002676B0(p + 0xA50, 0, p);
    func_002AF2C0(p + 0x1BA0, 0.0f);
    char* q = p + 0x1CA0;
    func_002AF2C0(q, 0.0f);
    func_002AF310(p + 0x1BA0);
    func_002AF310(q);
    p[0x37F] = 0;
    func_002676A0(p + 0xA50, 0);
    *(int*)(p + 0x3A4) = 0;
    func_0025FAD0(p + 0x860, 0.0f);
    func_0024BF30(p, 0, 1);
    func_003ED9C0(p + 0x3500);
    p[0x3A0] = 0;
    func_003EDCE0(p + 0x3520);
}
