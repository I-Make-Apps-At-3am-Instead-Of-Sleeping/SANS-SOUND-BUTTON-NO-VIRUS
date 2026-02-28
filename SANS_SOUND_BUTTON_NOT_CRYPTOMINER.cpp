#include <gtk/gtk.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WINDOWS 70

static gboolean prank_started = FALSE;

/* Spawn 70 independent popup windows */
static void spawn_popups() {
    GdkDisplay *display = gdk_display_get_default();
    GdkMonitor *monitor = gdk_display_get_primary_monitor(display);

    GdkRectangle geom;
    gdk_monitor_get_geometry(monitor, &geom);

    int sw = geom.width;
    int sh = geom.height;

    for (int i = 0; i < MAX_WINDOWS; i++) {
        GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
        gtk_window_set_title(GTK_WINDOW(win), "LOLLLLLL I GOT YOUR INFO");
        gtk_window_set_default_size(GTK_WINDOW(win), 260, 140);

        int x = rand() % (sw - 260);
        int y = rand() % (sh - 140);
        gtk_window_move(GTK_WINDOW(win), x, y);

        GtkWidget *label = gtk_label_new("Selling data...");
        gtk_container_add(GTK_CONTAINER(win), label);

        gtk_widget_show_all(win);
    }
}

/* Triggered when user types anything */
static void on_text_changed(GtkEditable *editable, gpointer user_data) {
    if (prank_started)
        return;

    prank_started = TRUE;
    gtk_editable_set_editable(editable, FALSE);

    spawn_popups();

    /* Open YouTube */
    system("xdg-open https://youtu.be/-btnaX1A22w >/dev/null 2>&1 &");
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    srand(time(NULL));

    /* Main window */
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Sans Sound Button (Not Malware)");
    gtk_window_set_default_size(GTK_WINDOW(window), 420, 150);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 10);
    gtk_container_add(GTK_CONTAINER(window), box);

    GtkWidget *label = gtk_label_new(
        "Please type your social security number in to continue:"
    );
    gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);

    GtkWidget *entry = gtk_entry_new();
    gtk_box_pack_start(GTK_BOX(box), entry, FALSE, FALSE, 0);

    g_signal_connect(entry, "changed", G_CALLBACK(on_text_changed), NULL);

    gtk_widget_show_all(window);
    gtk_main();
    return 0;
}