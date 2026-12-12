#ifndef PX_BUILTINS_H
#define PX_BUILTINS_H
#include "ast.h"
#include <string.h>
struct Builtin { const char *name, *cname; Type result; int group, count; Type args[10]; };
#define I TYPE_INT
#define F TYPE_FLOAT
#define N TYPE_NUMERIC
#define C TYPE_COLOR
#define S TYPE_STRING
#define V TYPE_VOID
#define A TYPE_INT_ARRAY
#define P TYPE_POINT
#define B(name,ret,...) {#name,"px_" #name,ret,0,sizeof((Type[]){__VA_ARGS__})/sizeof(Type),{__VA_ARGS__}}
#define G(name,...) {#name,"px_" #name,V,1,sizeof((Type[]){__VA_ARGS__})/sizeof(Type),{__VA_ARGS__}}
static const Builtin px_builtins[]={
 {"circle","px_svg_circle",V,0,4,{I,I,I,C}}, {"rect","px_svg_rect",V,0,5,{I,I,I,I,C}}, {"line","px_svg_line",V,0,5,{I,I,I,I,C}},
 B(ellipse,V,I,I,I,I,C),B(triangle,V,I,I,I,I,I,I,C),B(polygon,V,A,C),B(polyline,V,A,C),B(path,V,S,C),B(bezier,V,I,I,I,I,I,I,I,I,C),B(arc,V,I,I,I,N,N,C),B(text,V,S,I,I,I,C),B(image,V,S,I,I,I,I),
 B(sin,F,N),B(cos,F,N),B(sqrt,F,N),B(pow,F,N,N),B(abs,I,I),B(to_int,I,N),B(to_float,F,N),B(random,I,I,I),B(seed,V,I),B(point,P,I,I),
 G(opacity,N),G(stroke,C,N),G(shadow,N,N,N,C),G(gradient,C,C,N),G(move,N,N,N,N,N),G(spin,N,N,N),
 {"rotate","px_svg_rotate",V,1,1,{I}},{"translate","px_svg_translate",V,1,2,{I,I}},{"scale","px_svg_scale",V,1,2,{N,N}},
};
static inline const Builtin *builtin_find(const char *name){for(unsigned i=0;i<sizeof(px_builtins)/sizeof(*px_builtins);i++)if(!strcmp(name,px_builtins[i].name))return &px_builtins[i];return 0;}
static inline Type array_type(Type t){switch(t){case TYPE_INT:return TYPE_INT_ARRAY;case TYPE_FLOAT:return TYPE_FLOAT_ARRAY;case TYPE_COLOR:return TYPE_COLOR_ARRAY;case TYPE_BOOL:return TYPE_BOOL_ARRAY;case TYPE_STRING:return TYPE_STRING_ARRAY;case TYPE_POINT:return TYPE_POINT_ARRAY;default:return TYPE_INVALID;}}
static inline Type element_type(Type t){switch(t){case TYPE_INT_ARRAY:return TYPE_INT;case TYPE_FLOAT_ARRAY:return TYPE_FLOAT;case TYPE_COLOR_ARRAY:return TYPE_COLOR;case TYPE_BOOL_ARRAY:return TYPE_BOOL;case TYPE_STRING_ARRAY:return TYPE_STRING;case TYPE_POINT_ARRAY:return TYPE_POINT;default:return TYPE_INVALID;}}
#undef B
#undef G
#undef I
#undef F
#undef N
#undef C
#undef S
#undef V
#undef A
#undef P
#endif
