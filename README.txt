NOTEX - BUILD INSTRUCTIONS
==========================

Requirements:
- Qt 6 with the Desktop MinGW kit
- Qt Creator
- CMake

IMPORTANT:
This project uses CMake and Qt 6 Widgets.
It does not use the generated mainwindow.ui file. You can leave that file
in your existing project; it is simply not compiled by this CMake setup.

BUILD IN QT CREATOR:
1. Extract this folder.
2. Open Qt Creator.
3. Choose File > Open File or Project.
4. Select this folder's CMakeLists.txt.
5. Select your Desktop Qt 6 MinGW kit.
6. Configure the project.
7. Build, then Run.

If replacing files in your existing project:
- Replace CMakeLists.txt
- Replace main.cpp
- Replace mainwindow.h
- Replace mainwindow.cpp
- Leave mainwindow.ui alone.
- Then run Build > Run CMake (or Reconfigure) before building.

FEATURES:
- New, Open, Save, Save As
- Unsaved changes prompt
- Undo, Redo, Cut, Copy, Paste, Select All
- Find and Replace All
- Font size control
- Dark and light themes
- Word/character count and cursor position
- Keyboard shortcuts
