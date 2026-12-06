#include "common.h"
struct S_00158A00 { int f0; int size; int f8; int pos; char* data; };
extern "C" void func_0067EB10(void*, const void*, int);
extern "C" int SQBlob_vfunc00(S_00158A00* s, void* dst, int n) {
    int len = n;
    if (s->size < s->pos + n) {
        len = s->size - s->pos;
        if (len <= 0) goto fail;
    }
    func_0067EB10(dst, s->data + s->pos, len);
    s->pos += len;
    return len;
fail:
    return 0;
}
/* SQBlob_vfunc00 was func_00158A00 (address 0x00158A00); evidence: analysis/naming/names.csv */
