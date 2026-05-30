# text_editor_cpp

A terminal-based text editor written in C++, built on a custom TUI library.

## Features

- Open and edit existing files or create new ones
- Cursor movement with arrow keys (with virtual column tracking)
- Correct newline splitting and merging on Enter/Backspace
- Save with Ctrl+S, exit with Esc
- Auto-backup with timestamps if save fails

## Build & Run

```bash
g++ -std=c++23 main.cpp text_editor.cpp tui.cpp -o editor
./editor
```

## Controls

| Key | Action |
|-----|--------|
| Arrow keys | Move cursor |
| Enter | New line |
| Backspace | Delete character |
| Ctrl+S | Save |
| Esc | Exit |