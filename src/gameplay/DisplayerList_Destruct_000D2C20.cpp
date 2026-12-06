#include "common.h"
extern "C" void func_000D6BF0(void*);
class Displayer {
public:
    char pad[0x14];
    Displayer* f14;
    virtual ~Displayer() { if (f14) { f14->v4((int)this); f14 = 0; } }
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int);
    int f1C;
    void operator delete(void* p) { func_000D6BF0(p); }
};
class DisplayerList : public Displayer {
public:
    virtual ~DisplayerList();
};
DisplayerList::~DisplayerList() {
    while (f1C) v4(f1C);
}
