#include "common.h"
struct T62It40A {
    void* p;
    T62It40A(void* q) : p(q) {}
    T62It40A(const T62It40A& o) : p(o.p) {}
};
class T62L40A;
extern "C" void func_00109CA0(T62L40A* l);
extern "C" T62It40A func_00109B10(T62L40A* l, T62It40A b, T62It40A e);
class T62L40A {
public:
    s32 n;
    char node[4];
    void* first;
    T62L40A() { func_00109CA0(this); }
    ~T62L40A() { func_00109B10(this, T62It40A(first), T62It40A(node)); }
};
extern "C" void* func_00109540(void* s, s32 n);
extern "C" void func_001FD0F0(void* p, T62L40A* l, s32 n);
extern "C" bool func_0040A620(void* s) {
    T62L40A l;
    func_001FD0F0(func_00109540(s, 0), &l, 0);
    if (l.n == 0) return false;
    return true;
}
