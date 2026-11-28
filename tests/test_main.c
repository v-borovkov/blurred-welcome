#include "../src/welcome.h"

static void test_welcome_config_and_theme_preset(void)
{
    welcome_save_show_on_startup(FALSE);
    g_assert_false(welcome_load_show_on_startup());

    welcome_save_show_on_startup(TRUE);
    g_assert_true(welcome_load_show_on_startup());

    welcome_apply_theme_preset(TRUE, "#F26419", "#F6AE2D", "#D94E1F");
    char *ini = g_build_filename(g_get_user_config_dir(), "blurred", "theme.ini", NULL);
    g_assert_true(g_file_test(ini, G_FILE_TEST_EXISTS));
    g_free(ini);
}

static void test_welcome_wizard_and_cairo_render(void)
{
    WelcomeState state;
    memset(&state, 0, sizeof(state));
    state.show_on_startup = TRUE;

    GtkWidget *stack = build_welcome_step_pages(&state);
    g_assert_nonnull(stack);
    g_object_ref_sink(stack);

    cairo_surface_t *surf = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 840, 620);
    cairo_t *cr = cairo_create(surf);
    on_draw_welcome_surface(NULL, cr, 840, 620, NULL);
    on_draw_welcome_card(NULL, cr, 400, 90, NULL);
    g_assert_cmpint(cairo_status(cr), ==, CAIRO_STATUS_SUCCESS);

    cairo_destroy(cr);
    cairo_surface_destroy(surf);
    g_object_unref(stack);
}

int main(int argc, char **argv)
{
    char *tmp_cfg = g_dir_make_tmp("blurred_welcome_test_cfg_XXXXXX", NULL);
    g_setenv("XDG_CONFIG_HOME", tmp_cfg, TRUE);
    g_setenv("GSETTINGS_BACKEND", "memory", TRUE);
    g_setenv("GSK_RENDERER", "cairo", TRUE);
    g_setenv("GTK_A11Y", "none", TRUE);

    g_test_init(&argc, &argv, NULL);
    gtk_init();

    g_test_add_func("/welcome/config_and_theme_preset", test_welcome_config_and_theme_preset);
    g_test_add_func("/welcome/wizard_and_cairo_render", test_welcome_wizard_and_cairo_render);

    return g_test_run();
}
