/* PixelLang-generated C11. Link with runtime/svg_runtime.c. */
#include <stdint.h>
#include "svg_runtime.h"

static void px_fn_1(int32_t px_v_1, uint32_t px_v_2);

static void px_fn_1(int32_t px_v_1, uint32_t px_v_2) {
    px_call_enter();
    int32_t px_t_1 = INT32_C(15);
    int32_t px_t_2 = px_ineg(px_t_1);
    int32_t px_t_3 = px_v_1;
    int32_t px_t_4 = px_ineg(px_t_3);
    int32_t px_t_5 = INT32_C(30);
    int32_t px_t_6 = px_v_1;
    uint32_t px_t_7 = px_v_2;
    px_svg_rect(px_t_2, px_t_4, px_t_5, px_t_6, px_t_7);
    int32_t px_t_8 = INT32_C(0);
    int32_t px_t_9 = px_v_1;
    int32_t px_t_10 = px_ineg(px_t_9);
    int32_t px_t_11 = INT32_C(15);
    uint32_t px_t_12 = px_v_2;
    px_svg_circle(px_t_8, px_t_10, px_t_11, px_t_12);
    px_call_leave();
}

int main(void) {
    int32_t px_t_13 = INT32_C(600);
    int32_t px_t_14 = INT32_C(600);
    px_svg_begin(px_t_13, px_t_14);
    int32_t px_t_15 = INT32_C(15);
    int32_t px_t_16 = INT32_C(23);
    int32_t px_t_17 = INT32_C(42);
    uint32_t px_t_18 = px_rgb(px_t_15, px_t_16, px_t_17);
    px_svg_background(px_t_18);
    int32_t px_t_19 = INT32_C(0);
    int32_t px_v_3 = px_t_19;
    while (1) {
        px_tick();
        int32_t px_t_20 = px_v_3;
        int32_t px_t_21 = INT32_C(360);
        int px_t_22 = (px_t_20 < px_t_21);
        if (!px_t_22) break;
        int32_t px_t_23 = INT32_C(300);
        int32_t px_t_24 = INT32_C(300);
        px_svg_translate(px_t_23, px_t_24);
        {
            int32_t px_t_25 = px_v_3;
            px_svg_rotate(px_t_25);
            {
                double px_t_26 = 1.2;
                double px_t_27 = 1;
                px_svg_scale(px_t_26, px_t_27);
                {
                    int32_t px_t_28 = INT32_C(145);
                    int32_t px_t_29 = INT32_C(236);
                    int32_t px_t_30 = INT32_C(72);
                    int32_t px_t_31 = INT32_C(153);
                    uint32_t px_t_32 = px_rgb(px_t_29, px_t_30, px_t_31);
                    px_fn_1(px_t_28, px_t_32);
                }
                px_svg_end_group();
            }
            px_svg_end_group();
        }
        px_svg_end_group();
        int32_t px_t_33 = px_v_3;
        int32_t px_t_34 = INT32_C(30);
        int32_t px_t_35 = px_iadd(px_t_33, px_t_34);
        px_v_3 = px_t_35;
    }
    int32_t px_t_36 = INT32_C(300);
    int32_t px_t_37 = INT32_C(300);
    int32_t px_t_38 = INT32_C(48);
    int32_t px_t_39 = INT32_C(250);
    int32_t px_t_40 = INT32_C(204);
    int32_t px_t_41 = INT32_C(21);
    uint32_t px_t_42 = px_rgb(px_t_39, px_t_40, px_t_41);
    px_svg_circle(px_t_36, px_t_37, px_t_38, px_t_42);
    px_svg_save("flower.svg");
    return 0;
}
