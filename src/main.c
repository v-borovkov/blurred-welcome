#include "welcome.h"

#ifndef UNIT_TEST
static int on_command_line(GApplication *app, GApplicationCommandLine *cmdline, gpointer user_data)
{
    (void)user_data;
    int argc = 0;
    char **argv = g_application_command_line_get_arguments(cmdline, &argc);

    gboolean autostart = FALSE;
    for (int i = 1; i < argc; i++)
    {
        if (g_strcmp0(argv[i], "--autostart") == 0)
        {
            autostart = TRUE;
            break;
        }
    }
    g_strfreev(argv);

    if (autostart && !welcome_load_show_on_startup())
        return 0;

    g_application_activate(app);
    return 0;
}

int main(int argc, char **argv)
{
    g_setenv("GSK_RENDERER", "gl", FALSE);
    g_setenv("GTK_A11Y", "none", FALSE);

    GtkApplication *app = gtk_application_new("com.github.blurredwelcome",
                                              G_APPLICATION_HANDLES_COMMAND_LINE);
    g_signal_connect(app, "activate", G_CALLBACK(activate_welcome), NULL);
    g_signal_connect(app, "command-line", G_CALLBACK(on_command_line), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
#endif
