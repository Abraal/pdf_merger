# PDF Editor (merge-only MVP)

This is a minimal native C++ Qt application that merges PDFs using a bundled `qpdf.exe` CLI. The code is organized so the merge backend is an interchangeable implementation of `IPdfMerger`.

Build (Windows) - using Qt 6 and CMake:

```sh
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

Run:

Open `bin/pdfeditor.exe` (or run the executable from the build folder). Place a `qpdf.exe` next to the executable or adjust the path in code.

To replace the CLI backend with a native library, implement `LibQpdfMerger` in `src/backend` and update the factory in `MainWindow`.
