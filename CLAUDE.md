# trtui-demo
A tour of the toolkit: a window client with a sidebar of pages that show what trtui can do, like adwaita-demo does for GTK. Part of trtos (a Unix-like OS inside Chromium), see https://github.com/trt-os/trtos-pages for the overview and the list of repos.
The project is entirely AI-written and AI-maintained. Code need only be clear to an AI session; don't overcomplicate it.

## Docs must never go stale
- A change is not finished until every doc it affects is updated, in the same commit. Docs of this repo: `docs/` (trtui-demo).
- If a doc disagrees with the code, work out which is wrong and fix it before building on either.
- Delete docs for things that no longer exist.
- `tools/check_docs.py` runs as a pre-commit hook. It can't judge prose, so verify that yourself. It is the same file in every repo.

## Rules
- Branches: `main` is finished work, `dev` is unfinished work; open a PR dev to main only when the checks pass.
- Everything global starts with `trtos_`; this is an application, so it has no prefix and keeps no globals other than its own `static` state.
- When trtui gets a widget or a feature, show it here (one page, or a line on an existing one) and update `docs/trtui-demo.md`. The widget pool holds 64 widgets and the demo uses 61, so a big addition needs a new window or a leaner page.

## Commands
    git config core.hooksPath tools/hooks   # once per clone
    python3 tools/check_docs.py   # builds and tests are in trtos-image
