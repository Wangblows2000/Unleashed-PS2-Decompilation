// Family template: std::allocator<T>::deallocate(pointer p, size_type n) { ::operator delete(p); } (MSL). MW
// compiles the single call in tail position as `j __dl__FPv` with $a0 = p (a tail call; this leaf shape is the
// only one seen so far). The allocator object ($a0) and n ($a2) are unused. Callers: tree/list node erase code
// (e.g. 0x000FC2A0 calls 0x000FC620 with (alloc, node, 1)).
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
struct UnkAllocator {
    u8 unk0;
};
extern "C" void func_@SELF@(UnkAllocator* self, void* p, u32 n) {
    ::operator delete(p);
}
