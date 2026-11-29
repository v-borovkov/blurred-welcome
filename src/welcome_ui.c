#include "welcome.h"
#include <math.h>

static void launch_suite_app(const char *cmd)
{
    if (cmd && *cmd)
        g_spawn_command_line_async(cmd, NULL);
}

static void on_launch_btn_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    launch_suite_app((const char *)user_data);
}

static GtkWidget *wrap_in_frosted_card(GtkWidget *child)
{
    GtkWidget *ov = gtk_overlay_new();
    gtk_widget_set_valign(ov, GTK_ALIGN_START);
    gtk_widget_set_hexpand(ov, TRUE);

    GtkWidget *bg = gtk_drawing_area_new();
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(bg), on_draw_welcome_card, NULL, NULL);
    blurred_theme_register_canvas(bg);
    gtk_overlay_set_child(GTK_OVERLAY(ov), bg);

    gtk_widget_set_valign(child, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_start(child, 18);
    gtk_widget_set_margin_end(child, 18);
    gtk_widget_set_margin_top(child, 13);
    gtk_widget_set_margin_bottom(child, 13);
    gtk_overlay_add_overlay(GTK_OVERLAY(ov), child);
    gtk_overlay_set_measure_overlay(GTK_OVERLAY(ov), child, TRUE);
    return ov;
}

static void draw_round_box(cairo_t *cr, double x, double y, double w, double h, double r)
{
    if (r > w / 2.0) r = w / 2.0;
    if (r > h / 2.0) r = h / 2.0;
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - r, y + r, r, -G_PI_2, 0);
    cairo_arc(cr, x + w - r, y + h - r, r, 0, G_PI_2);
    cairo_arc(cr, x + r, y + h - r, r, G_PI_2, G_PI);
    cairo_arc(cr, x + r, y + r, r, G_PI, 3.0 * G_PI_2);
    cairo_close_path(cr);
}

/* Step 1 Hero Graphic: Layered Frosted Superellipse Emblem */
static void on_draw_welcome_hero(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data)
{
    (void)area;
    (void)data;
    if (width <= 10 || height <= 10)
        return;

    const BlurredSharedTheme *bt = blurred_theme_get();
    double cx = width / 2.0;
    double cy = height / 2.0;

    cairo_set_antialias(cr, CAIRO_ANTIALIAS_BEST);

    /* Ambient accent glow behind emblem */
    cairo_pattern_t *glow = cairo_pattern_create_radial(cx, cy, 12.0, cx, cy, MIN(width, height) * 0.48);
    cairo_pattern_add_color_stop_rgba(glow, 0.0, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.34);
    cairo_pattern_add_color_stop_rgba(glow, 0.6, bt->accent_start.red, bt->accent_start.green, bt->accent_start.blue, 0.12);
    cairo_pattern_add_color_stop_rgba(glow, 1.0, 0, 0, 0, 0);
    cairo_set_source(cr, glow);
    cairo_paint(cr);
    cairo_pattern_destroy(glow);

    /* Three stacked frosted superellipse cards */
    for (int layer = 2; layer >= 0; layer--)
    {
        double off_x = (layer - 1) * 46.0;
        double off_y = (layer == 0) ? -4.0 : 10.0;
        double cw = (layer == 0) ? 148.0 : 122.0;
        double ch = (layer == 0) ? 112.0 : 92.0;
        double x = cx - cw / 2.0 + off_x;
        double y = cy - ch / 2.0 + off_y;

        draw_round_box(cr, x, y, cw, ch, 26.0);
        if (bt->is_light)
            cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, layer == 0 ? 0.86 : 0.52);
        else
            cairo_set_source_rgba(cr, 0.16, 0.19, 0.26, layer == 0 ? 0.88 : 0.56);
        cairo_fill_preserve(cr);

        cairo_pattern_t *rim = cairo_pattern_create_linear(x, y, x + cw, y + ch);
        double alpha = (layer == 0) ? 0.95 : 0.42;
        cairo_pattern_add_color_stop_rgba(rim, 0.0, bt->accent_start.red, bt->accent_start.green, bt->accent_start.blue, alpha);
        cairo_pattern_add_color_stop_rgba(rim, 1.0, bt->accent_end.red, bt->accent_end.green, bt->accent_end.blue, alpha);
        cairo_set_source(cr, rim);
        cairo_set_line_width(cr, layer == 0 ? 2.2 : 1.3);
        cairo_stroke(cr);
        cairo_pattern_destroy(rim);
    }

    /* Center 3x3 App Grid Dots inside main hero card */
    double gx0 = cx - 22.0;
    double gy0 = cy - 26.0;
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            draw_round_box(cr, gx0 + c * 17.0, gy0 + r * 17.0, 11.0, 11.0, 3.5);
            if ((r + c) % 2 == 0)
                cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.92);
            else if (bt->is_light)
                cairo_set_source_rgba(cr, 0.12, 0.15, 0.22, 0.72);
            else
                cairo_set_source_rgba(cr, 0.95, 0.97, 1.0, 0.82);
            cairo_fill(cr);
        }
    }
}

static GtkWidget *build_step_1_welcome(void)
{
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_valign(page, GTK_ALIGN_CENTER);
    gtk_widget_set_vexpand(page, TRUE);

    GtkWidget *hero = gtk_drawing_area_new();
    gtk_drawing_area_set_content_height(GTK_DRAWING_AREA(hero), 190);
    gtk_widget_set_hexpand(hero, TRUE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(hero), on_draw_welcome_hero, NULL, NULL);
    blurred_theme_register_canvas(hero);

    GtkWidget *h = gtk_label_new("Welcome to Blurred Desktop");
    gtk_widget_set_halign(h, GTK_ALIGN_CENTER);
    gtk_widget_add_css_class(h, "welcome-hero-title");

    GtkWidget *sub = gtk_label_new("A fast, lightweight Wayland environment crafted in C & GTK4 with frosted superellipse glass, smooth 60fps animations, and unified live theming.");
    gtk_widget_set_halign(sub, GTK_ALIGN_CENTER);
    gtk_label_set_justify(GTK_LABEL(sub), GTK_JUSTIFY_CENTER);
    gtk_label_set_wrap(GTK_LABEL(sub), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(sub), 62);
    gtk_widget_add_css_class(sub, "welcome-lead");

    gtk_box_append(GTK_BOX(page), hero);
    gtk_box_append(GTK_BOX(page), h);
    gtk_box_append(GTK_BOX(page), sub);
    return page;
}

/* Helper to draw an annotated callout arrow with arrowhead */
static void draw_callout_arrow(cairo_t *cr, double x1, double y1, double x2, double y2, const BlurredSharedTheme *bt)
{
    cairo_save(cr);
    cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.95);
    cairo_set_line_width(cr, 2.0);
    cairo_move_to(cr, x1, y1);
    cairo_line_to(cr, x2, y2);
    cairo_stroke(cr);

    double ang = atan2(y2 - y1, x2 - x1);
    double head = 7.5;
    cairo_move_to(cr, x2, y2);
    cairo_line_to(cr, x2 - head * cos(ang - 0.45), y2 - head * sin(ang - 0.45));
    cairo_line_to(cr, x2 - head * cos(ang + 0.45), y2 - head * sin(ang + 0.45));
    cairo_close_path(cr);
    cairo_fill(cr);
    cairo_restore(cr);
}

/* Step 2 Desktop Blueprint Diagram */
static void on_draw_desktop_blueprint(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data)
{
    (void)area;
    (void)data;
    if (width <= 20 || height <= 20)
        return;

    const BlurredSharedTheme *bt = blurred_theme_get();
    cairo_set_antialias(cr, CAIRO_ANTIALIAS_BEST);

    double mx = 18.0;
    double my = 8.0;
    double mw = (double)width - mx * 2.0;
    double mh = (double)height - my * 2.0;

    /* Outer Monitor Frame */
    draw_round_box(cr, mx, my, mw, mh, 18.0);
    if (bt->is_light)
        cairo_set_source_rgba(cr, 0.92, 0.95, 0.99, 0.72);
    else
        cairo_set_source_rgba(cr, 0.09, 0.11, 0.16, 0.78);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.55);
    cairo_set_line_width(cr, 1.5);
    cairo_stroke(cr);

    /* Top Bar: 3 Independent Capsules */
    double bar_y = my + 14.0;
    double cap_h = 24.0;
    double left_x = mx + 18.0, left_w = 112.0;
    double mid_w = 128.0, mid_x = mx + (mw - mid_w) / 2.0;
    double right_w = 158.0, right_x = mx + mw - 18.0 - right_w;

    const double caps[3][2] = {{left_x, left_w}, {mid_x, mid_w}, {right_x, right_w}};
    for (int i = 0; i < 3; i++)
    {
        draw_round_box(cr, caps[i][0], bar_y, caps[i][1], cap_h, 11.0);
        if (bt->is_light)
            cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.90);
        else
            cairo_set_source_rgba(cr, 0.18, 0.22, 0.30, 0.92);
        cairo_fill_preserve(cr);
        cairo_set_source_rgba(cr, bt->accent_start.red, bt->accent_start.green, bt->accent_start.blue, 0.85);
        cairo_set_line_width(cr, 1.3);
        cairo_stroke(cr);
    }

    /* Small workspace dots inside Left Capsule */
    for (int w = 0; w < 4; w++)
    {
        draw_round_box(cr, left_x + 12.0 + w * 18.0, bar_y + 7.0, 12.0, 10.0, 4.0);
        if (w == 0)
            cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.95);
        else
            cairo_set_source_rgba(cr, 0.55, 0.60, 0.70, 0.45);
        cairo_fill(cr);
    }
    /* '+' icon dot */
    draw_round_box(cr, left_x + 86.0, bar_y + 7.0, 12.0, 10.0, 4.0);
    cairo_set_source_rgba(cr, 0.55, 0.60, 0.70, 0.35);
    cairo_fill(cr);

    /* Center Clock text inside Middle Capsule */
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 10.5);
    if (bt->is_light)
        cairo_set_source_rgba(cr, 0.10, 0.12, 0.18, 0.92);
    else
        cairo_set_source_rgba(cr, 0.95, 0.97, 1.0, 0.92);
    cairo_move_to(cr, mid_x + 24.0, bar_y + 15.5);
    cairo_show_text(cr, "Sat 28 Nov • 18:30");

    /* Status icons inside Right Capsule */
    for (int s = 0; s < 5; s++)
    {
        cairo_arc(cr, right_x + 22.0 + s * 28.0, bar_y + 12.0, 4.5, 0, 2.0 * G_PI);
        cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.75);
        cairo_fill(cr);
    }

    /* Callout Labels + Arrows for the 3 Top Capsules */
    double lbl_y = bar_y + 52.0;
    draw_callout_arrow(cr, left_x + 54.0, lbl_y - 12.0, left_x + 54.0, bar_y + cap_h + 4.0, bt);
    draw_callout_arrow(cr, mid_x + mid_w / 2.0, lbl_y - 12.0, mid_x + mid_w / 2.0, bar_y + cap_h + 4.0, bt);
    draw_callout_arrow(cr, right_x + right_w / 2.0, lbl_y - 12.0, right_x + right_w / 2.0, bar_y + cap_h + 4.0, bt);

    cairo_set_font_size(cr, 11.0);
    if (bt->is_light)
        cairo_set_source_rgba(cr, 0.10, 0.12, 0.18, 0.92);
    else

cairo_set_source_rgba(cr, 0.94, 0.96, 1.0, 0.92);
cairo_move_to(cr, left_x + 4.0, lbl_y);
cairo_show_text(cr, "1. Workspaces & '+'");
cairo_move_to(cr, mid_x + 12.0, lbl_y);
cairo_show_text(cr, "2. Clock & Calendar");
cairo_move_to(cr, right_x + 6.0, lbl_y);
cairo_show_text(cr, "3. Tray, Wi-Fi, BT & Mako");
/* Center Frosted App Window Preview */
double win_w = 240.0, win_h = 92.0;
double win_x = mx + (mw - win_w) / 2.0;
double win_y = lbl_y + 18.0;
draw_round_box(cr, win_x, win_y, win_w, win_h, 16.0);
if (bt->is_light)
cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.55);
else
cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.06);
cairo_fill_preserve(cr);
cairo_set_source_rgba(cr, 0.65, 0.70, 0.80, 0.35);
cairo_set_line_width(cr, 1.0);
cairo_stroke(cr);
cairo_set_font_size(cr, 10.5);
cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.90);
cairo_move_to(cr, win_x + 44.0, win_y + 50.0);
cairo_show_text(cr, "Frosted Superellipse Windows");
/* Bottom Dock Capsule */
double dock_w = 248.0, dock_h = 34.0;
double dock_x = mx + (mw - dock_w) / 2.0;
double dock_y = my + mh - dock_h - 14.0;
draw_round_box(cr, dock_x, dock_y, dock_w, dock_h, 14.0);
if (bt->is_light)
cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.92);
else
cairo_set_source_rgba(cr, 0.16, 0.20, 0.28, 0.94);
cairo_fill_preserve(cr);
cairo_set_source_rgba(cr, bt->accent_start.red, bt->accent_start.green, bt->accent_start.blue, 0.90);
cairo_set_line_width(cr, 1.5);
cairo_stroke(cr);
/* Dock Icons (First icon highlighted = Start Menu / App Launcher!) */
for (int d = 0; d < 6; d++)
{
double ix = dock_x + 16.0 + d * 38.0;
double iy = dock_y + 6.0;
draw_round_box(cr, ix, iy, 22.0, 22.0, 6.0);
if (d == 0)
cairo_set_source_rgba(cr, bt->accent_mid.red, bt->accent_mid.green, bt->accent_mid.blue, 0.98);
else
cairo_set_source_rgba(cr, 0.62, 0.68, 0.78, 0.50);
cairo_fill(cr);
}
/* Callout Arrow pointing straight to the Start Menu / App Launcher icon */
double start_cx = dock_x + 27.0;
double start_cy = dock_y + 17.0;
double call_x = dock_x - 148.0;
double call_y = dock_y + 20.0;
draw_callout_arrow(cr, call_x + 128.0, call_y - 3.0, start_cx - 14.0, start_cy, bt);
cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
cairo_set_font_size(cr, 11.0);
if (bt->is_light)
cairo_set_source_rgba(cr, 0.10, 0.12, 0.18, 0.95);
else
cairo_set_source_rgba(cr, 0.95, 0.97, 1.0, 0.95);
cairo_move_to(cr, call_x, call_y);
cairo_show_text(cr, "Start Menu / Launcher");
}
static GtkWidget *build_step_2_blueprint(void)
{
GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
gtk_widget_set_vexpand(page, TRUE);
GtkWidget *h = gtk_label_new("How Your Desktop Is Organized");
gtk_widget_set_halign(h, GTK_ALIGN_START);
gtk_widget_add_css_class(h, "welcome-heading");
GtkWidget *sub = gtk_label_new("Three floating status capsules sit at the top, while your superellipse dock and Start Menu live at the bottom.");
gtk_widget_set_halign(sub, GTK_ALIGN_START);
gtk_label_set_wrap(GTK_LABEL(sub), TRUE);
gtk_widget_add_css_class(sub, "welcome-lead");
GtkWidget *bp = gtk_drawing_area_new();
gtk_widget_set_vexpand(bp, TRUE);
gtk_widget_set_hexpand(bp, TRUE);
gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(bp), on_draw_desktop_blueprint, NULL, NULL);
blurred_theme_register_canvas(bp);
gtk_box_append(GTK_BOX(page), h);
gtk_box_append(GTK_BOX(page), sub);
gtk_box_append(GTK_BOX(page), bp);
return page;
}

static GtkWidget *make_suite_app_card(const char *icon_name,
                                      const char *title,
                                      const char *desc,
                                      const char *launch_cmd)
{
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);

    GtkWidget *ico = gtk_image_new_from_icon_name(icon_name);
    gtk_image_set_pixel_size(GTK_IMAGE(ico), 32);
    gtk_widget_set_valign(ico, GTK_ALIGN_CENTER);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_hexpand(vbox, TRUE);
    gtk_widget_set_valign(vbox, GTK_ALIGN_CENTER);

    GtkWidget *t = gtk_label_new(title);
    gtk_widget_set_halign(t, GTK_ALIGN_START);
    gtk_widget_add_css_class(t, "welcome-card-title");

    GtkWidget *d = gtk_label_new(desc);
    gtk_widget_set_halign(d, GTK_ALIGN_START);
    gtk_label_set_wrap(GTK_LABEL(d), TRUE);
    gtk_label_set_xalign(GTK_LABEL(d), 0.0f);
    gtk_label_set_max_width_chars(GTK_LABEL(d), 56);
    gtk_widget_add_css_class(d, "welcome-card-sub");

    gtk_box_append(GTK_BOX(vbox), t);
    gtk_box_append(GTK_BOX(vbox), d);

    gtk_box_append(GTK_BOX(row), ico);
    gtk_box_append(GTK_BOX(row), vbox);

    if (launch_cmd && *launch_cmd)
    {
        GtkWidget *btn = gtk_button_new_with_label("Open");
        gtk_widget_add_css_class(btn, "welcome-pill-btn");
        gtk_widget_set_valign(btn, GTK_ALIGN_CENTER);
        g_signal_connect(btn, "clicked", G_CALLBACK(on_launch_btn_clicked), (gpointer)launch_cmd);
        gtk_box_append(GTK_BOX(row), btn);
    }

    return wrap_in_frosted_card(row);
}

static GtkWidget *build_step_3_tools(void)
{
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_vexpand(page, TRUE);

    GtkWidget *h = gtk_label_new("Explore Your Suite Tools");
    gtk_widget_set_halign(h, GTK_ALIGN_START);
    gtk_widget_add_css_class(h, "welcome-heading");

    GtkWidget *sub = gtk_label_new("Launch any tool below or find them anytime inside the Start Menu launcher.");
    gtk_widget_set_halign(sub, GTK_ALIGN_START);
    gtk_widget_add_css_class(sub, "welcome-lead");

    gtk_box_append(GTK_BOX(page), h);
    gtk_box_append(GTK_BOX(page), sub);

    gtk_box_append(GTK_BOX(page), make_suite_app_card(
        "view-grid-symbolic",
        "Blurred App Launcher & Dock",
        "Search and launch applications from the frosted overlay, reorder pinned icons, or drag running apps onto the dock.",
        "blurred_dock --toggle-launcher"));

    gtk_box_append(GTK_BOX(page), make_suite_app_card(
        "system-file-manager-symbolic",
        "Blurred Files & Blurred Viewer",
        "Browse folders with quick-place bookmarks and preview images or media instantly in the superellipse viewer.",
        "blurred_files"));

    gtk_box_append(GTK_BOX(page), make_suite_app_card(
        "preferences-system-symbolic",
        "Blurred Control Center",
        "Customize glass opacity, blur radius, accent gradients, Wayfire borders, Dock position, and Panel clock settings.",
        "preferences-system-symbolic"));

    return page;
}

typedef struct {
    WelcomeState *state;
    gboolean is_light;
    const char *label;
    const char *start_hex;
    const char *mid_hex;
    const char *end_hex;
} ThemePresetItem;

static void on_theme_preset_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    ThemePresetItem *item = (ThemePresetItem *)user_data;
    welcome_apply_theme_preset(item->is_light, item->start_hex, item->mid_hex, item->end_hex);
    if (item->state && item->state->theme_status_lbl)
    {
        char *msg = g_strdup_printf("Applied \"%s\" live across the suite", item->label);
        gtk_label_set_text(GTK_LABEL(item->state->theme_status_lbl), msg);
        g_free(msg);
    }
}

static void on_startup_switch_changed(GObject *obj, GParamSpec *pspec, gpointer user_data)
{
    (void)pspec;
    WelcomeState *state = (WelcomeState *)user_data;
    if (!state)
        return;
    state->show_on_startup = gtk_switch_get_active(GTK_SWITCH(obj));
    welcome_save_show_on_startup(state->show_on_startup);
}

static GtkWidget *build_step_4_theme_and_finish(WelcomeState *state)
{
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_vexpand(page, TRUE);

    GtkWidget *h = gtk_label_new("Pick Your Glass & Accent Style");
    gtk_widget_set_halign(h, GTK_ALIGN_START);
    gtk_widget_add_css_class(h, "welcome-heading");

    GtkWidget *sub = gtk_label_new("Switch between Obsidian Dark and Frosted Alabaster Light presets — changes apply everywhere immediately.");
    gtk_widget_set_halign(sub, GTK_ALIGN_START);
    gtk_label_set_wrap(GTK_LABEL(sub), TRUE);
    gtk_widget_add_css_class(sub, "welcome-lead");

    gtk_box_append(GTK_BOX(page), h);
    gtk_box_append(GTK_BOX(page), sub);

    static ThemePresetItem presets[6];
    presets[0] = (ThemePresetItem){state, FALSE, "Obsidian Warm Amber (Dark)", "#FF7E5F", "#FEB47B", "#FF512F"};
    presets[1] = (ThemePresetItem){state, FALSE, "Obsidian Arctic Cyan (Dark)", "#00D2FF", "#3A7BD5", "#0082C8"};
    presets[2] = (ThemePresetItem){state, FALSE, "Obsidian Emerald Mint (Dark)", "#11998E", "#38EF7D", "#0F9B0F"};
    presets[3] = (ThemePresetItem){state, FALSE, "Obsidian Royal Violet (Dark)", "#8E2DE2", "#C471ED", "#4A00E0"};
    presets[4] = (ThemePresetItem){state, TRUE,  "Frosted Alabaster Amber (Light)", "#F26419", "#F6AE2D", "#D94E1F"};
    presets[5] = (ThemePresetItem){state, TRUE,  "Frosted Alabaster Ocean (Light)", "#0077B6", "#00B4D8", "#023E8A"};

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);

    for (int i = 0; i < 6; i++)
    {
        GtkWidget *btn = gtk_button_new_with_label(presets[i].label);
        gtk_widget_add_css_class(btn, "welcome-preset-btn");
        g_signal_connect(btn, "clicked", G_CALLBACK(on_theme_preset_clicked), &presets[i]);
        gtk_grid_attach(GTK_GRID(grid), btn, i % 2, i / 2, 1, 1);
    }
    gtk_box_append(GTK_BOX(page), grid);

    GtkWidget *st_lbl = gtk_label_new("Tip: Fine-tune blur radius and corner curves anytime in Blurred Control Center.");
    gtk_widget_set_halign(st_lbl, GTK_ALIGN_START);
    gtk_widget_add_css_class(st_lbl, "welcome-accent-note");
    gtk_box_append(GTK_BOX(page), st_lbl);
    state->theme_status_lbl = st_lbl;

    GtkWidget *sw_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    GtkWidget *sw_v = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_hexpand(sw_v, TRUE);
    GtkWidget *sw_t = gtk_label_new("Show Welcome Screen on Startup");
    gtk_widget_set_halign(sw_t, GTK_ALIGN_START);
    gtk_widget_add_css_class(sw_t, "welcome-card-title");
    GtkWidget *sw_s = gtk_label_new("Open this guide automatically when logging into Wayfire");
    gtk_widget_set_halign(sw_s, GTK_ALIGN_START);
    gtk_widget_add_css_class(sw_s, "welcome-card-sub");
    gtk_box_append(GTK_BOX(sw_v), sw_t);
    gtk_box_append(GTK_BOX(sw_v), sw_s);

    GtkWidget *sw = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(sw), state->show_on_startup);
    gtk_widget_set_valign(sw, GTK_ALIGN_CENTER);
    g_signal_connect(sw, "notify::active", G_CALLBACK(on_startup_switch_changed), state);
    state->startup_switch = sw;

    gtk_box_append(GTK_BOX(sw_row), sw_v);
    gtk_box_append(GTK_BOX(sw_row), sw);
    gtk_box_append(GTK_BOX(page), wrap_in_frosted_card(sw_row));

    return page;
}

static void sync_wizard_navigation(WelcomeState *state)
{
    if (!state)
        return;

    const char *names[WELCOME_PAGES] = {"step1", "step2", "step3", "step4"};
    gtk_stack_set_visible_child_name(GTK_STACK(state->stack), names[state->current_page]);

    for (int i = 0; i < WELCOME_PAGES; i++)
    {
        if (!state->step_dots[i])
            continue;
        if (i == state->current_page)
            gtk_widget_add_css_class(state->step_dots[i], "active");
        else
            gtk_widget_remove_css_class(state->step_dots[i], "active");
    }

    if (state->step_label)
    {
        char *txt = g_strdup_printf("Step %d of %d", state->current_page + 1, WELCOME_PAGES);
        gtk_label_set_text(GTK_LABEL(state->step_label), txt);
        g_free(txt);
    }

    if (state->prev_btn)
        gtk_widget_set_visible(state->prev_btn, state->current_page > 0);

    if (state->next_btn)
    {
        gtk_button_set_label(GTK_BUTTON(state->next_btn),
                             (state->current_page == WELCOME_PAGES - 1) ? "Finish & Close" : "Next  →");
    }
}

static void on_prev_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    WelcomeState *state = (WelcomeState *)user_data;
    if (state && state->current_page > 0)
    {
        state->current_page--;
        sync_wizard_navigation(state);
    }
}

static void on_next_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    WelcomeState *state = (WelcomeState *)user_data;
    if (!state)
        return;
    if (state->current_page < WELCOME_PAGES - 1)
    {
        state->current_page++;
        sync_wizard_navigation(state);
    }
    else if (state->window)
    {
        gtk_window_destroy(GTK_WINDOW(state->window));
    }
}

static void on_min_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    WelcomeState *state = (WelcomeState *)user_data;
    if (state && state->window)
        gtk_window_minimize(GTK_WINDOW(state->window));
}

static void on_close_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    WelcomeState *state = (WelcomeState *)user_data;
    if (state && state->window)
        gtk_window_destroy(GTK_WINDOW(state->window));
}

GtkWidget *build_welcome_step_pages(WelcomeState *state)
{
    GtkWidget *stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);

gtk_stack_set_transition_duration(GTK_STACK(stack), 220);
gtk_widget_set_vexpand(stack, TRUE);
gtk_stack_add_named(GTK_STACK(stack), build_step_1_welcome(), "step1");
gtk_stack_add_named(GTK_STACK(stack), build_step_2_blueprint(), "step2");
gtk_stack_add_named(GTK_STACK(stack), build_step_3_tools(), "step3");
gtk_stack_add_named(GTK_STACK(stack), build_step_4_theme_and_finish(state), "step4");
state->stack = stack;
return stack;
}
static void load_welcome_css(void)
{
GtkCssProvider *provider = gtk_css_provider_new();
if (g_file_test("src/welcome.css", G_FILE_TEST_EXISTS))
gtk_css_provider_load_from_path(provider, "src/welcome.css");
else if (g_file_test(DATADIR "/welcome.css", G_FILE_TEST_EXISTS))
gtk_css_provider_load_from_path(provider, DATADIR "/welcome.css");
gtk_style_context_add_provider_for_display(
gdk_display_get_default(),
GTK_STYLE_PROVIDER(provider),
GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
g_object_unref(provider);
}
void activate_welcome(GtkApplication *app, gpointer user_data)
{
(void)user_data;
load_welcome_css();
WelcomeState *state = g_new0(WelcomeState, 1);
state->app = app;
state->current_page = 0;
state->show_on_startup = welcome_load_show_on_startup();
g_object_set_data_full(G_OBJECT(app), "welcome-state", state, g_free);
GtkWidget *win = gtk_application_window_new(app);
gtk_window_set_title(GTK_WINDOW(win), "Welcome to Blurred Desktop");
gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
gtk_window_set_resizable(GTK_WINDOW(win), FALSE);
gtk_window_set_default_size(GTK_WINDOW(win), 840, 620);
gtk_widget_set_size_request(win, 840, 620);
gtk_widget_add_css_class(win, "blurred-welcome-window");
state->window = win;
GtkWidget *overlay = gtk_overlay_new();
GtkWidget *bg = gtk_drawing_area_new();
gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(bg), on_draw_welcome_surface, NULL, NULL);
blurred_theme_register_canvas(bg);
gtk_overlay_set_child(GTK_OVERLAY(overlay), bg);
state->bg_canvas = bg;
GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
gtk_widget_add_css_class(root, "welcome-root-box");
GtkWidget *wh = gtk_window_handle_new();
GtkWidget *top_bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
GtkWidget *badge = gtk_label_new("BLURRED DESKTOP SUITE");
gtk_widget_add_css_class(badge, "welcome-brand-badge");
gtk_widget_set_halign(badge, GTK_ALIGN_START);
gtk_widget_set_hexpand(badge, TRUE);
GtkWidget *step_lbl = gtk_label_new("Step 1 of 4");
gtk_widget_add_css_class(step_lbl, "welcome-step-meta");
state->step_label = step_lbl;
GtkWidget *win_ctrl = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
gtk_widget_set_valign(win_ctrl, GTK_ALIGN_CENTER);
gtk_widget_set_margin_start(win_ctrl, 6);
gtk_widget_add_css_class(win_ctrl, "welcome-win-ctrl");
GtkWidget *min_btn = gtk_button_new_from_icon_name("window-minimize-symbolic");
gtk_widget_add_css_class(min_btn, "welcome-win-btn");
g_signal_connect(min_btn, "clicked", G_CALLBACK(on_min_clicked), state);
GtkWidget *close_btn = gtk_button_new_from_icon_name("window-close-symbolic");
gtk_widget_add_css_class(close_btn, "welcome-win-btn");
g_signal_connect(close_btn, "clicked", G_CALLBACK(on_close_clicked), state);
gtk_box_append(GTK_BOX(win_ctrl), min_btn);
gtk_box_append(GTK_BOX(win_ctrl), close_btn);
gtk_box_append(GTK_BOX(top_bar), badge);
gtk_box_append(GTK_BOX(top_bar), step_lbl);
gtk_box_append(GTK_BOX(top_bar), win_ctrl);
gtk_window_handle_set_child(GTK_WINDOW_HANDLE(wh), top_bar);
gtk_box_append(GTK_BOX(root), wh);
gtk_box_append(GTK_BOX(root), build_welcome_step_pages(state));
GtkWidget *footer = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
GtkWidget *prev_btn = gtk_button_new_with_label("←  Back");
gtk_widget_add_css_class(prev_btn, "welcome-nav-btn");
g_signal_connect(prev_btn, "clicked", G_CALLBACK(on_prev_clicked), state);
state->prev_btn = prev_btn;
GtkWidget *dots_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
gtk_widget_set_hexpand(dots_box, TRUE);
gtk_widget_set_halign(dots_box, GTK_ALIGN_CENTER);
gtk_widget_set_valign(dots_box, GTK_ALIGN_CENTER);
for (int i = 0; i < WELCOME_PAGES; i++)
{
GtkWidget *dot = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
gtk_widget_add_css_class(dot, "welcome-step-dot");
gtk_widget_set_size_request(dot, 22, 6);
state->step_dots[i] = dot;
gtk_box_append(GTK_BOX(dots_box), dot);
}
GtkWidget *next_btn = gtk_button_new_with_label("Next  →");
gtk_widget_add_css_class(next_btn, "welcome-primary-btn");
g_signal_connect(next_btn, "clicked", G_CALLBACK(on_next_clicked), state);
state->next_btn = next_btn;
gtk_box_append(GTK_BOX(footer), prev_btn);
gtk_box_append(GTK_BOX(footer), dots_box);
gtk_box_append(GTK_BOX(footer), next_btn);
gtk_box_append(GTK_BOX(root), footer);
gtk_overlay_add_overlay(GTK_OVERLAY(overlay), root);
gtk_overlay_set_measure_overlay(GTK_OVERLAY(overlay), root, TRUE);
gtk_window_set_child(GTK_WINDOW(win), overlay);
sync_wizard_navigation(state);
gtk_window_present(GTK_WINDOW(win));
}
