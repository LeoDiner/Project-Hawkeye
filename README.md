![Project Hawkeye logo](project-hawkeye-logo.png)

# Project Hawkeye

Project Hawkeye is a small, fan-made quality-of-life update for players who want a clearer minimap experience without extra menus or clutter.

It is built to work with GTA VI in offline Story Mode. The project contains original Hawkeye code and documentation; the repository and release ZIPs do not include Rockstar Games or Take-Two Interactive game files or other game assets.

## What it does

Hawkeye keeps the minimap close while you are on foot or stopped, then smoothly shows more road as you pick up speed. That is the whole trick. No cheats, gameplay exploits, online features, telemetry, malware, or access-control bypasses are intended.

## Builds

- **LMB Native** — the primary build tested with LMB 0.9.1.
- **VISE** — a fallback build for an existing VISE setup. It has been tested through LMB; other launchers have not been tested yet.

## Build from source

The source is split into `src/LMB` and `src/VISE`. Each folder contains its own build script and curve tests. The VISE build requires an explicitly supplied `VISE_SDK` path; no maintainer-specific SDK path is embedded. Build output is intentionally ignored from publication.

## Release

The RC1 packages, install guides, release notes and SHA-256 checksums are in [`release/`](release/). For extra information, open [`GUIDES & INFO/`](GUIDES%20%26%20INFO/), then choose **INSTALL GUIDE - LMB.md** or **INSTALL GUIDE - VISE.md**. The licence, notices and AI-assistance file are reference documents; they are not files to run or install.

## Rights and scope

Project Hawkeye is independent and non-commercial. It is not affiliated with, endorsed by, sponsored by, or approved by Rockstar Games or Take-Two Interactive. “GTA VI” is used only to identify compatibility. Licences in this repository apply only to material the project author is authorised to license; third-party names and rights remain with their respective owners.

Users must have a legitimate game and launcher installation and remain responsible for applicable terms, laws and platform rules. This notice describes the project’s contents and intent; it is not a permission grant, legal waiver or guarantee against a publisher or platform complaint.

## Credits and assistance

Third-party credits and licences are in [`GUIDES & INFO/`](GUIDES%20%26%20INFO/). AI tools, including ChatGPT and Codex, assisted with coding, testing and paperwork; the project author made the design decisions, reviewed the work and remains responsible for the release.

If Hawkeye makes your minimap feel a little less “wait, was that my turn?”, brilliant. ✨
