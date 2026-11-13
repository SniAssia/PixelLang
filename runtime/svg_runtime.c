#include "svg_runtime.h"
#include <math.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define SVG_LIMIT (64u * 1024u * 1024u)
#define MAX_LOOP_TICKS 2000000u
#define MAX_CALL_DEPTH 512u

static struct {
    char *data;
    size_t len, cap;
    int started, depth;
} state = {0};
static unsigned long long ticks = 0;
static unsigned int calls = 0;

static void fatal(const char *message) {
    fprintf(stderr, "PixelLang runtime error: %s\n", message);
    free(state.data);
    exit(EXIT_FAILURE);
}

static void ensure(size_t extra) {
    if (extra >= SVG_LIMIT || state.len > SVG_LIMIT - extra - 1u)
        fatal("SVG output exceeds the 64 MiB safety limit");
    size_t wanted = state.len + extra + 1u;
    if (wanted <= state.cap) return;
    size_t cap = state.cap ? state.cap : 1024u;
    while (cap < wanted) {
        if (cap >= SVG_LIMIT) fatal("SVG output too large");
        cap *= 2u;
        if (cap > SVG_LIMIT) cap = SVG_LIMIT;
    }
    char *grown = (char *)realloc(state.data, cap);
    if (!grown) fatal("out of memory building SVG");
    state.data = grown;
    state.cap = cap;
}

static void append(const char *format, ...) {
    if (!state.started) fatal("canvas() must run before drawing");
    va_list ap;
    va_start(ap, format);
    va_list cp;
    va_copy(cp, ap);
    int n = vsnprintf(NULL, 0, format, cp);
    va_end(cp);
    if (n < 0) { va_end(ap); fatal("SVG formatting failed"); }
    ensure((size_t)n);
    (void)vsnprintf(state.data + state.len, state.cap - state.len, format, ap);
    va_end(ap);
    state.len += (size_t)n;
}

static int32_t check_integer(int64_t value) {
    if (value > INT32_MAX || value < INT32_MIN) fatal("signed 32-bit integer overflow");
    return (int32_t)value;
}

int32_t px_iadd(int32_t a, int32_t b) { return check_integer((int64_t)a + b); }
int32_t px_isub(int32_t a, int32_t b) { return check_integer((int64_t)a - b); }
int32_t px_imul(int32_t a, int32_t b) { return check_integer((int64_t)a * b); }
int32_t px_idiv(int32_t a, int32_t b) {
    if (b == 0) fatal("division by zero");
    return check_integer((int64_t)a / b);
}
int32_t px_imod(int32_t a, int32_t b) {
    if (b == 0) fatal("remainder by zero");
    return check_integer((int64_t)a % b);
}
int32_t px_ineg(int32_t a) { return check_integer(-(int64_t)a); }
static double px_checked_finite(double value) {
    if (!isfinite(value)) fatal("non-finite floating-point result");
    return value;
}
double px_fadd(double a, double b) { return px_checked_finite(a + b); }
double px_fsub(double a, double b) { return px_checked_finite(a - b); }
double px_fmul(double a, double b) { return px_checked_finite(a * b); }
double px_fdiv(double a, double b) {
    if (b == 0.0) fatal("division by zero");
    return px_checked_finite(a / b);
}
double px_fneg(double a) { return px_checked_finite(-a); }

uint32_t px_rgb(int32_t red, int32_t green, int32_t blue) {
    if (red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255)
        fatal("rgb channel must be in [0, 255]");
    return (uint32_t)((red << 16) | (green << 8) | blue);
}

void px_svg_begin(int32_t width, int32_t height) {
    if (state.started) fatal("canvas() called more than once");
    if (width <= 0 || height <= 0) fatal("canvas dimensions must be positive");
    state.started = 1;
    append("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n", width, height, width, height);
}
void px_svg_background(uint32_t color) {
    append("  <rect x=\"0\" y=\"0\" width=\"100%%\" height=\"100%%\" fill=\"#%06X\"/>\n", color);
}
void px_svg_circle(int32_t x, int32_t y, int32_t radius, uint32_t color) {
    if (radius <= 0) fatal("circle radius must be positive");
    append("  <circle cx=\"%d\" cy=\"%d\" r=\"%d\" fill=\"#%06X\"/>\n", x, y, radius, color);
}
void px_svg_rect(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t color) {
    if (width <= 0 || height <= 0) fatal("rectangle width and height must be positive");
    append("  <rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"#%06X\"/>\n",
           x, y, width, height, color);
}
void px_svg_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color) {
    append("  <line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#%06X\"/>\n",
           x1, y1, x2, y2, color);
}
void px_svg_rotate(int32_t degrees) {
    append("  <g transform=\"rotate(%d)\">\n", degrees);
    state.depth++;
}
void px_svg_scale(double sx, double sy) {
    if (!isfinite(sx) || !isfinite(sy) || sx <= 0.0 || sy <= 0.0)
        fatal("scale factors must be finite and positive");
    append("  <g transform=\"scale(%.12g %.12g)\">\n", sx, sy);
    state.depth++;
}
void px_svg_translate(int32_t dx, int32_t dy) {
    append("  <g transform=\"translate(%d %d)\">\n", dx, dy);
    state.depth++;
}
void px_svg_end_group(void) {
    if (state.depth <= 0) fatal("unbalanced transformation groups");
    append("  </g>\n");
    state.depth--;
}
void px_svg_save(const char *filename) {
    if (!filename || !filename[0]) fatal("output path must not be empty");
    if (!state.started) fatal("missing canvas");
    if (state.depth != 0) fatal("unbalanced transformation groups at save");
    append("</svg>\n");
    FILE *f = fopen(filename, "wb");
    if (!f) fatal("cannot open SVG output path");
    bool ok = fwrite(state.data, 1, state.len, f) == state.len;
    if (fclose(f) != 0) ok = false;
    if (!ok) fatal("cannot write or close SVG output file");
    free(state.data);
    memset(&state, 0, sizeof(state));
}
void px_tick(void) {
    if (++ticks > MAX_LOOP_TICKS) fatal("loop iteration limit exceeded (2,000,000)");
}
void px_call_enter(void) {
    if (++calls > MAX_CALL_DEPTH) fatal("function recursion limit exceeded (512)");
}
void px_call_leave(void) {
    if (calls == 0) fatal("function call stack underflow");
    calls--;
}
