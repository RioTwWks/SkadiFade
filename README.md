# SkadiFade

A personal, privacy-focused desktop browser built on Qt and QCefView (Chromium Embedded Framework), with a customizable interface and an integrated AI assistant.

Open-source (MIT), non-commercial, ad-free, and telemetry-free.

## Status

Early development. The repository currently contains a minimal skeleton — a Qt window placeholder plus the build and CI setup. The CEF integration and browser shell are not implemented yet.

## Vision

- **Customizable UI** — tabs, panels, and the address bar drawn in Qt rather than the stock Chromium chrome.
- **Smart assistant** — AI features (translation, page/video summaries) backed by external LLM APIs, shown in a sidebar.
- **Privacy by default** — no ads, no tracking, no telemetry.

## Architecture

- **Desktop (Windows / Linux):** Qt 6 + [QCefView](https://github.com/CefView/QCefView), which embeds CEF as a Qt widget. The browser UI is drawn in Qt; web content is rendered by CEF.
- **Android (future):** Cefrium, a native CEF port for Android.

## Build

Requirements:

- CMake >= 3.19.1
- Qt 6.x with the Widgets module
- A C++17 compiler (MSVC on Windows, GCC/Clang on Linux)

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

CI builds on `ubuntu-22.04` and `windows-2022` (see `.github/workflows/build.yml`).

## License

[MIT](LICENSE)
