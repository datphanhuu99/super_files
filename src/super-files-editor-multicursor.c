/* super-files-editor-multicursor.c - multiple cursors for a GtkSourceView */

#include <config.h>
#include "super-files-editor-multicursor.h"
#include <string.h>

typedef struct {
    GtkTextMark *insert;   /* the caret */
    GtkTextMark *bound;    /* the other end of the selection (same place when nothing is selected) */
} Cursor;

struct _SuperFilesEditorMulticursor {
    GObject parent;

    GtkSourceView *view;
    GtkTextBuffer *buffer;
    GList *extra;          /* Cursor*, in the order they were added (last = most recent) */
    gulong draw_id;
};

G_DEFINE_TYPE (SuperFilesEditorMulticursor, super_files_editor_multicursor, G_TYPE_OBJECT)

/* ---- helpers ---- */

static gboolean
editable (SuperFilesEditorMulticursor *mc)
{
    return gtk_text_view_get_editable (GTK_TEXT_VIEW (mc->view));
}

static void
cursor_iters (SuperFilesEditorMulticursor *mc, Cursor *c, GtkTextIter *ins, GtkTextIter *bound)
{
    gtk_text_buffer_get_iter_at_mark (mc->buffer, ins, c->insert);
    gtk_text_buffer_get_iter_at_mark (mc->buffer, bound, c->bound);
}

static Cursor *
cursor_new (SuperFilesEditorMulticursor *mc, const GtkTextIter *ins, const GtkTextIter *bound)
{
    Cursor *c = g_new0 (Cursor, 1);

    /* right gravity: text typed at the cursor ends up before it */
    c->insert = gtk_text_buffer_create_mark (mc->buffer, NULL, ins, FALSE);
    c->bound = gtk_text_buffer_create_mark (mc->buffer, NULL, bound, FALSE);
    return c;
}

static void
cursor_free (SuperFilesEditorMulticursor *mc, Cursor *c)
{
    gtk_text_buffer_delete_mark (mc->buffer, c->insert);
    gtk_text_buffer_delete_mark (mc->buffer, c->bound);
    g_free (c);
}

static void
redraw (SuperFilesEditorMulticursor *mc)
{
    gtk_widget_queue_draw (GTK_WIDGET (mc->view));
}

guint
super_files_editor_multicursor_get_n_cursors (SuperFilesEditorMulticursor *mc)
{
    return 1 + g_list_length (mc->extra);
}

void
super_files_editor_multicursor_clear (SuperFilesEditorMulticursor *mc)
{
    for (GList *l = mc->extra; l != NULL; l = l->next) {
        cursor_free (mc, l->data);
    }
    g_clear_pointer (&mc->extra, g_list_free);
    redraw (mc);
}

typedef struct { GtkTextIter start, end; Cursor *c; } Range;   /* c == NULL: the primary cursor */

static int
range_cmp (gconstpointer a, gconstpointer b)
{
    return gtk_text_iter_compare (&((const Range *) a)->start, &((const Range *) b)->start);
}

/* All cursors (primary first in the array before sorting), as ordered ranges */
static GArray *
collect (SuperFilesEditorMulticursor *mc)
{
    GArray *arr = g_array_new (FALSE, FALSE, sizeof (Range));
    Range r;

    if (!gtk_text_buffer_get_selection_bounds (mc->buffer, &r.start, &r.end)) {
        gtk_text_buffer_get_iter_at_mark (mc->buffer, &r.start, gtk_text_buffer_get_insert (mc->buffer));
        r.end = r.start;
    }
    r.c = NULL;
    g_array_append_val (arr, r);
    for (GList *l = mc->extra; l != NULL; l = l->next) {
        Cursor *c = l->data;
        GtkTextIter i, bd;

        cursor_iters (mc, c, &i, &bd);
        r.c = c;
        r.start = gtk_text_iter_compare (&i, &bd) <= 0 ? i : bd;
        r.end = gtk_text_iter_compare (&i, &bd) <= 0 ? bd : i;
        g_array_append_val (arr, r);
    }
    g_array_sort (arr, range_cmp);
    return arr;
}

/* Drop extra cursors that overlap another cursor (two carets meeting become one) */
static void
normalize (SuperFilesEditorMulticursor *mc)
{
    GArray *arr = collect (mc);
    Range *prev = NULL;

    for (guint i = 0; i < arr->len; i++) {
        Range *r = &g_array_index (arr, Range, i);
        gboolean overlap = FALSE;

        if (prev != NULL) {
            overlap = gtk_text_iter_compare (&r->start, &prev->end) < 0 ||
                      (gtk_text_iter_equal (&r->start, &r->end) && gtk_text_iter_equal (&prev->start, &prev->end) &&
                       gtk_text_iter_equal (&r->start, &prev->start));
        }
        if (overlap) {
            /* the primary cursor always survives */
            Range *victim = r->c != NULL ? r : prev;

            if (victim->c != NULL) {
                mc->extra = g_list_remove (mc->extra, victim->c);
                cursor_free (mc, victim->c);
                victim->c = NULL;     /* already gone: do not touch again */
            }
            if (victim == prev) {
                *prev = *r;
            }
            continue;
        }
        prev = r;
    }
    g_array_free (arr, TRUE);
    redraw (mc);
}

void
super_files_editor_multicursor_add_at (SuperFilesEditorMulticursor *mc, const GtkTextIter *where)
{
    GArray *arr = collect (mc);
    Cursor *c;

    /* clicking on an existing cursor removes it */
    for (guint i = 0; i < arr->len; i++) {
        Range *r = &g_array_index (arr, Range, i);

        if (r->c != NULL && gtk_text_iter_equal (&r->start, where) && gtk_text_iter_equal (&r->end, where)) {
            mc->extra = g_list_remove (mc->extra, r->c);
            cursor_free (mc, r->c);
            g_array_free (arr, TRUE);
            redraw (mc);
            return;
        }
        if (r->c == NULL && gtk_text_iter_equal (&r->start, where) && gtk_text_iter_equal (&r->end, where)) {
            g_array_free (arr, TRUE);
            return;   /* the primary caret is already there */
        }
    }
    g_array_free (arr, TRUE);
    c = cursor_new (mc, where, where);
    mc->extra = g_list_append (mc->extra, c);
    normalize (mc);
}

static void
add_selection (SuperFilesEditorMulticursor *mc, const GtkTextIter *start, const GtkTextIter *end)
{
    Cursor *c = cursor_new (mc, end, start);

    mc->extra = g_list_append (mc->extra, c);
}

/* the range the next Ctrl+D search starts after: the most recently added cursor, else the primary */
static void
last_range (SuperFilesEditorMulticursor *mc, GtkTextIter *start, GtkTextIter *end)
{
    if (mc->extra != NULL) {
        Cursor *c = g_list_last (mc->extra)->data;
        GtkTextIter i, b;

        cursor_iters (mc, c, &i, &b);
        *start = gtk_text_iter_compare (&i, &b) <= 0 ? i : b;
        *end = gtk_text_iter_compare (&i, &b) <= 0 ? b : i;
    } else if (!gtk_text_buffer_get_selection_bounds (mc->buffer, start, end)) {
        gtk_text_buffer_get_iter_at_mark (mc->buffer, start, gtk_text_buffer_get_insert (mc->buffer));
        *end = *start;
    }
}

gboolean
super_files_editor_multicursor_select_next (SuperFilesEditorMulticursor *mc)
{
    GtkTextIter s, e, ms, me, from;
    g_autofree char *needle = NULL;
    GArray *arr;
    gboolean found = FALSE;

    if (!gtk_text_buffer_get_selection_bounds (mc->buffer, &s, &e)) {
        /* first Ctrl+D: select the word under the caret */
        GtkTextIter pos;

        gtk_text_buffer_get_iter_at_mark (mc->buffer, &pos, gtk_text_buffer_get_insert (mc->buffer));
        s = pos;
        e = pos;
        /* only when the caret is in or right next to a word, and the word stays on one line */
        if (!gtk_text_iter_inside_word (&pos) && !gtk_text_iter_ends_word (&pos) && !gtk_text_iter_starts_word (&pos)) {
            return FALSE;
        }
        if (!gtk_text_iter_starts_word (&s)) {
            gtk_text_iter_backward_word_start (&s);
        }
        if (!gtk_text_iter_ends_word (&e)) {
            gtk_text_iter_forward_word_end (&e);
        }
        if (gtk_text_iter_equal (&s, &e) || gtk_text_iter_compare (&s, &pos) > 0 || gtk_text_iter_compare (&e, &pos) < 0 ||
            gtk_text_iter_get_line (&s) != gtk_text_iter_get_line (&e)) {
            return FALSE;
        }
        gtk_text_buffer_select_range (mc->buffer, &s, &e);
        redraw (mc);
        return TRUE;
    }
    needle = gtk_text_iter_get_text (&s, &e);
    if (*needle == '\0') {
        return FALSE;
    }
    last_range (mc, &ms, &from);
    arr = collect (mc);
    /* next occurrence after the last cursor, wrapping around, skipping ones already selected */
    for (int pass = 0; pass < 2 && !found; pass++) {
        GtkTextIter it;

        if (pass == 0) {
            it = from;
        } else {
            gtk_text_buffer_get_start_iter (mc->buffer, &it);
        }
        while (gtk_text_iter_forward_search (&it, needle, 0, &ms, &me, NULL)) {
            gboolean taken = FALSE;

            for (guint i = 0; i < arr->len; i++) {
                Range *r = &g_array_index (arr, Range, i);

                if (gtk_text_iter_equal (&r->start, &ms) && gtk_text_iter_equal (&r->end, &me)) {
                    taken = TRUE;
                    break;
                }
            }
            if (!taken) {
                found = TRUE;
                break;
            }
            it = me;
        }
    }
    g_array_free (arr, TRUE);
    if (found) {
        add_selection (mc, &ms, &me);
        normalize (mc);
        gtk_text_view_scroll_to_iter (GTK_TEXT_VIEW (mc->view), &me, 0.1, FALSE, 0, 0);
    }
    return found;
}

gboolean
super_files_editor_multicursor_add_line (SuperFilesEditorMulticursor *mc, gboolean down)
{
    GtkTextIter pos, t, line_end;
    int line, col, target_line;

    /* from the caret of the most recently added cursor (or the primary one) */
    if (mc->extra != NULL) {
        gtk_text_buffer_get_iter_at_mark (mc->buffer, &pos, ((Cursor *) g_list_last (mc->extra)->data)->insert);
    } else {
        gtk_text_buffer_get_iter_at_mark (mc->buffer, &pos, gtk_text_buffer_get_insert (mc->buffer));
    }
    line = gtk_text_iter_get_line (&pos);
    col = gtk_text_iter_get_line_offset (&pos);
    target_line = down ? line + 1 : line - 1;
    if (target_line < 0 || target_line >= gtk_text_buffer_get_line_count (mc->buffer)) {
        return FALSE;
    }
    gtk_text_buffer_get_iter_at_line (mc->buffer, &t, target_line);
    line_end = t;
    if (!gtk_text_iter_ends_line (&line_end)) {
        gtk_text_iter_forward_to_line_end (&line_end);
    }
    gtk_text_iter_set_line_offset (&t, MIN (col, gtk_text_iter_get_line_offset (&line_end)));   /* shorter line: its end */
    mc->extra = g_list_append (mc->extra, cursor_new (mc, &t, &t));
    normalize (mc);
    return TRUE;
}

/* ---- editing ---- */

/* Run op for every cursor, last position first so earlier offsets stay valid, as one undo step */
typedef void (*CursorOp) (SuperFilesEditorMulticursor *mc, Range *r, gpointer data);

static void
for_each_cursor (SuperFilesEditorMulticursor *mc, CursorOp op, gpointer data)
{
    GArray *arr = collect (mc);
    GPtrArray *marks = g_ptr_array_new ();

    /* ranges are iterators and go stale while editing: keep marks and re-read them */
    for (guint i = 0; i < arr->len; i++) {
        Range *r = &g_array_index (arr, Range, i);
        GtkTextMark *m1, *m2;

        m1 = gtk_text_buffer_create_mark (mc->buffer, NULL, &r->start, FALSE);
        m2 = gtk_text_buffer_create_mark (mc->buffer, NULL, &r->end, FALSE);
        g_ptr_array_add (marks, m1);
        g_ptr_array_add (marks, m2);
    }
    gtk_text_buffer_begin_user_action (mc->buffer);
    for (int i = (int) arr->len - 1; i >= 0; i--) {
        Range *r = &g_array_index (arr, Range, i);

        gtk_text_buffer_get_iter_at_mark (mc->buffer, &r->start, g_ptr_array_index (marks, 2 * i));
        gtk_text_buffer_get_iter_at_mark (mc->buffer, &r->end, g_ptr_array_index (marks, 2 * i + 1));
        op (mc, r, data);
        /* where the cursor ended up */
        if (r->c != NULL) {
            gtk_text_buffer_move_mark (mc->buffer, r->c->insert, &r->start);
            gtk_text_buffer_move_mark (mc->buffer, r->c->bound, &r->start);
        } else {
            gtk_text_buffer_place_cursor (mc->buffer, &r->start);
        }
    }
    gtk_text_buffer_end_user_action (mc->buffer);
    for (guint i = 0; i < marks->len; i++) {
        gtk_text_buffer_delete_mark (mc->buffer, g_ptr_array_index (marks, i));
    }
    g_ptr_array_free (marks, TRUE);
    g_array_free (arr, TRUE);
    normalize (mc);
    gtk_text_view_scroll_mark_onscreen (GTK_TEXT_VIEW (mc->view), gtk_text_buffer_get_insert (mc->buffer));
}

static void
op_insert (SuperFilesEditorMulticursor *mc, Range *r, gpointer data)
{
    const char *text = data;

    if (!gtk_text_iter_equal (&r->start, &r->end)) {
        gtk_text_buffer_delete (mc->buffer, &r->start, &r->end);
    }
    gtk_text_buffer_insert (mc->buffer, &r->start, text, -1);
}

static void
op_backspace (SuperFilesEditorMulticursor *mc, Range *r, gpointer data)
{
    if (!gtk_text_iter_equal (&r->start, &r->end)) {
        gtk_text_buffer_delete (mc->buffer, &r->start, &r->end);
    } else {
        GtkTextIter prev = r->start;

        if (gtk_text_iter_backward_cursor_position (&prev)) {
            gtk_text_buffer_delete (mc->buffer, &prev, &r->start);
        }
    }
}

static void
op_delete (SuperFilesEditorMulticursor *mc, Range *r, gpointer data)
{
    if (!gtk_text_iter_equal (&r->start, &r->end)) {
        gtk_text_buffer_delete (mc->buffer, &r->start, &r->end);
    } else {
        GtkTextIter next = r->start;

        if (gtk_text_iter_forward_cursor_position (&next)) {
            gtk_text_buffer_delete (mc->buffer, &r->start, &next);
        }
    }
}

static void
op_newline (SuperFilesEditorMulticursor *mc, Range *r, gpointer data)
{
    GtkTextIter ls = r->start, p;
    g_autofree char *indent = NULL;
    g_autofree char *text = NULL;

    /* keep the indentation of the line, like the primary cursor does */
    gtk_text_iter_set_line_offset (&ls, 0);
    p = ls;
    while (!gtk_text_iter_equal (&p, &r->start) && (gtk_text_iter_get_char (&p) == ' ' || gtk_text_iter_get_char (&p) == '\t')) {
        gtk_text_iter_forward_char (&p);
    }
    indent = gtk_text_iter_get_text (&ls, &p);
    text = g_strconcat ("\n", indent, NULL);
    op_insert (mc, r, text);
}

void
super_files_editor_multicursor_insert_text (SuperFilesEditorMulticursor *mc, const char *text)
{
    if (editable (mc) && text != NULL && *text != '\0') {
        for_each_cursor (mc, op_insert, (gpointer) text);
    }
}

void
super_files_editor_multicursor_backspace (SuperFilesEditorMulticursor *mc)
{
    if (editable (mc)) {
        for_each_cursor (mc, op_backspace, NULL);
    }
}

void
super_files_editor_multicursor_delete (SuperFilesEditorMulticursor *mc)
{
    if (editable (mc)) {
        for_each_cursor (mc, op_delete, NULL);
    }
}

void
super_files_editor_multicursor_newline (SuperFilesEditorMulticursor *mc)
{
    if (editable (mc)) {
        for_each_cursor (mc, op_newline, NULL);
    }
}

static void
op_move (SuperFilesEditorMulticursor *mc, Range *r, gpointer data)
{
    SuperFilesMulticursorMove how = GPOINTER_TO_INT (data);
    GtkTextIter p;

    /* collapse a selection to the side we move towards, otherwise step */
    switch (how) {
    case SUPER_FILES_MC_MOVE_LEFT:
        p = r->start;
        if (gtk_text_iter_equal (&r->start, &r->end)) {
            gtk_text_iter_backward_cursor_position (&p);
        }
        break;
    case SUPER_FILES_MC_MOVE_RIGHT:
        p = r->end;
        if (gtk_text_iter_equal (&r->start, &r->end)) {
            gtk_text_iter_forward_cursor_position (&p);
        }
        break;
    case SUPER_FILES_MC_MOVE_HOME:
        p = r->start;
        gtk_text_iter_set_line_offset (&p, 0);
        break;
    default:
        p = r->end;
        if (!gtk_text_iter_ends_line (&p)) {
            gtk_text_iter_forward_to_line_end (&p);
        }
        break;
    }
    r->start = p;
    r->end = p;
}

void
super_files_editor_multicursor_move (SuperFilesEditorMulticursor *mc, SuperFilesMulticursorMove how)
{
    /* moving is not an edit: no user action needed, but reuse the same walk */
    for_each_cursor (mc, op_move, GINT_TO_POINTER (how));
}

/* ---- events ---- */

static void
paste_received_cb (GtkClipboard *clipboard, const char *text, gpointer user_data)
{
    SuperFilesEditorMulticursor *mc = user_data;

    super_files_editor_multicursor_insert_text (mc, text);
    g_object_unref (mc);
}

gboolean
super_files_editor_multicursor_handle_key (SuperFilesEditorMulticursor *mc, GdkEventKey *event)
{
    guint state = event->state & gtk_accelerator_get_default_mod_mask ();
    gboolean multi = mc->extra != NULL;
    guint kv = event->keyval;

    if (state == GDK_CONTROL_MASK && (kv == GDK_KEY_d || kv == GDK_KEY_D)) {
        super_files_editor_multicursor_select_next (mc);
        return TRUE;          /* Ctrl+D is "Add Bookmark" in the window: never when typing here */
    }
    if (state == (GDK_MOD1_MASK | GDK_SHIFT_MASK) && (kv == GDK_KEY_Up || kv == GDK_KEY_Down)) {
        super_files_editor_multicursor_add_line (mc, kv == GDK_KEY_Down);
        return TRUE;
    }
    if (!multi) {
        return FALSE;
    }
    if ((state == GDK_CONTROL_MASK && (kv == GDK_KEY_z || kv == GDK_KEY_Z || kv == GDK_KEY_y || kv == GDK_KEY_Y)) ||
        (state == (GDK_CONTROL_MASK | GDK_SHIFT_MASK) && (kv == GDK_KEY_z || kv == GDK_KEY_Z))) {
        super_files_editor_multicursor_clear (mc);   /* undo/redo restore one cursor only: drop the others, then let it run */
        return FALSE;
    }
    if (state == 0 && kv == GDK_KEY_Escape) {
        super_files_editor_multicursor_clear (mc);
        return TRUE;
    }
    if (state == GDK_CONTROL_MASK && (kv == GDK_KEY_v || kv == GDK_KEY_V)) {
        if (editable (mc)) {
            gtk_clipboard_request_text (gtk_widget_get_clipboard (GTK_WIDGET (mc->view), GDK_SELECTION_CLIPBOARD),
                                        paste_received_cb, g_object_ref (mc));
        }
        return TRUE;
    }
    if (state == 0 || state == GDK_SHIFT_MASK) {
        switch (kv) {
        case GDK_KEY_BackSpace:
            super_files_editor_multicursor_backspace (mc);
            return TRUE;
        case GDK_KEY_Delete:
        case GDK_KEY_KP_Delete:
            super_files_editor_multicursor_delete (mc);
            return TRUE;
        case GDK_KEY_Return:
        case GDK_KEY_KP_Enter:
            super_files_editor_multicursor_newline (mc);
            return TRUE;
        case GDK_KEY_Left:
        case GDK_KEY_KP_Left:
            if (state == 0) { super_files_editor_multicursor_move (mc, SUPER_FILES_MC_MOVE_LEFT); return TRUE; }
            break;
        case GDK_KEY_Right:
        case GDK_KEY_KP_Right:
            if (state == 0) { super_files_editor_multicursor_move (mc, SUPER_FILES_MC_MOVE_RIGHT); return TRUE; }
            break;
        case GDK_KEY_Home:
            if (state == 0) { super_files_editor_multicursor_move (mc, SUPER_FILES_MC_MOVE_HOME); return TRUE; }
            break;
        case GDK_KEY_End:
            if (state == 0) { super_files_editor_multicursor_move (mc, SUPER_FILES_MC_MOVE_END); return TRUE; }
            break;
        case GDK_KEY_Up:
        case GDK_KEY_Down:
        case GDK_KEY_Page_Up:
        case GDK_KEY_Page_Down:
            super_files_editor_multicursor_clear (mc);   /* vertical movement is not supported: back to one cursor */
            return FALSE;
        default:
            break;
        }
        /* printable text */
        {
            gunichar ch = gdk_keyval_to_unicode (kv);

            if (ch != 0 && !g_unichar_iscntrl (ch)) {
                char buf[8] = { 0 };

                g_unichar_to_utf8 (ch, buf);
                super_files_editor_multicursor_insert_text (mc, buf);
                return TRUE;
            }
            if (kv == GDK_KEY_Tab) {
                super_files_editor_multicursor_insert_text (mc, "\t");
                return TRUE;
            }
        }
    }
    return FALSE;
}

gboolean
super_files_editor_multicursor_handle_button (SuperFilesEditorMulticursor *mc, GdkEventButton *event)
{
    guint state = event->state & gtk_accelerator_get_default_mod_mask ();

    if (event->type != GDK_BUTTON_PRESS || event->button != 1) {
        return FALSE;
    }
    if (state == GDK_CONTROL_MASK) {
        GtkTextIter where;
        int bx, by;

        gtk_text_view_window_to_buffer_coords (GTK_TEXT_VIEW (mc->view), GTK_TEXT_WINDOW_TEXT,
                                               (int) event->x, (int) event->y, &bx, &by);
        gtk_text_view_get_iter_at_location (GTK_TEXT_VIEW (mc->view), &where, bx, by);
        super_files_editor_multicursor_add_at (mc, &where);
        return TRUE;
    }
    if (mc->extra != NULL) {
        super_files_editor_multicursor_clear (mc);   /* a plain click goes back to one cursor */
    }
    return FALSE;
}

/* ---- drawing ---- */

static gboolean
view_draw_after_cb (GtkWidget *widget, cairo_t *cr, gpointer user_data)
{
    SuperFilesEditorMulticursor *mc = user_data;
    GtkTextView *tv = GTK_TEXT_VIEW (widget);
    GdkWindow *win = gtk_text_view_get_window (tv, GTK_TEXT_WINDOW_TEXT);
    GtkStyleContext *ctx = gtk_widget_get_style_context (widget);
    GdkRGBA fg, sel;
    int wx, wy;

    if (mc->extra == NULL || win == NULL || !gtk_cairo_should_draw_window (cr, win)) {
        return FALSE;
    }
    gtk_style_context_get_color (ctx, GTK_STATE_FLAG_NORMAL, &fg);
    sel = fg;
    sel.alpha = 0.3;

    cairo_save (cr);
    gtk_cairo_transform_to_window (cr, widget, win);
    for (GList *l = mc->extra; l != NULL; l = l->next) {
        Cursor *c = l->data;
        GtkTextIter i, b, s, e;
        GdkRectangle r;

        cursor_iters (mc, c, &i, &b);
        s = gtk_text_iter_compare (&i, &b) <= 0 ? i : b;
        e = gtk_text_iter_compare (&i, &b) <= 0 ? b : i;
        if (!gtk_text_iter_equal (&s, &e)) {          /* the selection, line by line */
            GtkTextIter ls = s;

            gdk_cairo_set_source_rgba (cr, &sel);
            while (gtk_text_iter_compare (&ls, &e) < 0) {
                GtkTextIter le = ls;
                GdkRectangle r1, r2;

                if (!gtk_text_iter_ends_line (&le)) {
                    gtk_text_iter_forward_to_line_end (&le);
                }
                if (gtk_text_iter_compare (&le, &e) > 0) {
                    le = e;
                }
                gtk_text_view_get_iter_location (tv, &ls, &r1);
                gtk_text_view_get_iter_location (tv, &le, &r2);
                gtk_text_view_buffer_to_window_coords (tv, GTK_TEXT_WINDOW_TEXT, r1.x, r1.y, &wx, &wy);
                cairo_rectangle (cr, wx, wy, MAX (r2.x - r1.x, 4), r1.height);
                cairo_fill (cr);
                if (!gtk_text_iter_forward_line (&ls)) {
                    break;
                }
            }
        }
        gtk_text_view_get_iter_location (tv, &i, &r);
        gtk_text_view_buffer_to_window_coords (tv, GTK_TEXT_WINDOW_TEXT, r.x, r.y, &wx, &wy);
        gdk_cairo_set_source_rgba (cr, &fg);
        cairo_rectangle (cr, wx, wy, 2, r.height);      /* the extra caret */
        cairo_fill (cr);
    }
    cairo_restore (cr);
    return FALSE;
}

/* ---- object ---- */

static void
super_files_editor_multicursor_dispose (GObject *object)
{
    SuperFilesEditorMulticursor *mc = SUPER_FILES_EDITOR_MULTICURSOR (object);

    if (mc->view != NULL) {
        for (GList *l = mc->extra; l != NULL; l = l->next) {
            cursor_free (mc, l->data);
        }
        g_clear_pointer (&mc->extra, g_list_free);
        g_clear_object (&mc->buffer);
        mc->view = NULL;
    }
    G_OBJECT_CLASS (super_files_editor_multicursor_parent_class)->dispose (object);
}

static void
super_files_editor_multicursor_class_init (SuperFilesEditorMulticursorClass *klass)
{
    G_OBJECT_CLASS (klass)->dispose = super_files_editor_multicursor_dispose;
}

static void
super_files_editor_multicursor_init (SuperFilesEditorMulticursor *mc)
{
}

SuperFilesEditorMulticursor *
super_files_editor_multicursor_new (GtkSourceView *view)
{
    SuperFilesEditorMulticursor *mc = g_object_new (SUPER_FILES_TYPE_EDITOR_MULTICURSOR, NULL);

    mc->view = view;
    mc->buffer = g_object_ref (gtk_text_view_get_buffer (GTK_TEXT_VIEW (view)));
    mc->draw_id = g_signal_connect_after (view, "draw", G_CALLBACK (view_draw_after_cb), mc);
    /* the multi-cursor lives and dies with the view */
    g_object_set_data_full (G_OBJECT (view), "sf-multicursor", mc, g_object_unref);
    return mc;
}
