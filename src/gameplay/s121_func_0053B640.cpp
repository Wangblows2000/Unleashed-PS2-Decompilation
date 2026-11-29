#include "common.h"
typedef int V __attribute__((mode(TI)));
extern "C" char* func_0053A0D0(char* p, void* out);
struct S121Obj53B640 {
    char p0[0x14];
    s32 w14;
    s32 w18;
    char p1[0x1E4];
    V q200;
    char p2[0x8];
    s32 w218;
};
struct S121Src53B640 { char p0[4]; s8* p; };
extern "C" void func_0053B640(char* self, S121Src53B640* src) {
    s8* p = src->p;
    s32 s0 = *p & 0x40;
    *(s32*)(self + 0x230) = *p & 0x20;
    *(s32*)(self + 0x22C) = *p & 0x10;
    *(s32*)(self + 0x228) = *p & 0xF;
    char* r = func_0053A0D0((char*)(p + 1), self + 0x220);
    r = func_0053A0D0(r, self + 0x224);
    if (*(s32*)(self + 0x230)) *(s32*)(self + 0x18) = (s32)*(V*)(self + 0x200);
    else *(s32*)(self + 0x18) = *(s32*)(self + 0x14);
    if (s0) func_0053A0D0(r, self + 0x234);
    else *(s32*)(self + 0x234) = 0;
}
