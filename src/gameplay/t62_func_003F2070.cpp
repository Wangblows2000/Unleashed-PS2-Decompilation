#include "common.h"
struct T62It3F2 {
    void* p;
    T62It3F2(void* q) : p(q) {}
    T62It3F2(const T62It3F2& o) : p(o.p) {}
};
class T62L3F2;
extern "C" void func_00109CA0(T62L3F2* l);
extern "C" T62It3F2 func_00109B10(T62L3F2* l, T62It3F2 b, T62It3F2 e);
class T62L3F2 {
public:
    s32 n;
    char node[4];
    void* first;
    T62L3F2() { func_00109CA0(this); }
    ~T62L3F2() { func_00109B10(this, T62It3F2(first), T62It3F2(node)); }
};
extern "C" void* func_00109540(void* s, s32 n);
extern "C" void func_001FD0F0(void* p, T62L3F2* l, s32 n);
extern "C" bool func_003F2070(void* s) {
    T62L3F2 l;
    func_001FD0F0(func_00109540(s, 0), &l, 0);
    if (l.n == 0) return false;
    return true;
}
