#include "common.h"
extern "C" bool func_004F9040(char* s) {
    bool ok = true;
    char* p = s + 0x34;
    if (*(u16*)(s + 0x3A) == 0) ok = false;
    if (p + 0xC0 == 0) ok = false;
    if (p + 0x104 == 0) ok = false;
    if (p + 0x144 == 0) ok = false;
    if (p + 0x184 == 0) ok = false;
    char* q = s + 0x3F8;
    if (q == 0) ok = false;
    if (*(s32*)(q + 0x40) == 0) ok = false;
    if (*(s32*)(q + 0x44) == 0) ok = false;
    char* r = s + 0x4D0;
    if (r == 0) ok = false;
    if (*(s32*)(r + 0x20) == 0) ok = false;
    if (*(s32*)(r + 0x24) == 0) ok = false;
    return ok;
}
