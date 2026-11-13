/* PixelLang-generated C11. Link with runtime/svg_runtime.c. */
#include <stdint.h>
#include "svg_runtime.h"

int main(void) {
    int32_t px_t_1 = INT32_C(600);
    int32_t px_t_2 = INT32_C(600);
    px_svg_begin(px_t_1, px_t_2);
    uint32_t px_t_3 = UINT32_C(0);
    px_svg_background(px_t_3);
    int32_t px_t_4 = INT32_C(60);
    int32_t px_v_1 = px_t_4;
    while (1) {
        px_tick();
        int32_t px_t_5 = px_v_1;
        int32_t px_t_6 = INT32_C(600);
        int px_t_7 = (px_t_5 < px_t_6);
        if (!px_t_7) break;
        int32_t px_t_8 = px_v_1;
        int32_t px_t_9 = INT32_C(120);
        int32_t px_t_10 = px_imod(px_t_8, px_t_9);
        int32_t px_t_11 = INT32_C(0);
        int px_t_12 = (px_t_10 == px_t_11);
        if (px_t_12) {
            int32_t px_t_13 = px_v_1;
            int32_t px_t_14 = INT32_C(300);
            int32_t px_t_15 = INT32_C(24);
            uint32_t px_t_16 = UINT32_C(65535);
            px_svg_circle(px_t_13, px_t_14, px_t_15, px_t_16);
        }
        else {
            int32_t px_t_17 = px_v_1;
            int32_t px_t_18 = INT32_C(300);
            int32_t px_t_19 = INT32_C(12);
            uint32_t px_t_20 = UINT32_C(16777215);
            px_svg_circle(px_t_17, px_t_18, px_t_19, px_t_20);
        }
        int32_t px_t_21 = px_v_1;
        int32_t px_t_22 = INT32_C(60);
        int32_t px_t_23 = px_iadd(px_t_21, px_t_22);
        px_v_1 = px_t_23;
    }
    px_svg_save("pattern.svg");
    return 0;
}
