#include <gtk/gtk.h>
#include <librsvg/rsvg.h>
#include <math.h>
#include <stdio.h>

typedef struct { RsvgHandle *svg; int failed; } Preview;

static gboolean draw(GtkWidget *area,cairo_t *cr,gpointer data){
    Preview *preview=data;
    cairo_set_source_rgb(cr,1,1,1);cairo_paint(cr);
    RsvgRectangle viewport={0,0,gtk_widget_get_allocated_width(area),gtk_widget_get_allocated_height(area)};
    if(viewport.width<=0||viewport.height<=0)return TRUE;
    GError *error=NULL;
    if(!rsvg_handle_render_document(preview->svg,cr,&viewport,&error)){
        fprintf(stderr,"PixelLang preview error: rendering failed: %s\n",error?error->message:"unknown error");
        g_clear_error(&error);preview->failed=1;gtk_main_quit();
    }
    return TRUE;
}
static void closed(GtkWidget *window,gpointer data){
    (void)window;(void)data;gtk_main_quit();
}
static gboolean key_pressed(GtkWidget *window,GdkEventKey *event,gpointer data){
    (void)data;
    if(event->keyval==GDK_KEY_Escape){gtk_widget_destroy(window);return TRUE;}
    return FALSE;
}
int main(int argc,char **argv){
    if(argc!=2){fputs("Usage: pixellang-preview ARTWORK.svg\n",stderr);return 2;}
    GError *error=NULL;
    Preview preview={rsvg_handle_new_from_file(argv[1],&error),0};
    if(!preview.svg){
        fprintf(stderr,"PixelLang preview error: cannot load SVG: %s\n",error?error->message:"unknown error");
        g_clear_error(&error);return 3;
    }
    if(!gtk_init_check(NULL,NULL)){
        fputs("PixelLang preview error: cannot initialize the display; SVG has been preserved.\n",stderr);
        g_object_unref(preview.svg);return 3;
    }
    double width=800,height=600;
    rsvg_handle_set_dpi(preview.svg,96);
    if(!rsvg_handle_get_intrinsic_size_in_pixels(preview.svg,&width,&height)||
       !isfinite(width)||!isfinite(height)||width<=0||height<=0){width=800;height=600;}
    GtkWidget *window=gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window),"PixelLang Preview");
    gtk_window_set_default_size(GTK_WINDOW(window),(int)CLAMP(ceil(width),64,1000),
                                (int)CLAMP(ceil(height),64,800));
    GtkWidget *area=gtk_drawing_area_new();
    gtk_container_add(GTK_CONTAINER(window),area);
    g_signal_connect(area,"draw",G_CALLBACK(draw),&preview);
    g_signal_connect(window,"destroy",G_CALLBACK(closed),NULL);
    g_signal_connect(window,"key-press-event",G_CALLBACK(key_pressed),NULL);
    gtk_widget_show_all(window);
    gtk_main();
    g_object_unref(preview.svg);
    return preview.failed?3:0;
}
