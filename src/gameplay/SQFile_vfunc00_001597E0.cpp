#include "common.h"
extern "C" void func_0067EB10(void*, void*, int);
template <class T> inline const T& mn_001597E0(const T& a, const T& b) { return (b < a) ? b : a; }
struct B_001597E0 { char* buf; int size; int pos; };
struct S_001597E0 { char pad[4]; B_001597E0* b; };
extern "C" int SQFile_vfunc00(S_001597E0* self, void* dst, int n) {
    B_001597E0* b = self->b;
    int len = n;
    int avail = b->size - b->pos;
    len = mn_001597E0(len, avail);
    func_0067EB10(dst, b->buf + b->pos, len);
    b->pos += len;
    return len;
}
/* SQFile_vfunc00 was func_001597E0 (address 0x001597E0); evidence: analysis/naming/names.csv */
