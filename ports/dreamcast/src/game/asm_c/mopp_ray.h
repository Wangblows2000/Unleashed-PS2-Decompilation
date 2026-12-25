/* the walk of a ray through a bounding tree (mopp_ray_0062F5E0.cpp), as its starter hands it over (tree_query_00630DD0.cpp) */
#ifndef MOPP_RAY_H
#define MOPP_RAY_H
#include "hk_vu.h"
struct mopp_line { f32 a[3], b[3]; u32 chunk; };          /* ray in the scale of the code being read; code chunk */
struct mopp_scale { f32 off[3], f; u32 prim; };           /* offset and factor of that scale, number of the first primitive */
extern "C" u32 mopp_ray(u32 query, const mopp_scale *s, u32 code, mopp_line *r);   /* changes the ray */
#endif
