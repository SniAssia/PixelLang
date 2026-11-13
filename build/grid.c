/* PixelLang-generated C11. Link with runtime/svg_runtime.c. */
#include <stdint.h>
#include "svg_runtime.h"

int main(void) {
    int32_t px_t_1 = INT32_C(400);
    int32_t px_t_2 = INT32_C(400);
    px_svg_begin(px_t_1, px_t_2);
    uint32_t px_t_3 = UINT32_C(16777215);
    px_svg_background(px_t_3);
    int32_t px_t_4 = INT32_C(0);
    int32_t px_v_1 = px_t_4;
    while (1) {
        px_tick();
        int32_t px_t_5 = px_v_1;
        int32_t px_t_6 = INT32_C(4);
        int px_t_7 = (px_t_5 < px_t_6);
        if (!px_t_7) break;
        int32_t px_t_8 = INT32_C(0);
        int32_t px_v_2 = px_t_8;
        while (1) {
            px_tick();
            int32_t px_t_9 = px_v_2;
            int32_t px_t_10 = INT32_C(4);
            int px_t_11 = (px_t_9 < px_t_10);
            if (!px_t_11) break;
            int32_t px_t_12 = px_v_2;
            int32_t px_t_13 = INT32_C(90);
            int32_t px_t_14 = px_imul(px_t_12, px_t_13);
            int32_t px_t_15 = INT32_C(25);
            int32_t px_t_16 = px_iadd(px_t_14, px_t_15);
            int32_t px_v_3 = px_t_16;
            int32_t px_t_17 = px_v_1;
            int32_t px_t_18 = INT32_C(90);
            int32_t px_t_19 = px_imul(px_t_17, px_t_18);
            int32_t px_t_20 = INT32_C(25);
            int32_t px_t_21 = px_iadd(px_t_19, px_t_20);
            int32_t px_v_4 = px_t_21;
            int32_t px_t_22 = px_v_3;
            int32_t px_t_23 = px_v_4;
            int32_t px_t_24 = INT32_C(80);
            int32_t px_t_25 = INT32_C(80);
            int32_t px_t_26 = INT32_C(30);
            int32_t px_t_27 = px_v_2;
            int32_t px_t_28 = INT32_C(40);
            int32_t px_t_29 = px_imul(px_t_27, px_t_28);
            int32_t px_t_30 = px_iadd(px_t_26, px_t_29);
            int32_t px_t_31 = INT32_C(60);
            int32_t px_t_32 = px_v_1;
            int32_t px_t_33 = INT32_C(40);
            int32_t px_t_34 = px_imul(px_t_32, px_t_33);
            int32_t px_t_35 = px_iadd(px_t_31, px_t_34);
            int32_t px_t_36 = INT32_C(170);
            uint32_t px_t_37 = px_rgb(px_t_30, px_t_35, px_t_36);
            px_svg_rect(px_t_22, px_t_23, px_t_24, px_t_25, px_t_37);
            int32_t px_t_38 = px_v_3;
            int32_t px_t_39 = px_v_4;
            int32_t px_t_40 = px_v_3;
            int32_t px_t_41 = INT32_C(80);
            int32_t px_t_42 = px_iadd(px_t_40, px_t_41);
            int32_t px_t_43 = px_v_4;
            int32_t px_t_44 = INT32_C(80);
            int32_t px_t_45 = px_iadd(px_t_43, px_t_44);
            uint32_t px_t_46 = UINT32_C(16777215);
            px_svg_line(px_t_38, px_t_39, px_t_42, px_t_45, px_t_46);
            int32_t px_t_47 = px_v_2;
            int32_t px_t_48 = INT32_C(1);
            int32_t px_t_49 = px_iadd(px_t_47, px_t_48);
            px_v_2 = px_t_49;
        }
        int32_t px_t_50 = px_v_1;
        int32_t px_t_51 = INT32_C(1);
        int32_t px_t_52 = px_iadd(px_t_50, px_t_51);
        px_v_1 = px_t_52;
    }
    px_svg_save("grid.svg");
    return 0;
}
