#include "common.h"
struct It_00100BC0 {
    void** p;
    It_00100BC0(void** q) : p(q) {}
    void* operator*() { return *p; }
    It_00100BC0& operator++() { p++; return *this; }
};
class UnkVirt_00100BC0 {
public:
    int a;
    int n;
    void** d;
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    It_00100BC0 begin() { return It_00100BC0(d); }
    It_00100BC0 end() { return It_00100BC0(d + n); }
};
extern "C" void func_00100BC0(UnkVirt_00100BC0* o) {
    for (It_00100BC0 i = o->begin(); i.p < o->end().p; ++i) {
        if (*i) o->v2(*i);
    }
    o->n = 0;
}
