Plan: Local PDF Editor (merge-only MVP) — qpdf CLI with swap-out interface
TL;DR - Build a fully local native C++ desktop app using Qt for the UI and the qpdf CLI for PDF merging. Design a small C++ interface abstraction for the PDF backend so the implementation can be swapped later (e.g., to libqpdf) without changing UI code.

Steps

Tooling & dependencies: install Qt (Qt Widgets) and qpdf (bundle qpdf.exe with the app). Use CMake for build. prereq: Qt SDK and qpdf binary available
Project scaffold: create a CMake project with targets: pdfeditor (app), pdfmerge (library/abi for the backend), and tests (test binary).
Define backend interface: create IPdfMerger (pure virtual) with methods merge(const std::vector<std::string>& inputs, const std::string& output) and getLastError(); design QpdfCliMerger implementing the interface by invoking qpdf.exe via QProcess.
Implement CLI backend: QpdfCliMerger builds the command line: qpdf --empty --pages <in1> <in2> ... -- <out>; captures stderr/stdout and exit code; returns success/failure and error text. Keep command construction and execution isolated behind the interface.
Implement worker wrapper: PdfMergeWorker runs any IPdfMerger implementation on a QThread and emits progress and completion signals; UI connects to these signals.
Build UI: MainWindow with file selection button (QFileDialog), drag-reorderable file list (QListWidget setDragDropMode), Merge button, save dialog, and status area. Disable merge when <2 files.
Testing: unit tests for QpdfCliMerger (simulate/mocked qpdf or run against small sample PDFs) and integration test that uses PdfMergeWorker to merge sample PDFs and validate resulting file exists and page count matches.
Packaging: assemble portable ZIP including the app executable, Qt DLLs, and qpdf.exe; include a small launcher or README explaining how to run.
Documentation: concise README with build/run steps, how to replace QpdfCliMerger with a native backend, and security/privacy notes (fully local).
Relevant files (suggested)

CMakeLists.txt — build targets for pdfeditor, pdfmerge, and tests
src/main.cpp — Qt application bootstrap
src/MainWindow.h/cpp — UI implementation (file list, reorder, merge button)
src/backend/IPdfMerger.h — interface (pure virtual) for merging
src/backend/QpdfCliMerger.h/cpp — CLI-based implementation using QProcess
src/backend/LibQpdfMerger.h/cpp — placeholder/native implementation (optional future)
src/backend/PdfMergeWorker.h/cpp — runs merges on background thread and emits signals
tests/test_qpdf_cli_merger.cpp — unit/integration tests for the CLI backend
README.md — build and run instructions, packaging notes
Design: backend abstraction (key details)

IPdfMerger (C++): pure virtual with:
virtual bool merge(const std::vector<std::string>& inputs, const std::string& output) = 0;
virtual std::string lastError() const = 0;
QpdfCliMerger implements IPdfMerger and is constructed with the path to qpdf.exe. It:
Validates input files exist
Builds a single qpdf command line with --empty --pages and all inputs followed by -- output
Runs via QProcess with redirected stdout/stderr
Parses exit code; on failure stores stderr in lastError()
LibQpdfMerger (future): same interface but calls libqpdf functions directly; swapping requires only the factory used by the application.
Factory pattern: provide std::unique_ptr<IPdfMerger> createDefaultMerger() which returns QpdfCliMerger constructed from an application config or bundled path. UI code depends only on IPdfMerger and PdfMergeWorker.
CMake & build notes (actionable)

Create pdfmerge library target that exposes IPdfMerger and QpdfCliMerger headers to pdfeditor target
pdfeditor links Qt Widgets and depends on pdfmerge
Tests link pdfmerge and a test framework (Catch2 or doctest bundled as single header)
For Windows portable ZIP: use CMake install() rules to collect exe and Qt DLLs, and include qpdf.exe in the bin/ directory of the ZIP
UI behaviour & threading

File selection: open multi-file dialog and append files to the list
Reordering: QListWidget with drag-and-drop; maintain std::vector<std::string> order for merging
Merge flow: on click, open Save dialog for destination, then disable UI controls and start PdfMergeWorker with the merger instance
Progress: emit simple states (started, running, finished, failed) and send merger stderr on failure
Threading: PdfMergeWorker runs merger->merge on background thread; emit signals with QMetaObject::invokeMethod or use Qt signals/slots
Verification

Automated: run tests target to exercise QpdfCliMerger against sample PDFs; assert merged file exists and page count is sum of inputs (use a minimal PDF page counting helper or check file size > 0 as basic smoke test)
Manual: run the app, select PDFs A,B,C in that order, reorder to B,A,C, click Merge, open merged PDF and confirm page order
Packaging: create portable ZIP and verify app runs on a clean Windows VM with qpdf.exe present in same folder
Decisions & rationale

Chosen backend: qpdf CLI for MVP — fastest to implement and easiest to distribute
Abstraction: IPdfMerger ensures UI and worker code do not depend on CLI specifics; swapping to libqpdf later requires only implementing the interface and updating the factory
Packaging: portable ZIP (no installer) as requested
Further considerations (future work)

Implement LibQpdfMerger for tighter integration and better error semantics
Add per-file page counts in UI (requires reading PDFs or asking backend for metadata)
Add progress percentage for large merges by parsing qpdf output or using native APIs
Estimated timeline (MVP)

Half day: scaffold CMake project and implement IPdfMerger and QpdfCliMerger
Half day: implement PdfMergeWorker and MainWindow with file list and merge flow
Quarter day: write basic tests and README
Quarter day: create portable ZIP and smoke-test on Windows