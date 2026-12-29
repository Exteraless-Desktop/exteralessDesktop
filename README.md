<div align="center">

<img src=".github/Exteraless.png" width="128" alt="Exteraless Desktop icon">

# Exteraless Desktop

**A Telegram Desktop client with Ghost Mode, message history, and deep customization.**

[![Release](https://img.shields.io/github/v/release/Exteraless-Desktop/exteralessDesktop?include_prereleases&label=release&color=2CA5E0)](https://github.com/Exteraless-Desktop/exteralessDesktop/releases)
[![Tests](https://github.com/Exteraless-Desktop/exteralessDesktop/actions/workflows/tests.yml/badge.svg)](https://github.com/Exteraless-Desktop/exteralessDesktop/actions/workflows/tests.yml)
[![License](https://img.shields.io/badge/license-GPL--3.0-blue)](LICENSE)

**English** · [Русский](README-RU.md)

</div>

---

**Exteraless Desktop** is a community fork of [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop), which in turn is based on [Telegram Desktop](https://github.com/telegramdesktop/tdesktop). It brings the ideas of the [exteraless](https://github.com/exteraless/exteraless) Android client to the desktop while keeping AyuGram's privacy features and customization.

Exteraless Desktop is not affiliated with Telegram, AyuGram, or the exteraless Android project. It is an independent community fork.

## Features

### Privacy and Ghost Mode

- **Ghost Mode** with global or per-account settings: don't read messages or stories, don't send online status or typing/upload progress, and go offline automatically.
- **Scheduled and silent sending** to write without appearing online or triggering sound.
- **Read on interaction** instead of immediately marking messages as read.
- **Streamer Mode**, which excludes the app's windows from screen capture.

### Message history and filters

- **Deleted and edited message history** saved locally in a message database.
- **Attachment saving** with per-chat-type rules, size limits, and a configurable folder.
- **Database export and import**, plus local read dates and last-seen tracking.
- **Regex message filters** with shared and per-chat rules, shadow-ban filtering, and quick actions.
- **Message Shot** to turn selected messages into a clean, themed image.
- **Rich forwarding and repeat actions**, including forwarding of formatted messages.

### Chat and appearance

- **Translator** with Telegram, Google, Yandex, Microsoft, and platform-native providers.
- **Font picker** for interface and monospace fonts.
- **Local Telegram Premium** cosmetic mode.
- **Customization**: avatar corners, bubble radius, MD3 switches, hidden stories/ads/reactions/premium statuses, notification counters, tray and drawer elements, and app icon selection.
- **Message details** such as views, shares, edit dates, media metadata, platform, bitrate, and datacenter.
- **Useful toggles** for smooth scrolling, sticky chat tabs, link warnings, greeting stickers, recent stickers, and quick admin shortcuts.

### Exteraless additions

- Exteraless branding, update endpoint, and its own message database.
- Hardware-accelerated AES for MTProto, Passport, and local cache where supported.
- Code block syntax highlighting and updated Telegram Desktop security and rendering fixes.

> Android exteraless plugins are not supported by Exteraless Desktop yet.

## Download

Prebuilt builds are published on [GitHub Releases](https://github.com/Exteraless-Desktop/exteralessDesktop/releases). Download only from this repository; builds from other sources are not supported.

## Building

Build guides:

- [Linux using Docker](docs/building-linux.md)
- [macOS](docs/building-mac.md)
- [Windows](docs/building-win.md)
- [Obtaining API credentials](docs/api_credentials.md)

You will need CMake 3.25+, Ninja, a C++20 compiler, Qt 6, and your own `api_id` and `api_hash` from [my.telegram.org](https://my.telegram.org/auth).

A minimal Linux Docker build looks like this:

```bash
git clone --recursive https://github.com/Exteraless-Desktop/exteralessDesktop.git tdesktop
cd tdesktop
./Telegram/build/prepare/linux.sh

docker run --rm -it \
  -u "$(id -u)" \
  -v "$PWD:/usr/src/tdesktop" \
  tdesktop:centos_env \
  /usr/src/tdesktop/Telegram/build/docker/centos_env/build.sh \
  -D TDESKTOP_API_ID=YOUR_API_ID \
  -D TDESKTOP_API_HASH=YOUR_API_HASH
```

The binary is written to `out/Release/ExteralessDesktop` (use `-e CONFIG=Debug` for a Debug build). CI workflows also produce Debug and Release artifacts for Linux, Windows, and macOS.

## Contributing

See [CONTRIBUTING.md](.github/CONTRIBUTING.md). Report bugs and request features in [Issues](https://github.com/Exteraless-Desktop/exteralessDesktop/issues).

## Credits

- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop)
- [exteraless](https://github.com/exteraless/exteraless)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop), [64Gram](https://github.com/TDesktop-x64/tdesktop), [Forkgram](https://github.com/forkgram/tdesktop)

## License

Licensed under GPL-3.0 with the OpenSSL linking exception. See [LICENSE](LICENSE) and [LEGAL](LEGAL).
