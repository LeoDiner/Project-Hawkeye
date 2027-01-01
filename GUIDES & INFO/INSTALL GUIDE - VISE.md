# Install Guide — VISE

This guide is the practical, click-by-click route for the VISE build. It is deliberately simple to install and just as simple to undo.

## Before you start

- Use this guide only for the **VISE** ZIP.
- Start with the game and LMB closed.
- VISE must already be working in the launcher setup you plan to use.
- Keep **one Hawkeye build active at a time**.
- The only file you install is `project_hawkeye_vise.asi`.
- Do **not** double-click the ASI, the log, the licence files, or the notice files. They are not programs; the licence and notice files are reference-only.

## Install

1. Extract this ZIP somewhere easy to find.
2. Find the VISE `plugins` folder beside the `larp.exe` used by your launcher. In the tested setup, this is the `plugins` folder in the main LMB folder.
3. Move any older Hawkeye file, including an LMB Native DLL, to a backup folder outside active mod folders.
4. Copy `project_hawkeye_vise.asi` into the VISE `plugins` folder.
5. Launch through LMB, enter offline Story Mode and test it. The map should show more road as you speed up and zoom back in when you slow down or stop.

## If it does not load

Close the game and launcher. Check `vise.log` in the working VISE folder for a line showing that `project_hawkeye_vise.asi` loaded. If it did not load, confirm that VISE itself works, that the ASI is in the correct `plugins` folder, and that another Hawkeye build is not active.

## Remove it

1. Close the game and launcher.
2. Delete `project_hawkeye_vise.asi` from the VISE `plugins` folder.
3. Restart without Hawkeye. Restore an older file only if you deliberately want to return to that setup.

For credits and licence details, open the **third-party notice** and **licence** files. They are information only, not installation steps.
