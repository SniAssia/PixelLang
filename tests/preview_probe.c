/* Native X11 screenshot checks, built only by the optional preview tests. */
#include <gtk/gtk.h>
#include <gdk/gdkx.h>
#include <stdio.h>

static int pixel(GdkPixbuf *image,int x,int y,int r,int g,int b){
    const guchar *p=gdk_pixbuf_get_pixels(image)+y*gdk_pixbuf_get_rowstride(image)+
                    x*gdk_pixbuf_get_n_channels(image);
    return p[0]==r&&p[1]==g&&p[2]==b;
}
int main(int argc,char **argv){
    if(argc!=2||!gtk_init_check(NULL,NULL))return 1;
    GdkWindow *window=gdk_x11_window_foreign_new_for_display(gdk_display_get_default(),
                         (Window)g_ascii_strtoull(argv[1],NULL,10));
    if(!window)return 2;
    for(int attempt=0;attempt<100;attempt++){
        int width,height;
        gdk_window_get_geometry(window,NULL,NULL,&width,&height);
        GdkPixbuf *image=gdk_pixbuf_get_from_window(window,0,0,width,height);
        if(image){
            int ok=pixel(image,width/10,height/4,255,0,0)&&
                   pixel(image,width*14/100,height/4,255,0,0)&&
                   pixel(image,width/10,height*24/80,255,255,255)&&
                   pixel(image,width/2,height/2,255,255,255);
            g_object_unref(image);
            if(ok){printf("Verified rendered pixels at %dx%d\n",width,height);g_object_unref(window);return 0;}
        }
        g_usleep(20000);
    }
    fputs("Preview pixels did not match transformed artwork\n",stderr);
    g_object_unref(window);return 3;
}
