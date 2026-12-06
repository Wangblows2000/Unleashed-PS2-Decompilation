#include "common.h"
struct Rec {
    void* key;
    void* ptr;
    s32 size;
    s32 cnt;
    char pad[0x10];
};
struct Node {
    char pad[8];
    Rec r;
};
struct It {
    Node* n;
    It(Node* p) : n(p) {}
    It(const It& o) : n(o.n) {}
    bool operator!=(const It& o) const { return n != o.n; }
    Rec* operator->() const { return &n->r; }
};
struct Map {
    s32 m0;
    Node hdr;
    It end() { return It(&hdr); }
};
extern "C" Map D_0089B420;
extern "C" It func_00504370(void* key);
extern "C" s32 func_00504410(Rec*, void*);
extern "C" void func_00504460(Rec*, void*);
extern "C" void* Heap_Alloc(s32, s32, s32, s32);
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" void func_006584E0(s32);
extern "C" It func_00504870(Map* m, It hint, const Rec& v);
extern "C" void* func_005041B0(void* key, s32 size, void* name) {
    It it(0);
    It q = func_00504370(key);
    it = q;
    if (q != D_0089B420.end()) {
        if (name == 0 || func_00504410(&it.n->r, name) == 1) {
            it->cnt++;
            return it->ptr;
        }
    }
    Rec r;
    r.key = key;
    r.ptr = 0;
    r.size = size;
    r.cnt = 1;
    r.ptr = Heap_Alloc(size, 0, 0, 0);
    func_00504460(&r, name);
    if (r.ptr) {
        func_0067EB10(r.ptr, r.key, r.size);
        func_006584E0(0);
        func_00504870(&D_0089B420, D_0089B420.end(), r);
    }
    return r.ptr;
}
