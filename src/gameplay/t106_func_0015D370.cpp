#include "common.h"
extern "C" char D_007ACF48[];
extern "C" char D_007ACF50[];
extern "C" char D_007ACF70[];
extern "C" char D_007ACF90[];
extern "C" char* func_00681700(const char*, s32);
extern "C" s32 func_0067DA98(s32);
extern "C" s32 func_0067B588(const char*);
extern "C" s32 func_0011AB80(void*, const char*);
extern "C" void* func_0067EB10(void*, const void*, u32);
extern "C" s32 func_0015D370(void* ctx, char* out, const char* fmt, s32 pos, s32* val) {
    char buf[4];
    s32 n = 0;
    s32 start;
    start = pos;
    out[0] = '%';
    while (func_00681700(D_007ACF48, fmt[pos])) pos++;
    while (func_0067DA98(fmt[pos])) {
        buf[n] = fmt[pos];
        n++;
        pos++;
        if (n >= 3) return func_0011AB80(ctx, D_007ACF50);
    }
    buf[n] = 0;
    if (n > 0) *val = func_0067B588(buf);
    else *val = 0;
    if (fmt[pos] == '.') {
        pos++;
        n = 0;
        while (func_0067DA98(fmt[pos])) {
            buf[n] = fmt[pos];
            n++;
            pos++;
            if (n >= 3) return func_0011AB80(ctx, D_007ACF70);
        }
        buf[n] = 0;
        if (n > 0) *val += func_0067B588(buf);
    }
    s32 len = pos - start;
    if (len > 0x14) return func_0011AB80(ctx, D_007ACF90);
    func_0067EB10(out + 1, fmt + start, len + 1);
    out[len + 2] = 0;
    return pos;
}
