covers: `src/trtui-demo.c`

# trtui-demo
The toolkit tour: one window client written with trtui (the `trtui` repo), shaped like adwaita-demo. It needs the window manager: run alone it exits with status 1. It is dynamically linked against `libtrtos_trtui.so` like the other applications.

## Layout
The root is a horizontal box: a sidebar (a vertical box of buttons, `stretch` so they share one width) and a `trtos_trtui_stack` holding one vertical box per page. Choosing a sidebar entry hides every page but one (`set_hidden`) and draws that entry darker (`set_active`), as a selected tab. Everything is built once in `trtos_start`; nothing is created later. It is made for the usual 480x300 window (160x100 units at unit 3): after the sidebar a page has about 16 characters of width, which is why every text is short. All 64 widgets of the toolkit's pool are nearly used (61), see `CLAUDE.md`.

## Pages
- **BASICS**: a size 2 label, labels, a separator, a button that counts clicks (`set_text`), a checkbox that changes a label with `get_checked`, and a checkbox that hides the title (`set_hidden`).
- **INPUT**: a text input (type, move with Left and Right, Backspace, Delete, click to place the cursor; Enter copies the text to a label with `get_text`), a button that clears it (`set_text`), a progress bar with LESS and MORE buttons (`set_progress`, which repaints only the bar). The page uses `stretch` so the input and the bar grow to the page's width.
- **SCROLL**: a scroll box with twelve rows (`trtos_trtui_scroll`): Up and Down, drag the bar or click above or below its thumb, Tab to a row below the edge to see it scroll into view. Clicking a row says which in a label.
- **OVERLAP**: a stack with a button and, over it, a dialog (one button, wider than the one behind it, because a box has no background of its own). OPEN DIALOG shows it, CLOSE ME hides it again; the button behind counts clicks it receives while uncovered.
- **STYLE**: three themes (dark is the toolkit's own look, day, mint) applied with `trtos_trtui_set_color` on all nine slots for the whole window, and a `stretch` column of two buttons with one width.

## Tests
None of its own. `trtos-image` builds it as `/bin/trtui-demo` (so it is in the menu). Adding the program to the image adds an eighth entry to the menu, which `test_boot.py` does not know about yet. The widgets it uses are tested with the toolkit.
