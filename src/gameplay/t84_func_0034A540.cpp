#include "common.h"
struct E { s32 a, b, c; f32 d; s32 e; };
inline void destroy(E* e) { e->~E(); }
struct Vec {
    s32 cap;
    u32 size;
    E* p;
    E*& data() { return p; }
    E* end() { return data() + size; }
    void pop() { destroy(data() + --size); }
};
extern "C" E* func_0034A540(Vec* v, E* pos) {
    E* last = v->end();
    s32 n = (last - pos) - 1;
    if (n != 0) {
        E* d = pos;
        for (E* s = pos + 1; s < last; s++, d++) *d = *s;
    }
    v->pop();
    return pos;
}
