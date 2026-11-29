#include "common.h"
struct It_000FF4B0 {
    void** p;
    It_000FF4B0(void** q) : p(q) {}
    void* operator*() { return *p; }
    It_000FF4B0& operator++() { p++; return *this; }
};
class UnkVirt_000FF4B0 {
public:
    int a;
    int n;
    void** d;
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    It_000FF4B0 begin() { return It_000FF4B0(d); }
    It_000FF4B0 end() { return It_000FF4B0(d + n); }
};
extern "C" void func_000FF4B0(UnkVirt_000FF4B0* o) {
    for (It_000FF4B0 i = o->begin(); i.p < o->end().p; ++i) {
        if (*i) o->v2(*i);
    }
    o->n = 0;
}
