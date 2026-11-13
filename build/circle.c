/* PixelLang-generated C11. Link with runtime/svg_runtime.c. */
#include <stdint.h>
#include "svg_runtime.h"

int main(void) {
    int32_t px_t_1 = INT32_C(400);
    int32_t px_t_2 = INT32_C(400);
    px_svg_begin(px_t_1, px_t_2);
    int32_t px_t_3 = INT32_C(200);
    int32_t px_t_4 = INT32_C(200);
    int32_t px_t_5 = INT32_C(50);
    uint32_t px_t_6 = UINT32_C(16711680);
    px_svg_circle(px_t_3, px_t_4, px_t_5, px_t_6);
    px_svg_save("circle.svg");
    return 0;
}
