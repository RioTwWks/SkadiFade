# SkadiFade

A personal, privacy-focused desktop browser built on Qt and QCefView (Chromium Embedded Framework), with a customizable interface and an integrated AI assistant.

Open-source (MIT), non-commercial, ad-free, and telemetry-free.

## Status

Early development. The browser shell (tabs, address bar, navigation), the Chromium engine (via QCefView), and persistent bookmarks + browsing history are wired together. The AI assistant is not implemented yet.

## Features

Implemented:

- Tabbed browsing (open/close tabs, `Ctrl+T` / `Ctrl+W`)
- Address bar with back / forward / reload
- Chromium page rendering via QCefView (CEF)
- Persistent bookmarks (star toggle + Bookmarks menu)
- Browsing history (auto-recorded + History menu)
- Settings: homepage, search engine, theme (light/dark/system)
- AI assistant sidebar (any OpenAI-compatible API: DeepSeek, OpenAI, Ollama, ...)

Planned:

- Advanced UI customization

## Vision

- **Customizable UI** — tabs, panels, and the address bar drawn in Qt rather than the stock Chromium chrome.
- **Smart assistant** — AI features (translation, page/video summaries) backed by external LLM APIs, shown in a sidebar.
- **Privacy by default** — no ads, no tracking, no telemetry.

## Architecture

- **Desktop (Windows / Linux):** Qt 6 + [QCefView](https://github.com/CefView/QCefView), which embeds CEF as a Qt widget. The browser UI is drawn in Qt; web content is rendered by Chromium.
- **Android (future):** Cefrium, a native CEF port for Android.

The UI talks only to a `BrowserWidget` interface (`src/browser/`); `CefBrowserWidget` is the QCefView-backed implementation, so engine code stays isolated from the UI.

## Build

Requirements:

- CMake >= 3.21
- Qt 6.x with the Widgets module
- A C++17 compiler. **Windows: MSVC only** (CEF ships MSVC binaries; MinGW will not link).

```sh
git submodule update --init --recursive
cmake -B build -DCMAKE_PREFIX_PATH=<path-to-qt>   # e.g. C:\Qt\6.12.1\msvc2022_64
cmake --build build --config Release
```

The first configure downloads the CEF SDK (~500 MB) automatically.

CI builds on `ubuntu-22.04` and `windows-2022` (see `.github/workflows/build.yml`).

## License

[MIT](LICENSE). QCefView is [LGPL-3.0](https://github.com/CefView/QCefView) and is linked dynamically.
