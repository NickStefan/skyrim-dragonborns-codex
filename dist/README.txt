Dragonborn's Codex @VERSION@
========================
An in-game cheat and tool menu for Skyrim Special Edition / Anniversary Edition (SKSE plugin).
Press Insert to open or close it (can be changed in Service -> Controls). On a gamepad, set a button combo
with gamepadToggle= in Data\SKSE\Plugins\DragonbornsCodex.ini: up to three buttons joined with +, e.g. L3+R3
or X+LB+LT (the ini lists the button names); it is unset by default. With SKSE Menu Framework installed, its
menu also has a Dragonborn's Codex page with a button that opens the menu. With Risa's All-In-One Menu
installed, the menu is also registered there as a launcher entry; while Risa owns that entry, use Risa's
shortcut instead of the native Insert key.

This is a modified version of lnocriesl's Dragonborn's Codex 1.0.0, rebuilt from its released source
on Linux against the CommonLibSSE-NG v15.7.0 prebuilt bundle. Third-party code compiled into the DLL
is listed in THIRD-PARTY-NOTICES.md.

Requirements
- SKSE64 for your game version
- Address Library for SKSE Plugins
- Tested on Skyrim 1.6.1170. Other versions are not tested.

Install
Install the archive with Mod Organizer 2 or Vortex, or copy the SKSE folder into Data.

Uninstall
Turn off the toggles you used (speed, damage, weightless items...) and save, then remove the mod.
Values the game keeps in the save (for example a changed run speed) stay as they were when you removed it.

Files it writes
Data\SKSE\Plugins\DragonbornsCodex.ini   your menu settings, hotkeys, favourites (next to the DLL; created by
                                         the menu; with Mod Organizer 2 it lands in Overwrite)
Documents\My Games\Skyrim Special Edition\SKSE\DragonbornsCodex.log        log
Documents\My Games\Skyrim Special Edition\SKSE\DragonbornsCodexProfiles\   character profiles
Per-save state goes into the SKSE co-save next to your save.

Languages
English, Russian, German and Polish. Every <code>.ini in Data\SKSE\Plugins\DragonbornsCodex\lang is a language; pick one in
Service -> Appearance. Without a choice the menu follows the game's language, else English.

To translate: copy en.ini to, say, de.ini and translate the values. Lines you leave out (or delete) show in
English, so a translation keeps working when later versions add text. A translation can be its own mod that
installs only lang\de.ini (and, if it needs one, a font in fonts\). Keys the file can set about itself:
  language.name=Deutsch            name in the language list
  language.game=GERMAN             picked automatically when the game's sLanguage is this
  language.font=fonts\MyFont.ttf   font for only the characters the menu fonts lack (CJK, for one)
  language.fontBody=...            fonts that replace the menu's text, heading and title fonts for this
  language.fontHeading=...         language (heading defaults to body, title to heading), unless you set your
  language.fontTitle=...           own fonts in DragonbornsCodex.ini
Font paths are relative to Data\SKSE\Plugins\DragonbornsCodex, like the menu's own fonts. Each language's
fonts are loaded for every language, so the list can show every name in its own script.

License and source code
Dragonborn's Codex - Copyright (C) 2026 lnocriesl

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General
Public License as published by the Free Software Foundation, either version 3 of the License, or (at your
option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
for more details. The full license text is in LICENSE.txt next to this file, and at
https://www.gnu.org/licenses/gpl-3.0.html

The complete source code of this build is the DragonbornsCodex-@VERSION@-source.zip distributed with it
(commit.txt next to this file names the commit it was built from).
The fonts keep their own SIL Open Font License.

Credits
- SKSE team; CommonLibSSE-NG (GPL-3.0); Dear ImGui by Omar Cornut (MIT)
- Fonts: Jost by indestructible type*, Oswald by Vernon Adams and contributors, both under the SIL Open Font
  License 1.1 (fonts\OFL-*.txt)
- Key glyphs are read from your own game's interface files; no Bethesda files are included
- The autoloot rules were modelled on SmartHarvest SE
