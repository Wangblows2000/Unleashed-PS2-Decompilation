#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_002FBAE0(void*, int);
extern "C" void func_002FD7F0(void*, int);
extern "C" void func_0017D150(void*, int);
struct S { char a[0xC]; char b[0xC]; char c[0xC]; char d[0xC]; char e[0xC]; };
extern "C" void func_002FD780(S* s) {
    if (s) {
        func_000D2760(s->e, -1);
        func_002FBAE0(s->d, -1);
        func_002FD7F0(s->c, -1);
        func_002FBAE0(s->b, -1);
        func_0017D150(s, -1);
        func_000D6BF0(s);
    }
}
