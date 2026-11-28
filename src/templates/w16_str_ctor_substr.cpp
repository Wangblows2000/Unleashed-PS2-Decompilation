// Family template: string substring constructor string(const string& s, pos, n, const alloc& a) of an out-of-line
// basic_string instantiation: func_@A0@(this, &a) (allocator/base init), func_@A1@(this) (empty init),
// reserve func_@A2@(this, pos > s.size() ? 0 : *min(&n, &(s.size() - pos))) with size func_@A3@ and min
// func_@A4@ out of line, then replace func_@A5@(this, 0, 0, s, pos, n). Returns this. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16SsStr {
    u32 w[3];
};
extern "C" void func_@A0@(W16SsStr* self, const void* a);
extern "C" void func_@A1@(W16SsStr* self);
extern "C" void func_@A2@(W16SsStr* self, u32 n);
extern "C" u32 func_@A3@(const W16SsStr* self);
extern "C" const u32* func_@A4@(const u32* a, const u32* b);
extern "C" void func_@A5@(W16SsStr* self, u32 pos, u32 n1, const W16SsStr* s, u32 pos2, u32 n2);
extern "C" W16SsStr* func_@SELF@(W16SsStr* self, const W16SsStr* s, u32 pos, u32 n, const void* a) {
    func_@A0@(self, a);
    func_@A1@(self);
    u32 sz = func_@A3@(s);
    u32 rem;
    func_@A2@(self, pos <= sz ? (rem = sz - pos, *func_@A4@(&n, &rem)) : 0);
    func_@A5@(self, 0, 0, s, pos, n);
    return self;
}
