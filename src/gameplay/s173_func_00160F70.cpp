#include "common.h"
struct Str_00160F70 { u8 isLong : 1; u8 shortLen : 7; char shortBuf[3]; u32 longLen; char* longPtr; };
extern "C" int func_00160F70(const Str_00160F70* str, const char* s, u32 pos, u32 n) {
    const char* d;
    u32 len;
    if (!(*(const u32*)str & 1)) { d = (const char*)str + 1; len = str->shortLen; }
    else { d = str->longPtr; len = str->longLen; }
    if (!(len < n)) {
        u32 m = len - n;
        if (m < pos) pos = m;
        const char* e = s + n;
        const char* p = d + pos;
        for (;;) {
            const char* b = p;
            const char* a = s;
            for (; a < e; a++, b++) {
                if (*a != *b) goto mis;
            }
            return p - d;
        mis:
            if (!(d < p)) break;
            p--;
        }
    }
    return -1;
}
