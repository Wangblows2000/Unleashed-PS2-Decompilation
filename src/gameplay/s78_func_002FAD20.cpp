#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, int);
struct S { int idx; char pad[0xC]; char data[0x800]; };
extern "C" void func_002FAD20(S* s, int k) {
    if (s->idx == -1) {
        for (int i = 0; i < 0x80; i++) func_000DB420(s->data + i * 16 , k);
        s->idx = 0;
    } else {
        int n = (s->idx + 1) & 0x7F;
        s->idx = n;
        func_000DB420(s->data + n * 16, k);
    }
}
