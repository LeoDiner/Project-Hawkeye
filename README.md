![Project Hawkeye logo](project-hawkeye-logo.png)

# Project Hawkeye

A tiny quality-of-life tweak for a minimap that sometimes acts like it has places to be.

Project Hawkeye gives you a better view of the road in **offline Story Mode**. The map stays close when you are walking or stopped, then eases out as you drive faster.

No extra menus. No overlay. No fluff. Just a minimap that gives you a little more warning before your next turn.

## Why does this exist?

The game has plenty of minimap settings, and the community has made plenty of mods. The bit I felt was missing was simple control over how much of the road the minimap shows as your speed changes.

I started with VODKA because it was what worked on my PC. I honestly did not expect to get this working. Now I cannot imagine playing without it. Sharing is caring, apparently.

## Which build do I use?

Pick **one**:

- **LMB Native** — use this if you use the LMB launcher. This is the main build, tested with LMB 0.9.1.
- **VISE** — use this if you already have VISE working and the LMB build is not suitable for your setup. It has been tested with VISE 1.2.5 through LMB; other launchers have not been tested yet.

Both builds target the same tested game build. They do the same minimap job through different runtime setups.

## Install it

1. Open the [release folder](release/).
2. Download the ZIP for the build you want.
3. Read that build's guide in [docs](docs/).
4. Install **one** Hawkeye build at a time.
5. Start the game in offline Story Mode and give it a spin.

If it does not load, do not panic. Remove the Hawkeye file, check the guide again, and make sure another minimap tweak is not fighting it for attention.

## Build it yourself

The source lives in [src/LMB](src/LMB) and [src/VISE](src/VISE). Each folder includes its build script and curve tests.

The VISE build needs an explicitly supplied VISE_SDK path. No personal computer path is baked into the project.

## Is it safe?

Hawkeye is not designed as a cheat, hack, virus, malware, online tool, piracy tool, or access-control bypass. It does not include or redistribute game files. It is an external, offline quality-of-life add-on that changes the minimap's runtime behaviour while the game is running.

## Rights and credits

Project Hawkeye is an independent, non-commercial fan project. It is not affiliated with, endorsed by, sponsored by, or approved by Rockstar Games or Take-Two Interactive. “GTA VI” is used only to identify compatibility.

The project contains original Hawkeye code and documentation. Third-party credits and licences are in [docs](docs/). Any licence in this repository applies only to material the project author is authorised to license.

AI tools, including ChatGPT and Codex, helped with coding, testing and paperwork. The project author made the design decisions, reviewed the work and remains responsible for the release.

If Hawkeye makes your next turn a little less “wait, was that my turn?”, job done. ✨
