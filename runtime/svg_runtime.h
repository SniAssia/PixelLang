#ifndef PIXELLANG_SVG_RUNTIME_H
#define PIXELLANG_SVG_RUNTIME_H
#include <stdint.h>

/* Integer and floating-point arithmetic with explicit error reporting. */
int32_t px_iadd(int32_t a, int32_t b);
int32_t px_isub(int32_t a, int32_t b);
int32_t px_imul(int32_t a, int32_t b);
int32_t px_idiv(int32_t a, int32_t b);
int32_t px_imod(int32_t a, int32_t b);
int32_t px_ineg(int32_t a);
double px_fadd(double a, double b);
double px_fsub(double a, double b);
double px_fmul(double a, double b);
double px_fdiv(double a, double b);
double px_fneg(double a);
uint32_t px_rgb(int32_t red, int32_t green, int32_t blue);

void px_svg_begin(int32_t width, int32_t height);
void px_svg_background(uint32_t color);
void px_svg_circle(int32_t x, int32_t y, int32_t radius, uint32_t color);
void px_svg_rect(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t color);
void px_svg_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color);
void px_svg_rotate(int32_t degrees);
void px_svg_scale(double sx, double sy);
void px_svg_translate(int32_t dx, int32_t dy);
void px_svg_end_group(void);
void px_svg_save(const char *filename);

/* Guards for unbounded loops and recursive function calls. */
void px_tick(void);
void px_call_enter(void);
void px_call_leave(void);
typedef struct { int32_t x,y; } PxPoint;
typedef union { int32_t i; double f; uint32_t c; const char *s; PxPoint p; } PxValue;
typedef struct { int32_t size; PxValue *data; } PxArray;
PxArray px_array(int32_t size,const PxValue *data);
PxValue px_get(PxArray a,int32_t i);
void px_set(PxArray a,int32_t i,PxValue v);
int32_t px_len(PxArray a);
int32_t px_strlen(const char *s);
int px_streq(const char *a,const char *b);
PxPoint px_point(int32_t x,int32_t y);
_Noreturn void px_missing_return(void);
double px_sin(double x); double px_cos(double x); double px_sqrt(double x); double px_pow(double x,double y);
int32_t px_abs(int32_t x); int32_t px_to_int(double x); double px_to_float(double x);
int32_t px_random(int32_t lo,int32_t hi); void px_seed(int32_t seed);
void px_ellipse(int32_t x,int32_t y,int32_t rx,int32_t ry,uint32_t c);
void px_triangle(int32_t x1,int32_t y1,int32_t x2,int32_t y2,int32_t x3,int32_t y3,uint32_t c);
void px_polygon(PxArray a,uint32_t c); void px_polyline(PxArray a,uint32_t c);
void px_path(const char *d,uint32_t c);
void px_bezier(int32_t x1,int32_t y1,int32_t x2,int32_t y2,int32_t x3,int32_t y3,int32_t x4,int32_t y4,uint32_t c);
void px_arc(int32_t x,int32_t y,int32_t r,double start,double end,uint32_t c);
void px_text(const char *s,int32_t x,int32_t y,int32_t size,uint32_t c);
void px_image(const char *data,int32_t x,int32_t y,int32_t w,int32_t h);
void px_opacity(double n); void px_stroke(uint32_t c,double w); void px_shadow(double x,double y,double blur,uint32_t c);
void px_gradient(uint32_t a,uint32_t b,double angle);
void px_move(double x1,double y1,double x2,double y2,double seconds); void px_spin(double start,double end,double seconds);
#endif
