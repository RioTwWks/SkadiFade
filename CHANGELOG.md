# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Chromium rendering via QCefView (CEF 142), isolated behind the `BrowserWidget` interface.
- Tabbed browser shell: tab bar with "+", address bar, back/forward/reload, `Ctrl+T` / `Ctrl+W`.
- Persistent bookmarks (star toggle + Bookmarks menu).
- Browsing history (auto-recorded + History menu), stored in a JSON-backed `DataStore` in `src/core/`.
- Settings (`Settings` in `src/core/`): homepage, search engine (DuckDuckGo/Google/Bing/Yandex), theme (system/light/dark).
- Unit tests (Qt Test) for `DataStore` and `Settings`, wired into CI via `ctest`.
- API key handling in `Settings`: resolution priority `OPENAI_API_KEY` env var -> `.env` file (app data dir) -> Settings field.
- AI assistant (`Assistant` in `src/core/` + sidebar): provider-agnostic OpenAI-compatible chat client, configurable base URL + model (defaults DeepSeek).

### Changed

- Settings persist via an INI file (`QSettings` IniFormat) instead of the platform default (registry on Windows).
- CMake build with automatic CEF runtime deployment next to the binary.
- CI (GitHub Actions) on Ubuntu 22.04 and Windows 2022.
- Agent rules (`AGENTS.md`) and this changelog.

### Changed

- CEF background network chatter (GCM registration, component updates, sync, pings) suppressed.

## [0.1.0] - 2026-12-04

### Added

- Initial project skeleton: Qt placeholder window, CMake setup, CI workflow.
- Line-ending normalization (`.gitattributes`).

### Fixed

- CI Qt pinned to 6.10.3 (Qt 6.11+ fails on Windows via aqtinstall).
