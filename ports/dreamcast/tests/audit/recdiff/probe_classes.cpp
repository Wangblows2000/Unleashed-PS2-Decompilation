// Record-layout rule probe (tests/audit/recdiff/run.py, docs/ABI_AUDIT.md section 14): one record per layout class,
// compiled by mwccps2 (original text) and by GCC after the gamelink rewrites (mwabi, W64, long64, mode(TI), tailpad).
#include "common.h"
// bit-field allocation order and straddling
struct BF1 { unsigned a : 3; unsigned b : 5; unsigned c : 24; };
struct BF2 { unsigned a : 30; unsigned b : 4; };
struct BF3 { char c; unsigned a : 12; };
struct BF4 { char c; unsigned a : 20; unsigned b : 20; };
struct BF5 { short s; unsigned a : 20; };
struct BF6 { unsigned short a : 9; unsigned short b : 9; };
struct BF7 { u64 a : 40; u64 b : 30; };
struct BF8 { int a : 4; char b; };
struct BF9 { unsigned char a : 4; unsigned char b : 4; unsigned char c : 4; };
struct BF10 { bool f : 1; int x : 3; };
enum EB { EB0, EB1 };
struct BF11 { EB e : 2; int y : 6; };
struct BF12 { s64 a : 4; int b; };
struct BF13 { char c; u64 a : 60; };
// enum underlying size
enum E1 { A1 };
enum E2 { A2 = 0x7FFFFFFF };
struct SE { char c; E1 e; char d; E2 e2; };
// empty bases
struct Emp {};
struct Emp2 {};
struct DE : Emp { int x; };
struct DE2 : Emp, Emp2 { int x; };
struct DE3 : Emp { Emp e; int x; };
struct DE4 : Emp { char c; };
// multiple bases, non-POD bases with tail padding
struct MA { int a; char c; MA(); };
struct MB { short b; MB(); };
struct MD : MA, MB { char d; };
struct MC { char c; MC(); };
struct ME : MA, MC { char d; };
// polymorphic (mwabi __mwvp), derived polymorphic
struct V1 { int a; virtual void f(); };
struct V2 : V1 { char c; virtual void g(); };
struct V3 { s64 x; virtual void h(); int y; };
struct V4 : V3 { char z; };
// 64-bit / 128-bit members
struct W1 { char c; s64 x; };
struct W2 { char c; f64 d; };
struct W3 { int a; long l; int b; };
struct W4 { char c; double d; };
struct W5 { char c; long long q; };
typedef int q128 __attribute__((mode(TI)));
struct Q1 { char c; q128 q; };
struct Q2 { int a; Q1 inner; };
// pack / packed
#pragma pack(push, 1)
struct PK1 { char c; int i; short s; };
#pragma pack(pop)
struct PK2 { char c; int i; } __attribute__((packed));
struct PK3 { char c; PK2 p; int j; };
// zero-length arrays (GCC extension used by decomp padding structs)
struct ZL { char x[0]; };
struct ZT { int n; char d[0]; };
struct ZM { ZL z; int k; };
