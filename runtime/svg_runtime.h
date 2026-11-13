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
#endif
