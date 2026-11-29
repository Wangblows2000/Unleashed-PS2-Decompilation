#include "common.h"
extern "C" void func_0067EB10(void*, void*, int);
template <class T> inline const T& mn_00159680(const T& a, const T& b) { return (b < a) ? b : a; }
struct B_00159680 { char* buf; int size; int pos; };
extern "C" int func_00159680(void* dst, int sz, int cnt, B_00159680* b) {
    int len = sz * cnt;
    int avail = b->size - b->pos;
    len = mn_00159680(len, avail);
    func_0067EB10(dst, b->buf + b->pos, len);
    b->pos += len;
    return len;
}
