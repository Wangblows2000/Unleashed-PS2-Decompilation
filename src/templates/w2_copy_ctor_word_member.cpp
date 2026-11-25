// Family template: a copy constructor of {one word, member object at +4} returning this: copies the word, then
// copy-constructs the member through its out-of-line copy constructor @A0@ (e.g. pair<const K, V>(const pair&)).
// Owners unknown; the member's constructor is declared with its address-based name.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* self, const void* o);
struct UnkWordMember {
    u32 first;
    u32 second;
};
extern "C" UnkWordMember* func_@SELF@(UnkWordMember* self, const UnkWordMember& o) {
    self->first = o.first;
    func_@A0@(&self->second, &o.second);
    return self;
}
