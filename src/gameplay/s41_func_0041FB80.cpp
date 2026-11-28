#include "common.h"
extern "C" u16 func_0041FC00(void* self);
extern "C" u16 func_0041FC70(void* self);
extern "C" u16 func_0041FCE0(void* self);
extern "C" u16 func_0041FD50(void* self);
extern "C" u16 func_0041FB80(void* self) {
    u16 a = func_0041FC00(self);
    u16 b = func_0041FC70(self);
    u16 c = func_0041FCE0(self);
    u16 d = func_0041FD50(self);
    return a + b + c + d;
}
