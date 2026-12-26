# Exteraless Desktop

[English | [Русский](README-RU.md)]

**Exteraless Desktop** — форк [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop) (а он, в свою очередь, форк Telegram Desktop) с собственным именем, идентификатором и брендингом. Цель проекта — перенести идеи Android-клиента [exteraless](https://github.com/exteraless/exteraless) на десктоп.

Проект не связан с Telegram, AyuGram или exteraless; это независимый форк сообщества.

## Возможности (унаследованы от AyuGram Desktop)

- Полный Ghost Mode
- История удалённых и изменённых сообщений
- Anti-recall
- Настройка шрифтов
- Streamer mode
- Локальный Telegram Premium
- Переводчик
- Фильтры сообщений
- Улучшенное оформление

Документация по возможностям AyuGram: [docs.ayugram.one](https://docs.ayugram.one/desktop/).

## Сборка

Инструкции для Linux: [docs/building-linux.md](docs/building-linux.md). Нужны CMake 3.25+, Ninja, Qt 6, компилятор C++20 и собственные `api_id`/`api_hash` с [my.telegram.org](https://my.telegram.org/auth).

```bash
cmake -S . -B out -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DTDESKTOP_API_ID=YOUR_API_ID \
  -DTDESKTOP_API_HASH=YOUR_API_HASH \
  -DDESKTOP_APP_USE_PACKAGED=True \
  -DDESKTOP_APP_DISABLE_AUTOUPDATE=True
cmake --build out --target Telegram -j"$(nproc)"
```

## Лицензия

GPL-3.0. См. [LICENSE](LICENSE) и [LEGAL](LEGAL).

## Благодарности

- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop)
- [exteraless](https://github.com/exteraless/exteraless)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop), [64Gram](https://github.com/TDesktop-x64/tdesktop), [Forkgram](https://github.com/forkgram/tdesktop)
