// near miss: 25/34, NORMALIZED with -Cpp_exceptions on; __throw/bad_typeid symbols unverified
#include "common.h"
extern "C" u8 D_0076C580[];
namespace std {
class exception {
public:
    exception() {}
    virtual ~exception();
};
class bad_typeid : public exception {
public:
    bad_typeid() {}
    virtual ~bad_typeid();
};
}
extern "C" void* func_00539B80(void* p, long off) {
    if (!p) throw std::bad_typeid();
    void* t = **(void***)((char*)p + (s32)off);
    if (!t) t = D_0076C580;
    return t;
}
