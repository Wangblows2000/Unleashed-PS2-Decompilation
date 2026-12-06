#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" u32* func_0013EAE0(u32* p, u32 oldsz, u32 newsz);
extern "C" u32 func_00136D50();
struct V136F20 {
    char pad[0x10];
    u32* data;
    u32 size;
    u32 alloc;
    void realloc(u32 n) {
        n = (n > 0) ? n : 4;
        data = func_0013EAE0(data, alloc * sizeof(u32), n * sizeof(u32));
        alloc = n;
    }
    void push(const u32& v) {
        if (alloc <= size) realloc(size * 2);
        new (&data[size++]) u32(v);
    }
};
extern "C" u32 func_00136F20(V136F20* self, u32 v) {
    if (v != (u32)-1) {
        self->push(v);
        return v;
    }
    v = func_00136D50();
    self->push(v);
    return v;
}
