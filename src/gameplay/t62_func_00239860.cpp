#include "common.h"
struct T62Nd239 { void* prev; T62Nd239* next; char data[4]; };
struct T62It239 {
    T62Nd239* p;
    T62It239(T62Nd239* q) : p(q) {}
    bool operator==(const T62It239& o) const { return p == o.p; }
    bool operator!=(const T62It239& o) const { return p != o.p; }
    void* operator*() const { return p->data; }
    T62It239& operator++() { p = p->next; return *this; }
};
struct T62L239 {
    char pad[0xC];
    T62Nd239 hdr4[1];
    T62It239 begin() { return T62It239(*(T62Nd239**)((char*)this + 0x10)); }
    T62It239 end() { return T62It239((T62Nd239*)((char*)this + 0xC)); }
};
class CC_0023A000 {
public:
    s32 a, b;
    CC_0023A000() : a(0), b(0) {}
    CC_0023A000(void* d);
};
extern "C" s32 func_00239FD0(void* d, void* k);
extern "C" CC_0023A000 func_00239860(T62L239* l, void* k) {
    T62It239 it = l->begin();
    T62It239 e = l->end();
    for (; it != e; ++it) {
        if (func_00239FD0(*it, k)) return CC_0023A000(*it);
    }
    return CC_0023A000();
}
