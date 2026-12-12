/* PixelLang-generated C11. Link with runtime/svg_runtime.c. */
#include <stdint.h>
#include "svg_runtime.h"

static void px_fn_1(int32_t px_v_1);

static void px_fn_1(int32_t px_v_1) {
    px_call_enter();
    int32_t px_t_1 = INT32_C(25);
    px_svg_rotate(px_t_1);
    {
        double px_t_2 = 1.2;
        double px_t_3 = 1.5;
        px_svg_scale(px_t_2, px_t_3);
        {
            int32_t px_t_4 = INT32_C(10);
            int32_t px_t_5 = INT32_C(10);
            int32_t px_t_6 = px_v_1;
            int32_t px_t_7 = INT32_C(30);
            int32_t px_t_8 = INT32_C(30);
            int32_t px_t_9 = INT32_C(80);
            int32_t px_t_10 = INT32_C(220);
            uint32_t px_t_11 = px_rgb(px_t_8, px_t_9, px_t_10);
            px_svg_rect(px_t_4, px_t_5, px_t_6, px_t_7, px_t_11);
        }
        px_svg_end_group();
    }
    px_svg_end_group();
    px_call_leave();
}

int main(void) {
    int32_t px_t_12 = INT32_C(200);
    int32_t px_t_13 = INT32_C(200);
    px_svg_begin(px_t_12, px_t_13);
    int32_t px_t_14 = INT32_C(5);
    int32_t px_t_15 = INT32_C(15);
    int32_t px_t_16 = INT32_C(25);
    uint32_t px_t_17 = px_rgb(px_t_14, px_t_15, px_t_16);
    px_svg_background(px_t_17);
    int32_t px_t_18 = INT32_C(35);
    px_fn_1(px_t_18);
    int32_t px_t_19 = INT32_C(0);
    int32_t px_v_2 = px_t_19;
    while (1) {
        px_tick();
        int32_t px_t_20 = px_v_2;
        int32_t px_t_21 = INT32_C(3);
        int px_t_22 = (px_t_20 < px_t_21);
        if (!px_t_22) break;
        int32_t px_t_23 = px_v_2;
        int32_t px_t_24 = INT32_C(2);
        int32_t px_t_25 = px_imod(px_t_23, px_t_24);
        int32_t px_t_26 = INT32_C(0);
        int px_t_27 = (px_t_25 == px_t_26);
        if (px_t_27) {
            int32_t px_t_28 = INT32_C(30);
            int32_t px_t_29 = px_v_2;
            int32_t px_t_30 = px_iadd(px_t_28, px_t_29);
            int32_t px_t_31 = INT32_C(50);
            int32_t px_t_32 = INT32_C(4);
            int32_t px_t_33 = INT32_C(255);
            int32_t px_t_34 = INT32_C(20);
            int32_t px_t_35 = INT32_C(10);
            uint32_t px_t_36 = px_rgb(px_t_33, px_t_34, px_t_35);
            px_svg_circle(px_t_30, px_t_31, px_t_32, px_t_36);
        }
        else {
            int32_t px_t_37 = INT32_C(20);
            int32_t px_t_38 = INT32_C(70);
            int32_t px_t_39 = INT32_C(5);
            int32_t px_t_40 = INT32_C(6);
            uint32_t px_t_41 = UINT32_C(2271761);
            px_svg_rect(px_t_37, px_t_38, px_t_39, px_t_40, px_t_41);
        }
        int32_t px_t_42 = px_v_2;
        int32_t px_t_43 = INT32_C(1);
        int32_t px_t_44 = px_iadd(px_t_42, px_t_43);
        px_v_2 = px_t_44;
    }
    px_svg_save("backend_fixture.svg");
    return 0;
}
