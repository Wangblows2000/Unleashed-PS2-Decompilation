#include "common.h"
extern "C" u8 D_00854910[];
extern "C" void TObject_Construct(void* p, s32 a);
extern "C" void func_002FB670(void* p);
extern "C" void func_002FC770(void* p);
extern "C" void func_000D2930(void* p);
extern "C" void func_00345430(void* p);
extern "C" void func_0033F990(void* p, s32 a);
extern "C" char* func_0033F5D0(char* t, s32 a, s32 b) {
    TObject_Construct(t, b);
    *(void**)(t + 0x1C) = D_00854910;
    func_002FB670(t + 0x20);
    func_002FC770(t + 0x38);
    func_000D2930(t + 0x68);
    s32* p0 = (s32*)(t + 0xA8);
    s32* p1 = p0;
    p1[0] = 0;
    p1[1] = 0;
    p1[2] = 0;
    s32* p2 = (s32*)(t + 0xB4);
    s32* p3 = p2;
    p3[0] = 0;
    p3[1] = 0;
    p3[2] = 0;
    func_00345430(t);
    func_0033F990(t, a);
    return t;
}
