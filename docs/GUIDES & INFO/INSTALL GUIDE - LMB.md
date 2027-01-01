# Install Guide — LMB Native

This guide is the practical, click-by-click route for the LMB Native build. It is deliberately simple to install and just as simple to undo.

## Before you start

- Use this guide only for the **LMB Native** ZIP.
- Start with the game and LMB closed.
- Keep **one Hawkeye build active at a time**.
- The only file you install is `project_hawkeye_0.11.0_rc1.dll`.
- Do **not** double-click the DLL, the log, the licence files, or the notice files. They are not programs; the licence and notice files are reference-only.

## Install

1. Extract this ZIP somewhere easy to find.
2. Check `%LOCALAPPDATA%\larp\mods` and any other LMB mod folders for an older Hawkeye file. Move any old Hawkeye file to a backup folder outside those active folders.
3. Copy `project_hawkeye_0.11.0_rc1.dll` into `%LOCALAPPDATA%\larp\mods`.
4. Start LMB, enter offline Story Mode and test it. The map should show more road as you speed up and zoom back in when you slow down or stop.

## If it does not load

Close the game and LMB. Check `hawkeye_lmb_rc1.log` beside the DLL for a startup message. If it reports an unsupported executable, remove the DLL. Also check that another minimap tweak is not fighting it.

## Remove it

1. Close the game and LMB.
2. Delete `project_hawkeye_0.11.0_rc1.dll` from `%LOCALAPPDATA%\larp\mods`.
3. Delete `hawkeye_lmb_rc1.log` if you no longer need it.

That is the whole rollback. Restore your backed-up file only if you want to return to an earlier setup.

For credits and licence details, open the **third-party notice** and **licence** files. They are information only, not installation steps.
