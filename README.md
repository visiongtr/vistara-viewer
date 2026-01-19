# Vistara – a fast, minimal image viewer

Vistara is a tiny cross-platform image viewer written in C++/Qt.
It’s designed to behave more like the classic Linux viewers (xviewer, etc.)
and less like the heavy, animated, “please sign into the cloud” viewers on Windows.
## Download

- **Windows (x64)**: [Latest release](https://github.com/visiongtr/vistara-viewer/releases/latest)


- ⚡ Fast and lightweight
- 🖱 Wheel zoom with anchor under mouse
- ⬅️➡️ Arrow keys + mouse back/forward to walk the folder
- 🖼 Fit-to-window on open
- 🖱 Double-click to toggle fullscreen
- 🖥 Windows & Linux (Qt 6 + CMake)

No filmstrips, no sidebars, no “library” mode – just a good viewer.

## Features

- **Fit on open** – images are initially sized to fit the window, keeping aspect ratio.
- **Wheel zoom** – mouse wheel zooms in/out, with the cursor as the zoom anchor.
- **Keyboard navigation** – Left/Right, Up/Down, PageUp/PageDown, Space/Backspace
  move to the previous/next image in the folder.
- **Mouse buttons** – Mouse back/forward also go prev/next.
- **Fullscreen** – Double-click or F11 toggles fullscreen (Esc also exits).
- **Status bar** – Shows filename, image dimensions, and zoom level.

Supported formats depend on your Qt build, but typically include:
`jpg, jpeg, png, bmp, gif, webp, tif, tiff`.

## Building (Windows, Qt 6 + MSVC)

1. Install Qt 6 (with MSVC toolchain) and CMake.
2. Open a Qt command prompt and run:

```bash
cmake -S . -B build
cmake --build build -j
