# SkadiFade — Project Rules for AI Agents

## What this is
Personal, privacy-oriented desktop browser built on Qt 6 + QCefView (Chromium Embedded Framework). Open-source (MIT), non-commercial, ad-free, no telemetry. Product vision: a "smart assistant" (AI features) plus a customizable interface — not a Chromium fork.

## Architecture
- Desktop (Windows/Linux): Qt 6 + QCefView (CEF embedded as a QWidget). The browser UI (tabs/panels/address bar) is drawn in Qt; web content is a QCefView.
- Android (future): Cefrium (native CEF port), Kotlin + Jetpack Compose; ~150 MB added per ABI.
- "One brain, two bodies": tab/history/bookmarks/settings/assistant API calls live in a shared core layer; UI is per-platform.
- Do NOT fork/patch Chromium. CEF is a library — the engine is never modified.
- AI assistant = external LLM via OpenAI-compatible APIs (`QNetworkAccessManager`), shown in a sidebar (`QDockWidget`). Provider is configurable (base URL + model, defaults DeepSeek); do not embed models in the engine.

## Layout
- `src/browser/` — the `BrowserWidget` interface (the CEF seam) + `CefBrowserWidget` (QCefView-backed impl). UI depends only on `BrowserWidget`, never on QCefView/CEF APIs.
- `src/ui/` — `MainWindow` (tab bar + "+", address bar, back/forward/reload, `QStackedWidget`).
- `src/core/` — shared logic: `DataStore` (bookmarks + history), `Settings` (homepage/search/theme/assistant), `Assistant` (OpenAI-compatible client), app constants.
- `third_party/QCefView` — git submodule, pinned to a release tag.

## Build
- CMake >= 3.21, C++17, Qt 6 (Widgets), `CMAKE_AUTOMOC/AUTOUIC/AUTORCC` on.
- **Windows: MSVC only.** CEF ships MSVC binaries; MinGW will not link. Use the `msvc2022_64` Qt kit and a Visual Studio generator.
- Check out the submodule first: `git submodule update --init --recursive`.
- Configure: `cmake -B build -DCMAKE_PREFIX_PATH=<Qt msvc dir>`
- Build: `cmake --build build --config Release`
- First configure downloads the CEF SDK (~500 MB) via FetchContent — slow and needs network.
- Linker errors → verify Qt libs match the compiler (MSVC vs MinGW).
- Run unit tests: `ctest --test-dir build -C Release` (Qt Test; covers `DataStore` and `Settings`).

## QCefView / CEF gotchas
- **MSVC-only on Windows** (see Build). QCefView builds with `/WX` and needs the MSVC ATL component.
- **LGPL-3.0**: QCefView is LGPL-3.0. Keep it dynamically linked (SHARED, the default) so the MIT app license stays clean.
- **Spotify CDN CEF builds lack proprietary codecs** (H.264/AAC). Open codecs (VP9/AV1/VP8/Opus) still work, so YouTube and most Google content play; H.264-only media won't. To fix: build CEF with `proprietary_codecs=true ffmpeg_branding=Chrome`, or use a third-party codec-enabled build.
- Each `QCefView` = a separate CEF renderer process (~50 MB). Use `QStackedWidget` + a custom tab bar, not many idle QCefView.
- Rendering: OSR (offscreen) is the default and required for tabbed embedding; NCW (`config.setWindowlessRenderingEnabled(false)`) for video/performance later.
- The CEF runtime (libcef.dll, subprocess, .pak/locales) is large and ships with the binary; it lives only in the build/output dirs — never commit it.
- The CEF version is dictated by QCefView/CefViewCore, both pinned to Chromium 142 (now a legacy branch). Upstream has not moved past 142 as of late 2026, so bumping CEF is blocked on upstream — do NOT hand-edit `CEF_SDK_VERSION`/`CEFVIEW_CORE_VERSION`, that becomes fork-maintenance.

## Code standards
- Qt conventions: `onXxx` slots, `xxxChanged` signals; `QString`/`QList`/`QHash` in UI; parent-child ownership over raw `new`/`delete`; `std::unique_ptr` for non-QObject resources.
- Keep CEF/QCefView interaction isolated in `src/browser/` — UI code must not call CEF APIs directly.
- Comments in English or Russian; user-facing strings may be Russian.

## Hard constraints
- Do NOT hardcode absolute/local Qt paths in `CMakeLists.txt`.
- Do NOT bump CI Qt past 6.10.x (upstream aqtinstall bug: 6.11+ fails on Windows with "Failed to locate XML data").
- No Electron or other browser frameworks.
- No tracking, telemetry, or ads.
- Keep the MIT license and copyright notice.
