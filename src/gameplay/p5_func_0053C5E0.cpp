#include "common.h"
extern "C" volatile char D_0076C590[];
struct Buf_0053C5E0;
extern "C" void func_005483E0(Buf_0053C5E0* b, s32 n, s32 x);
struct Buf_0053C5E0 {
    char* data;
    s32 size;
    unsigned cap : 30;
    unsigned flags : 2;
    void resize(s32 need) {
        fill(need, D_0076C590[0]);
    }
    void fill(s32 need, const volatile char& ch) {
        s32 n = size;
        if (n < need) {
            s32 c = cap;
            if (c < need) {
                s32 nc = c * 2;
                func_005483E0(this, (need < nc) ? nc : need, 1);
            }
            if (n < need) {
                do {
                    data[n] = ch;
                    n++;
                } while (n < need);
            }
        }
        size = need;
    }
};
struct Stream_0053C5E0 {
    char pad[8];
    Buf_0053C5E0* buf;
    s32 pos;
};
extern "C" s32 func_0053C5E0(Stream_0053C5E0* s, s32 off, s32 whence) {
    s32 pos = s->pos;
    switch (whence) {
    case 0:
        pos = off;
        break;
    case 1:
        pos += off;
        break;
    case 2:
        pos = s->buf->size - off;
        break;
    }
    if (pos >= 0) {
        if (*(volatile s32*)&s->buf->size < pos) {
            s->buf->resize(pos + 1);
            s->buf->size = pos;
        }
        s->pos = pos;
        return 0;
    }
    return 1;
}
