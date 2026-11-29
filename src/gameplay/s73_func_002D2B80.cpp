#include "common.h"
struct V2B80 { char pad[4]; s32 n; char* data; };
extern "C" void func_002D2C70(char* a, char* b, char* c);
extern "C" void func_002CEE80(char* p, s32 f);
extern "C" char* func_002D2B80(V2B80* t, char* first, char* last) {
    if (first == last) return first;
    char* end = t->data + t->n * 0x50;
    s32 k = (end - last) / 0x50;
    if (k != 0) func_002D2C70(last, end, first);
    char* p = first + k * 0x50;
    goto test;
body:
    func_002CEE80(p, -1);
    p += 0x50;
test:
    if (p < end) goto body;
    t->n = t->n - (last - first) / 0x50;
    return first;
}
