# neovgui

This is an engine-independent version of FWGS's freevgui library (neovgui). I plan to expand it with more features to make it fit my needs.

Please read `CHANGES.md` to see the changes, including breaking ones.

## Goal

The goal with this project is to keep the original API of vgui while adding modern features:

- Raylib backend
- Proper scaling (added in `SurfaceBase`)
- Better fonts with FreeType

This project is not meant to work with Xash FWGS.

## Building

Include this as a normal XMake dependency.

## Screenshots

![NeoVGUI running on Raylib](screenshots/image.png)

## Licensing

NeoVGUI is licensed under 3-clause BSD. Every source file carries an SPDX
identifier, see `LICENSE` for the full text.

Copyright (c) 2019-2026 Alibek Omarov.

Copyright (c) 2026 Timur Gabdrakhmanov.

Nagist's `lib-src/vgui/` work, licensed under 3-clause BSD, was one of the
sources the specification was compiled from. No code from it was taken, but
FreeVGUI would not exist without that research, so the copyright notice is
carried here and in `LICENSE`.

Copyright (c) 2016-2020 Nagist.
