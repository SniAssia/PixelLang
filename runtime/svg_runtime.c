#include "svg_runtime.h"
#include <math.h>
#include <ctype.h>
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
static void fatal(const char *message);
static unsigned int unique_id=0;
static unsigned gradient_ids[2049];
static unsigned stroke_active[2049];
static uint32_t stroke_colors[2049];
static double stroke_widths[2049];
static void group_push(void){if(state.depth>=2048)fatal("drawing group depth exceeded");int d=state.depth;gradient_ids[d+1]=gradient_ids[d];stroke_active[d+1]=stroke_active[d];stroke_colors[d+1]=stroke_colors[d];stroke_widths[d+1]=stroke_widths[d];state.depth++;}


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
    if (width > 16384 || height > 16384) fatal("canvas dimensions exceed 16384");
    if (width <= 0 || height <= 0) fatal("canvas dimensions must be positive");
    state.started = 1;
    append("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n", width, height, width, height);
}
void px_svg_background(uint32_t color) {
    append("  <rect x=\"0\" y=\"0\" width=\"100%%\" height=\"100%%\" fill=\"#%06X\"/>\n", color);
}
static void fill(uint32_t c){unsigned id=gradient_ids[state.depth];if(id)append(" fill=\"url(#pxg%u)\"",id);else append(" fill=\"#%06X\"",c);}
static void stroke(void){if(stroke_active[state.depth])append(" stroke=\"#%06X\" stroke-width=\"%.12g\"",stroke_colors[state.depth],stroke_widths[state.depth]);}
void px_svg_circle(int32_t x, int32_t y, int32_t radius, uint32_t color) {
    if (radius <= 0) fatal("circle radius must be positive");
    append("  <circle cx=\"%d\" cy=\"%d\" r=\"%d\"", x,y,radius);fill(color);stroke();append("/>\n");
}
void px_svg_rect(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t color) {
    if (width <= 0 || height <= 0) fatal("rectangle width and height must be positive");
    append("  <rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\"",x,y,width,height);fill(color);stroke();append("/>\n");
}
void px_svg_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color) {
    append("  <line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\"",x1,y1,x2,y2);if(stroke_active[state.depth])stroke();else append(" stroke=\"#%06X\"",color);append("/>\n");
}
void px_svg_rotate(int32_t degrees) {
    append("  <g transform=\"rotate(%d)\">\n", degrees);
    group_push();
}
void px_svg_scale(double sx, double sy) {
    if (!isfinite(sx) || !isfinite(sy) || sx <= 0.0 || sy <= 0.0)
        fatal("scale factors must be finite and positive");
    append("  <g transform=\"scale(%.12g %.12g)\">\n", sx, sy);
    group_push();
}
void px_svg_translate(int32_t dx, int32_t dy) {
    append("  <g transform=\"translate(%d %d)\">\n", dx, dy);
    group_push();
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
    if(getenv("PIXELLANG_STUDIO"))filename="art.svg";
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

/* Graphics extensions, checked math and bounded, typed array storage. */
static size_t array_bytes;
PxArray px_array(int32_t n,const PxValue *data){if(n<=0||n>100000||array_bytes+(size_t)n*sizeof(PxValue)>32*1024*1024)fatal("array memory limit exceeded");PxValue *p=malloc((size_t)n*sizeof(*p));if(!p)fatal("array allocation failed");memcpy(p,data,(size_t)n*sizeof(*p));array_bytes+=(size_t)n*sizeof(*p);return (PxArray){n,p};}
PxValue px_get(PxArray a,int32_t i){if(i<0||i>=a.size)fatal("array index out of bounds");return a.data[i];}
void px_set(PxArray a,int32_t i,PxValue v){if(i<0||i>=a.size)fatal("array index out of bounds");a.data[i]=v;}
int32_t px_len(PxArray a){return a.size;} int32_t px_strlen(const char *s){return check_integer((int64_t)strlen(s));}
int px_streq(const char *a,const char *b){return strcmp(a,b)==0;}
PxPoint px_point(int32_t x,int32_t y){return (PxPoint){x,y};}
_Noreturn void px_missing_return(void){fatal("missing return");abort();}
double px_sin(double x){return px_checked_finite(sin(x));} double px_cos(double x){return px_checked_finite(cos(x));}
double px_sqrt(double x){return px_checked_finite(sqrt(x));} double px_pow(double x,double y){return px_checked_finite(pow(x,y));}
int32_t px_abs(int32_t x){return x<0?px_ineg(x):x;} int32_t px_to_int(double x){if(!isfinite(x)||x<INT32_MIN||x>INT32_MAX)fatal("int conversion out of range");return (int32_t)x;}
double px_to_float(double x){return px_checked_finite(x);}
static uint32_t rng=123456789;void px_seed(int32_t s){rng=(uint32_t)s;if(!rng)rng=1;}
int32_t px_random(int32_t lo,int32_t hi){if(lo>hi)fatal("random lower bound exceeds upper bound");rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return (int32_t)((int64_t)lo+(uint64_t)rng%((uint64_t)((int64_t)hi-lo)+1));}
static void xml(const char *s){for(const unsigned char *p=(const unsigned char*)s;*p;p++){switch(*p){case '&':append("&amp;");break;case '<':append("&lt;");break;case '>':append("&gt;");break;case '"':append("&quot;");break;case '\'':append("&apos;");break;default:if(*p<32&&*p!=9&&*p!=10&&*p!=13)fatal("invalid XML character");append("%c",*p);}}}
void px_ellipse(int32_t x,int32_t y,int32_t rx,int32_t ry,uint32_t c){if(rx<=0||ry<=0)fatal("ellipse radii must be positive");append("<ellipse cx=\"%d\" cy=\"%d\" rx=\"%d\" ry=\"%d\"",x,y,rx,ry);fill(c);stroke();append("/>\n");}
void px_triangle(int32_t a,int32_t b,int32_t c,int32_t d,int32_t e,int32_t f,uint32_t col){append("<polygon points=\"%d,%d %d,%d %d,%d\"",a,b,c,d,e,f);fill(col);stroke();append("/>\n");}
static void poly(PxArray a,uint32_t c,int closed){if(a.size<(closed?6:4)||a.size%2)fatal("polygon/polyline needs x,y coordinate pairs");append("<%s points=\"",closed?"polygon":"polyline");for(int i=0;i<a.size;i+=2)append("%s%d,%d",i?" ":"",px_get(a,i).i,px_get(a,i+1).i);append("\"");if(closed){fill(c);stroke();}else{append(" fill=\"none\"");if(stroke_active[state.depth])stroke();else append(" stroke=\"#%06X\"",c);}append("/>\n");}
void px_polygon(PxArray a,uint32_t c){poly(a,c,1);}void px_polyline(PxArray a,uint32_t c){poly(a,c,0);}
void px_path(const char *d,uint32_t c){append("<path d=\"");xml(d);append("\"");fill(c);stroke();append("/>\n");}
void px_bezier(int32_t a,int32_t b,int32_t c,int32_t d,int32_t e,int32_t f,int32_t g,int32_t h,uint32_t col){append("<path d=\"M%d %d C%d %d %d %d %d %d\" fill=\"none\"",a,b,c,d,e,f,g,h);if(stroke_active[state.depth])stroke();else append(" stroke=\"#%06X\"",col);append("/>\n");}
void px_arc(int32_t x,int32_t y,int32_t r,double start,double end,uint32_t c){double delta=end-start;if(r<=0||!isfinite(delta)||fabs(delta)>=360||delta==0)fatal("arc needs positive radius and nonzero sweep below 360 degrees");double a=start*0.017453292519943295,b=end*0.017453292519943295;append("<path d=\"M%.12g %.12g A%d %d 0 %d %d %.12g %.12g\" fill=\"none\"",x+r*cos(a),y+r*sin(a),r,r,fabs(delta)>180,delta>0,x+r*cos(b),y+r*sin(b));if(stroke_active[state.depth])stroke();else append(" stroke=\"#%06X\"",c);append("/>\n");}
void px_text(const char *s,int32_t x,int32_t y,int32_t size,uint32_t c){if(size<=0)fatal("text size must be positive");append("<text x=\"%d\" y=\"%d\" font-family=\"sans-serif\" font-size=\"%d\"",x,y,size);fill(c);stroke();append(">");xml(s);append("</text>\n");}
void px_image(const char *data,int32_t x,int32_t y,int32_t w,int32_t h){const char *p=NULL;if(!strncmp(data,"data:image/png;base64,",22))p=data+22;else if(!strncmp(data,"data:image/jpeg;base64,",23))p=data+23;if(!p||!*p||w<=0||h<=0)fatal("image requires embedded PNG/JPEG data URI and positive dimensions");for(;*p;p++)if(!isalnum((unsigned char)*p)&&*p!='+'&&*p!='/'&&*p!='=')fatal("invalid base64 image");append("<image x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" href=\"",x,y,w,h);xml(data);append("\"/>\n");}
void px_opacity(double n){if(!isfinite(n)||n<0||n>1)fatal("opacity must be in [0,1]");append("<g opacity=\"%.12g\">\n",n);group_push();}
void px_stroke(uint32_t c,double w){if(!isfinite(w)||w<=0)fatal("stroke width must be positive");append("<g>\n");group_push();stroke_active[state.depth]=1;stroke_colors[state.depth]=c;stroke_widths[state.depth]=w;}
void px_shadow(double x,double y,double blur,uint32_t c){if(!isfinite(x)||!isfinite(y)||!isfinite(blur)||blur<0||blur>100)fatal("invalid shadow");unsigned id=++unique_id;append("<defs><filter id=\"pxs%u\" x=\"-100%%\" y=\"-100%%\" width=\"300%%\" height=\"300%%\"><feDropShadow dx=\"%.12g\" dy=\"%.12g\" stdDeviation=\"%.12g\" flood-color=\"#%06X\"/></filter></defs><g filter=\"url(#pxs%u)\">\n",id,x,y,blur,c,id);group_push();}
void px_gradient(uint32_t a,uint32_t b,double angle){if(!isfinite(angle))fatal("invalid gradient angle");unsigned id=++unique_id;append("<defs><linearGradient id=\"pxg%u\" gradientTransform=\"rotate(%.12g .5 .5)\"><stop offset=\"0%%\" stop-color=\"#%06X\"/><stop offset=\"100%%\" stop-color=\"#%06X\"/></linearGradient></defs><g>\n",id,angle,a,b);group_push();gradient_ids[state.depth]=id;}
static void duration(double s){if(!isfinite(s)||s<=0||s>3600)fatal("animation duration must be in (0,3600]");}
void px_move(double a,double b,double c,double d,double s){duration(s);append("<g><animateTransform attributeName=\"transform\" type=\"translate\" from=\"%.12g %.12g\" to=\"%.12g %.12g\" dur=\"%.12gs\" repeatCount=\"indefinite\"/>\n",a,b,c,d,s);group_push();}
void px_spin(double a,double b,double s){duration(s);append("<g><animateTransform attributeName=\"transform\" type=\"rotate\" from=\"%.12g\" to=\"%.12g\" dur=\"%.12gs\" repeatCount=\"indefinite\"/>\n",a,b,s);group_push();}
