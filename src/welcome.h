#ifndef WELCOME_H
#define WELCOME_H

#include <gtk/gtk.h>
#include "blurred_theme.h"

#define WELCOME_PAGES 4

typedef struct {
    GtkApplication *app;
    GtkWidget *window;
    GtkWidget *bg_canvas;
    GtkWidget *stack;
    GtkWidget *step_dots[WELCOME_PAGES];
    GtkWidget *step_label;
    GtkWidget *prev_btn;
    GtkWidget *next_btn;
    GtkWidget *startup_switch;
    GtkWidget *theme_status_lbl;
    int current_page;
    gboolean show_on_startup;
    gboolean autostart_mode;
} WelcomeState;

/* welcome_squircle.c */
void on_draw_welcome_surface(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data);
void on_draw_welcome_card(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data);

/* welcome_config.c */
gboolean welcome_load_show_on_startup(void);
void welcome_save_show_on_startup(gboolean enabled);
void welcome_apply_theme_preset(gboolean is_light,
                                const char *start_hex,
                                const char *mid_hex,
                                const char *end_hex);

/* welcome_ui.c */
void activate_welcome(GtkApplication *app, gpointer user_data);
GtkWidget *build_welcome_step_pages(WelcomeState *state);

#endif
