#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void* func_0013EAE0(void*, u32, u32);
template <class T> struct Vec00138130 {
    T* _vals;
    u32 _size;
    u32 _allocated;
    u32 size() const { return _size; }
    void _realloc(u32 newsize) {
        newsize = (newsize > 0) ? newsize : 4;
        _vals = (T*)func_0013EAE0(_vals, _allocated * sizeof(T), newsize * sizeof(T));
        _allocated = newsize;
    }
    T& push_back(const T& val) {
        if (_allocated <= _size) _realloc(_size * 2);
        return *(new ((void*)&_vals[_size++]) T(val));
    }
};
struct LineInfo00138130 {
    s32 _line;
    s32 _op;
};
struct Instr00138130 {
    s32 _arg1;
    u8 op, _arg0, _arg2, _arg3;
    Instr00138130(u8 o, s32 a0 = 0, s32 a1 = 0, s32 a2 = 0, s32 a3 = 0) {
        op = o; _arg0 = (u8)a0; _arg1 = a1; _arg2 = (u8)a2; _arg3 = (u8)a3;
    }
};
struct FS00138130;
extern "C" void func_00138220(FS00138130*, Instr00138130*);
struct FS00138130 {
    char pad0[0x60];
    Vec00138130<Instr00138130> _instructions;
    char pad6C[0x9C - 0x6C];
    Vec00138130<LineInfo00138130> _lineinfos;
    char padA8[0xC4 - 0xA8];
    s32 _lastline;
    s32 GetCurrentPos() { return _instructions.size() - 1; }
};
extern "C" void func_00138130(FS00138130* fs, s32 line, bool lineop, bool force) {
    if (fs->_lastline != line || force) {
        LineInfo00138130 li;
        li._line = line;
        li._op = fs->GetCurrentPos() + 1;
        if (lineop) {
            Instr00138130 i(0, 0, line);
            func_00138220(fs, &i);
        }
        fs->_lineinfos.push_back(li);
        fs->_lastline = line;
    }
}
