// Family template: constructor-like init from a C string: zero three words, len = func_@A0@(s) (strlen-like),
// func_@A1@(this, len) (reserve-like), then func_@A2@(this, 0, 0, s, s + len, tag) with an uninitialised empty
// tag object passed by value; returns this. Looks like an MSL basic_string(const char*) constructor in an
// overlay copy (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10STRTAG
#define DEF_W10STRTAG
struct W10Tag {};
#endif
extern "C" u32 func_@A0@(const char* s);
extern "C" void func_@A1@(void* self, u32 n);
extern "C" void func_@A2@(void* self, u32 pos, u32 n, const char* a, const char* b, W10Tag t);
extern "C" u32* func_@SELF@(u32* self, const char* s) {
    for (u32 i = 0; i < 3; i++) {
        self[i] = 0;
    }
    u32 len = func_@A0@(s);
    func_@A1@(self, len);
    W10Tag t;
    func_@A2@(self, 0, 0, s, s + len, t);
    return self;
}
