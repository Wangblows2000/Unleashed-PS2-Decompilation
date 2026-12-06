#include "common.h"

typedef void* (*ConstructorDestructor)(void*, int);

class __partial_array_destructor {
private:
    void* p;
    u32 size;
    u32 n;
    ConstructorDestructor dtor;
public:
    u32 i;
    __partial_array_destructor(void* array, u32 elementsize, u32 nelements, ConstructorDestructor destructor)
    {
        p = array; size = elementsize; n = nelements; dtor = destructor; i = n;
    }
    ~__partial_array_destructor()
    {
        char* ptr;
        if (i < n && dtor) {
            for (ptr = (char*)p + size * i; i > 0; i--) {
                ptr -= size;
                dtor(ptr, -1);
            }
        }
    }
};

extern "C" void* func_00539830(void* block, ConstructorDestructor ctor, ConstructorDestructor dtor, u32 size, u32 n)
{
    char* ptr;

    if ((ptr = (char*)block) != 0) {
        u32* p = (u32*)ptr;
        p[0] = size;
        p[1] = n;
        p[2] = (u32)dtor;
        ptr += 0x10;
        if (ctor) {
            __partial_array_destructor pad(ptr, size, n, dtor);
            char* q;
            for (pad.i = 0, q = ptr; pad.i < n; pad.i++, q += size)
                ctor(q, 1);
        }
    }
    return ptr;
}
