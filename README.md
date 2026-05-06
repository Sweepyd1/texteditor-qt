```markdown
# texteditor-qt

A lightweight cross-platform text editor built with Qt Widgets, featuring JSON syntax highlighting, tabbed document management, and basic file operations.

## Features

- Tabbed interface for working with multiple documents
- Custom JSON syntax highlighting using `QSyntaxHighlighter`
- Standard file operations: New, Open, Save, Save As
- Text search with forward and backward navigation
- Responsive Qt Widgets UI with menu bar, toolbar, and status bar
- Cross-platform compatibility (Linux, Windows, macOS)

## Requirements

- Qt 5.15 or Qt 6.x
- C++17 compatible compiler (GCC, Clang, MSVC)
- `qmake` (included with Qt installation)

## Build and Run

### Using qmake

```bash
qmake texteditor.pro
make -j$(nproc)
./texteditor
```

### Using Qt Creator

1. Open `texteditor.pro` in Qt Creator.
2. Select your desired kit (Qt version + compiler).
3. Press `Ctrl+R` to build and run.

## Project Structure

```
texteditor-qt/
├── texteditor.pro      # qmake project configuration
├── main.cpp            # Application entry point
├── mainwindow.h        # Main window header
├── mainwindow.cpp      # Main window implementation
├── mainwindow.ui       # Qt Designer UI layout
├── jsonhighlighter.h   # Syntax highlighter header
└── jsonhighlighter.cpp # Syntax highlighter implementation
```

## Usage

- **File Management:** Use the File menu or toolbar to create, open, or save documents. Modified files are marked with an asterisk in the tab title.
- **Syntax Highlighting:** Automatically applies to opened files. Supports JSON strings, numbers, literals (`true`/`false`/`null`), and single/multi-line comments.
- **Search:** Open the search field via Edit → Find. Press Enter to search forward. Navigation buttons support backward search.
- **Tabs:** Close tabs with the `×` button. Unsaved changes trigger a save prompt on close or tab removal.
```