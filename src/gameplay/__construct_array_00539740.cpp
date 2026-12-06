#include "common.h"

typedef void (*ConstructorDestructor)(void*, short);

class __partial_array_destructor {
private:
    void* p;
    unsigned int size;
    unsigned int n;
    ConstructorDestructor dtor;
public:
    unsigned int i;
    __partial_array_destructor(void* array, unsigned int elementsize, unsigned int nelements, ConstructorDestructor destructor)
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

extern "C" void __construct_array(void* block, ConstructorDestructor ctor, ConstructorDestructor dtor, unsigned int size, unsigned int n)
{
    __partial_array_destructor pad(block, size, n, dtor);
    char* p;
    for (pad.i = 0, p = (char*)block; pad.i < n; pad.i++, p += size) ctor(p, 1);
}
/* __construct_array was func_00539740 (address 0x00539740); evidence: analysis/naming/names.csv */
