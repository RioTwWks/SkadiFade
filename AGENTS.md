# SkadiFade — Project Rules for AI Agents

## What this is
Personal, privacy-oriented desktop browser built on Qt 6 + QCefView (Chromium Embedded Framework). Open-source (MIT), non-commercial, ad-free, no telemetry. Product vision: a "smart assistant" (AI features) plus a customizable interface — not a Chromium fork.

## Architecture (decided, not yet built)
- Desktop (Windows/Linux): Qt 6 + QCefView. QCefView wraps CEF as a QWidget; tabs/panels/address bar are drawn in Qt, web content is a QCefView.
- Android (future): Cefrium (native CEF port), Kotlin + Jetpack Compose; ~150 MB added per ABI.
- "One brain, two bodies": tab/history/bookmarks/settings/assistant API calls live in a shared core layer; UI is per-platform.
- Do NOT fork/patch Chromium. CEF is a library — the engine is never modified.
- AI assistant = external LLM APIs (e.g. YandexGPT) called from C++ via QNetworkAccessManager, shown in a sidebar (QDockWidget). Do not embed models in the engine.

## Current state (early scaffold)
- Qt-only browser shell, no engine yet: `MainWindow` (tab bar + "+" button, address bar, back/forward/reload, `QStackedWidget` content area) with a placeholder content view.
- `src/browser/` holds the `BrowserWidget` interface (the seam where QCefView will plug in) plus a `PlaceholderBrowserWidget` fake implementation. UI depends only on `BrowserWidget`, never on CEF APIs.
- QCefView/CEF are not wired in yet; `src/core/` holds shared constants and will grow the tab/history/bookmarks models.

## Build
- CMake >= 3.19.1, C++17, `CMAKE_AUTOMOC/AUTOUIC/AUTORCC` on.
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Build: `cmake --build build --config Release`
- CI (`.github/workflows/build.yml`): matrix ubuntu-22.04 + windows-2022, Qt 6.10.3, Ninja on Linux.
- Linker errors → verify Qt libs match the compiler (MSVC vs MinGW).
- Do NOT bump CI Qt past 6.10.x for now: Qt 6.11+ changed the Windows online-repo layout, and the aqt version `install-qt-action` uses fails with "Failed to locate XML data" on Windows (upstream aqtinstall bug, fix still unreleased as of aqt 3.3.0).

## QCefView / CEF gotchas
- Each `QCefView` = a separate CEF renderer process (~50 MB). Use `QStackedWidget` + a custom tab bar, not many idle QCefView.
- Rendering: QCefView defaults to OSR (offscreen). For video/performance use NCW — `config.setWindowlessRenderingEnabled(false)`.
- The CEF runtime is large and ships with the binary; do NOT commit it.
- CEF stable builds ship roughly every 4–8 weeks; check for updates ~every 1–2 months and review the CEF migration notes before bumping a major version.

## Code standards
- Qt conventions: `onXxx` slots, `xxxChanged` signals; `QString`/`QList`/`QHash` in UI; parent-child ownership over raw `new`/`delete`; `std::unique_ptr` for non-QObject resources.
- Keep CEF/QCefView interaction isolated in `src/browser/` — UI code must not call CEF APIs directly.
- Comments in English or Russian; user-facing strings may be Russian.

## Hard constraints
- Do NOT hardcode absolute/local Qt paths in `CMakeLists.txt`.
- No Electron or other browser frameworks.
- No tracking, telemetry, or ads.
- Keep the MIT license and copyright notice.
