#include "common.h"
struct Val_005042D0 {
    void* data;
    s32 key;
    s32 refs;
};
struct Node_005042D0 {
    Node_005042D0* left;
    Node_005042D0* right;
    Node_005042D0* parent;
    Val_005042D0 val;
};
struct It_005042D0 {
    Node_005042D0* n;
    It_005042D0(Node_005042D0* p) : n(p) {}
    It_005042D0(const It_005042D0& o) : n(o.n) {}
    Val_005042D0* operator->() const { return &n->val; }
    bool operator==(const It_005042D0& o) const { return n == o.n; }
};
extern "C" u8 D_0089B420[];
extern "C" void func_000D6700(void* p);
extern "C" It_005042D0 func_005043C0(s32 key);
extern "C" It_005042D0 func_00504800(void* map, It_005042D0 it);
extern "C" s32 func_005042D0(s32 key) {
    It_005042D0 it(0);
    it = func_005043C0(key);
    if (it == It_005042D0((Node_005042D0*)(D_0089B420 + 4))) {
        return 0;
    }
    if (--it->refs != 0) {
        return 0;
    }
    if (it->data) {
        func_000D6700(it->data);
        it->data = 0;
    }
    func_00504800(D_0089B420, it);
    return 1;
}
