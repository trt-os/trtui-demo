// trtui-demo: a tour of the toolkit (trtui), in the spirit of adwaita-demo. A sidebar picks a page; each page shows some widgets
// at work: labels and buttons, checkboxes, text input and progress bars, a scroll box, overlapping widgets and theming.
// Needs trtos_wm (run alone it exits 1). Everything is built once at start; switching pages only hides and shows boxes.
#include "trtos_trtui.h"
#include "trtos_gfx.h"

enum { P_BASICS, P_INPUT, P_SCROLL, P_OVERLAP, P_STYLE, PAGES };
static const char *const page_names[PAGES] = {"BASICS", "INPUT", "SCROLL", "OVERLAP", "STYLE"};
static trtos_trtui_widget *page[PAGES], *nav[PAGES];
static int page_index[PAGES] = {0, 1, 2, 3, 4};      // the click callbacks' user pointers point into this

// The window is 480x300, which at the default unit is 160x100 units: after the sidebar a page has room for about 16 characters
// per line, so every text here is short. set_text2 puts "PREFIX" + (at most max characters of) text into a widget's text.
static void set_text2(trtos_trtui_widget *w, const char *prefix, const char *text, int max) {
    char buf[TRTOS_TRTUI_TEXT];
    int i = 0;
    for (; prefix[i] && i < TRTOS_TRTUI_TEXT - 1; i++) buf[i] = prefix[i];
    for (int j = 0; text[j] && j < max && i < TRTOS_TRTUI_TEXT - 1; j++, i++) buf[i] = text[j];
    buf[i] = 0;
    trtos_trtui_set_text(w, buf);
}
static void set_number(trtos_trtui_widget *w, const char *prefix, int n) {
    char digits[12];
    int len = 0;
    if (n == 0) digits[len++] = '0';
    for (; n > 0; n /= 10) digits[len++] = (char)('0' + n % 10);
    char text[12];
    for (int i = 0; i < len; i++) text[i] = digits[len - 1 - i];
    text[len] = 0;
    set_text2(w, prefix, text, 12);
}

// ---- sidebar ----
static void show_page(int index) {
    for (int i = 0; i < PAGES; i++) {
        trtos_trtui_set_hidden(page[i], i != index);
        trtos_trtui_set_active(nav[i], i == index);   // the selected entry is drawn darker, like a tab
    }
}
static void on_nav(trtos_trtui_widget *button, void *user) { show_page(*(int *)user); }

// ---- basics: labels, buttons, checkboxes, separators ----
static trtos_trtui_widget *basics_title, *basics_count, *basics_state;
static int clicks;
static void on_count(trtos_trtui_widget *button, void *user) { set_number(basics_count, "CLICKS: ", ++clicks); }
static void on_enable(trtos_trtui_widget *box, void *user) { set_text2(basics_state, "ENABLED: ", trtos_trtui_get_checked(box) ? "YES" : "NO", 3); }
static void on_hide_title(trtos_trtui_widget *box, void *user) { trtos_trtui_set_hidden(basics_title, trtos_trtui_get_checked(box)); }
static void build_basics(trtos_trtui_widget *p) {
    basics_title = trtos_trtui_label(p, "TRTUI", 2);
    trtos_trtui_label(p, "WIDGET TOUR", 1);
    trtos_trtui_separator(p);
    basics_count = trtos_trtui_label(p, "CLICKS: 0", 1);
    trtos_trtui_button(p, "CLICK ME", on_count, 0);
    trtos_trtui_checkbox(p, "ENABLE", on_enable, 0);
    basics_state = trtos_trtui_label(p, "ENABLED: NO", 1);
    trtos_trtui_checkbox(p, "HIDE TITLE", on_hide_title, 0);
}

// ---- input: text input, progress bar ----
static trtos_trtui_widget *input_field, *input_echo, *input_bar;
static int percent = 40;
static void on_enter(trtos_trtui_widget *field, void *user) { set_text2(input_echo, "GOT: ", trtos_trtui_get_text(field), 11); }
static void on_step(trtos_trtui_widget *button, void *user) {
    percent += (int)(long)user;
    percent = percent < 0 ? 0 : percent > 100 ? 100 : percent;
    trtos_trtui_set_progress(input_bar, percent);       // repaints only the bar
}
static void on_clear(trtos_trtui_widget *button, void *user) {
    trtos_trtui_set_text(input_field, "");
    trtos_trtui_set_text(input_echo, "GOT: ");
}
static void build_input(trtos_trtui_widget *p) {
    trtos_trtui_set_layout(p, 0, TRTOS_TRTUI_CENTER, 1);   // the input and the bar grow to the width of the page
    trtos_trtui_label(p, "TYPE + ENTER", 1);
    input_field = trtos_trtui_input(p, "HELLO", on_enter, 0);
    input_echo = trtos_trtui_label(p, "GOT: ", 1);
    trtos_trtui_button(p, "CLEAR", on_clear, 0);
    trtos_trtui_separator(p);
    input_bar = trtos_trtui_progress(p, percent);
    trtos_trtui_widget *row = trtos_trtui_box(p, 1);
    trtos_trtui_button(row, "LESS", on_step, (void *)(long)-10);
    trtos_trtui_button(row, "MORE", on_step, (void *)(long)10);
}

// ---- scroll: a box with more rows than fit ----
#define ROWS 12
static trtos_trtui_widget *scroll_hint;
static int row_index[ROWS];
static void on_row(trtos_trtui_widget *button, void *user) { set_number(scroll_hint, "ROW CLICKED: ", *(int *)user); }
static void build_scroll(trtos_trtui_widget *p) {
    scroll_hint = trtos_trtui_label(p, "UP/DOWN/DRAG", 1);
    trtos_trtui_widget *box = trtos_trtui_scroll(p, 60, 56);
    trtos_trtui_set_layout(box, 0, TRTOS_TRTUI_START, 1);   // every row as wide as the box
    for (int i = 0; i < ROWS; i++) {
        char text[16] = "ROW ";
        int n = 4;
        if (i + 1 >= 10) text[n++] = (char)('0' + (i + 1) / 10);
        text[n++] = (char)('0' + (i + 1) % 10);
        text[n] = 0;
        row_index[i] = i + 1;
        trtos_trtui_button(box, text, on_row, &row_index[i]);
    }
}

// ---- overlap: a dialog drawn over a button ----
static trtos_trtui_widget *dialog, *behind_label;
static int behind_clicks;
static void on_open(trtos_trtui_widget *button, void *user) { trtos_trtui_set_hidden(dialog, 0); }
static void on_close(trtos_trtui_widget *button, void *user) { trtos_trtui_set_hidden(dialog, 1); }
static void on_behind(trtos_trtui_widget *button, void *user) { set_number(behind_label, "BEHIND: ", ++behind_clicks); }
static void build_overlap(trtos_trtui_widget *p) {
    trtos_trtui_label(p, "DIALOG ON TOP", 1);
    trtos_trtui_button(p, "OPEN DIALOG", on_open, 0);
    behind_label = trtos_trtui_label(p, "BEHIND: 0", 1);
    trtos_trtui_widget *stack = trtos_trtui_stack(p);       // a box has no background of its own: the dialog's button is as tall and wider than what is behind it, so it covers it
    trtos_trtui_button(stack, "I AM BEHIND", on_behind, 0);
    dialog = trtos_trtui_box(stack, 0);                 // created later, so it is on top
    trtos_trtui_button(dialog, "  CLOSE ME  ", on_close, 0);
    trtos_trtui_set_hidden(dialog, 1);
}

// ---- style: theming and box layout ----
struct theme { uint32_t bg, text, button, hot, down, active, ring, track, sep; };
static const struct theme themes[3] = {
    {TRTOS_GFX_RGB(24, 28, 40), TRTOS_GFX_RGB(255, 255, 255), TRTOS_GFX_RGB(70, 110, 190), TRTOS_GFX_RGB(100, 140, 220), TRTOS_GFX_RGB(40, 70, 140),
     TRTOS_GFX_RGB(34, 56, 112), TRTOS_GFX_RGB(240, 200, 60), TRTOS_GFX_RGB(50, 58, 82), TRTOS_GFX_RGB(80, 90, 120)},     // the toolkit's own look
    {TRTOS_GFX_RGB(235, 235, 240), TRTOS_GFX_RGB(20, 20, 30), TRTOS_GFX_RGB(150, 175, 225), TRTOS_GFX_RGB(120, 150, 210), TRTOS_GFX_RGB(90, 120, 180),
     TRTOS_GFX_RGB(110, 135, 190), TRTOS_GFX_RGB(220, 120, 20), TRTOS_GFX_RGB(205, 210, 225), TRTOS_GFX_RGB(160, 165, 185)},
    {TRTOS_GFX_RGB(16, 32, 24), TRTOS_GFX_RGB(230, 255, 235), TRTOS_GFX_RGB(40, 120, 80), TRTOS_GFX_RGB(60, 150, 100), TRTOS_GFX_RGB(25, 85, 55),
     TRTOS_GFX_RGB(20, 70, 45), TRTOS_GFX_RGB(240, 220, 90), TRTOS_GFX_RGB(30, 55, 42), TRTOS_GFX_RGB(60, 100, 80)},
};
static int theme_index[3] = {0, 1, 2};
static void on_theme(trtos_trtui_widget *button, void *user) {
    const struct theme *t = &themes[*(int *)user];
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_BG, t->bg);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_TEXT, t->text);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_BUTTON, t->button);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_BUTTON_HOT, t->hot);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_BUTTON_DOWN, t->down);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_BUTTON_ACTIVE, t->active);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_RING, t->ring);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_TRACK, t->track);
    trtos_trtui_set_color(TRTOS_TRTUI_COLOR_SEPARATOR, t->sep);
}
static void build_style(trtos_trtui_widget *p) {
    trtos_trtui_label(p, "THEME", 1);
    trtos_trtui_widget *row = trtos_trtui_box(p, 1);
    trtos_trtui_button(row, "DARK", on_theme, &theme_index[0]);
    trtos_trtui_button(row, "DAY", on_theme, &theme_index[1]);
    trtos_trtui_button(row, "MINT", on_theme, &theme_index[2]);
    trtos_trtui_separator(p);
    trtos_trtui_label(p, "ONE WIDTH", 1);
    trtos_trtui_widget *col = trtos_trtui_box(p, 0);
    trtos_trtui_set_layout(col, 0, TRTOS_TRTUI_CENTER, 1);
    trtos_trtui_button(col, "SHORT", 0, 0);
    trtos_trtui_button(col, "LONGER BUTTON", 0, 0);
}

__attribute__((export_name("trtos_start")))
void trtos_start(void) {
    if (trtos_trtui_open() < 0) SYS(exit, 1, 0, 0);
    trtos_trtui_widget *root = trtos_trtui_root();
    trtos_trtui_set_layout(root, 1, TRTOS_TRTUI_START, 1);          // sidebar on the left, pages next to it, both full height
    trtos_trtui_widget *side = trtos_trtui_box(root, 0);
    trtos_trtui_set_layout(side, 0, TRTOS_TRTUI_START, 1);          // entries as wide as the widest
    for (int i = 0; i < PAGES; i++) nav[i] = trtos_trtui_button(side, page_names[i], on_nav, &page_index[i]);
    trtos_trtui_widget *pages = trtos_trtui_stack(root);            // the pages overlap; all but one are hidden
    trtos_trtui_set_layout(pages, 0, TRTOS_TRTUI_START, 0);
    for (int i = 0; i < PAGES; i++) page[i] = trtos_trtui_box(pages, 0);
    build_basics(page[P_BASICS]);
    build_input(page[P_INPUT]);
    build_scroll(page[P_SCROLL]);
    build_overlap(page[P_OVERLAP]);
    build_style(page[P_STYLE]);
    show_page(P_BASICS);
    SYS(exit, trtos_trtui_run(), 0, 0);
}
