// call, forward result if nonzero
// Names unknown.
#include "common.h"
extern "C" void* func_002AFD00(void* a, int b);
extern "C" void* func_002B0660(void* r, int c, int d, int e);
extern "C" void* func_002AFA80(void* a, int b, int c, int d, int e) {
    void* r = func_002AFD00(a, b);
    if (r) return func_002B0660(r, c, d, e);
    return 0;
}
