#include "welcome.h"

static char *get_welcome_ini_path(void)
{
    char *dir = g_build_filename(g_get_user_config_dir(), "blurred", NULL);
    g_mkdir_with_parents(dir, 0755);
    char *path = g_build_filename(dir, "welcome.ini", NULL);
    g_free(dir);
    return path;
}

gboolean welcome_load_show_on_startup(void)
{
    gboolean enabled = TRUE;
    char *path = get_welcome_ini_path();
    GKeyFile *kf = g_key_file_new();
    if (g_key_file_load_from_file(kf, path, G_KEY_FILE_NONE, NULL))
    {
        if (g_key_file_has_key(kf, "Welcome", "show_on_startup", NULL))
            enabled = g_key_file_get_boolean(kf, "Welcome", "show_on_startup", NULL);
    }
    g_key_file_free(kf);
    g_free(path);
    return enabled;
}

void welcome_save_show_on_startup(gboolean enabled)
{
    char *path = get_welcome_ini_path();
    GKeyFile *kf = g_key_file_new();
    g_key_file_load_from_file(kf, path, G_KEY_FILE_KEEP_COMMENTS, NULL);
    g_key_file_set_boolean(kf, "Welcome", "show_on_startup", enabled);
    g_key_file_save_to_file(kf, path, NULL);
    g_key_file_free(kf);
    g_free(path);
}

void welcome_apply_theme_preset(gboolean is_light,
                                const char *start_hex,
                                const char *mid_hex,
                                const char *end_hex)
{
    char *dir = g_build_filename(g_get_user_config_dir(), "blurred", NULL);
    g_mkdir_with_parents(dir, 0755);
    char *path = g_build_filename(dir, "theme.ini", NULL);
    g_free(dir);

    GKeyFile *kf = g_key_file_new();
    g_key_file_load_from_file(kf, path, G_KEY_FILE_KEEP_COMMENTS, NULL);
    g_key_file_set_string(kf, "Appearance", "mode", is_light ? "light" : "dark");
    g_key_file_set_string(kf, "Appearance", "accent", "custom");
    if (start_hex)
        g_key_file_set_string(kf, "Appearance", "accent_start", start_hex);
    if (mid_hex)
        g_key_file_set_string(kf, "Appearance", "accent_mid", mid_hex);
    if (end_hex)
        g_key_file_set_string(kf, "Appearance", "accent_end", end_hex);

    g_key_file_save_to_file(kf, path, NULL);
    g_key_file_free(kf);
    g_free(path);

    GSettingsSchemaSource *src = g_settings_schema_source_get_default();
    GSettingsSchema *schema = src ? g_settings_schema_source_lookup(src, "org.gnome.desktop.interface", TRUE) : NULL;
    if (schema)
    {
        g_autoptr(GSettings) iface = g_settings_new_full(schema, NULL, NULL);
        if (iface)
            g_settings_set_string(iface, "color-scheme", is_light ? "prefer-light" : "prefer-dark");
        g_settings_schema_unref(schema);
    }
}
