#include "common.h"
extern "C" void func_0067EB10(void* d, void* s, int n);
struct V { int pad; int cnt; short* data; };
extern "C" short* func_0022BDF0(V* v, short* first, short* last) {
    if (first == last) return first;
    int n = (v->data + v->cnt) - last;
    if (n) func_0067EB10(first, last, n * 2);
    v->cnt -= last - first;
    return first;
}
