<div align="center">

<img src=".github/Exteraless.png" width="128" alt="Иконка Exteraless Desktop">

# Exteraless Desktop

**Клиент Telegram Desktop с Ghost Mode, историей сообщений и глубокой настройкой.**

[![Релиз](https://img.shields.io/github/v/release/Exteraless-Desktop/exteralessDesktop?include_prereleases&label=release&color=2CA5E0)](https://github.com/Exteraless-Desktop/exteralessDesktop/releases)
[![Тесты](https://github.com/Exteraless-Desktop/exteralessDesktop/actions/workflows/tests.yml/badge.svg)](https://github.com/Exteraless-Desktop/exteralessDesktop/actions/workflows/tests.yml)
[![Лицензия](https://img.shields.io/badge/license-GPL--3.0-blue)](LICENSE)

[English](README.md) · **Русский**

</div>

---

**Exteraless Desktop** — независимый форк [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop), который основан на [Telegram Desktop](https://github.com/telegramdesktop/tdesktop). Проект переносит идеи Android-клиента [exteraless](https://github.com/exteraless/exteraless) на десктоп и сохраняет возможности AyuGram по приватности и кастомизации.

Exteraless Desktop не связан с Telegram, AyuGram или Android-проектом exteraless. Это независимый форк сообщества.

## Возможности

### Приватность и Ghost Mode

- **Ghost Mode** с глобальными или отдельными настройками для каждого аккаунта: не читать сообщения и истории, не отправлять онлайн-статус, индикатор набора и прогресс загрузки, автоматически уходить в офлайн.
- **Отложенная и тихая отправка**, чтобы писать, не появляясь в сети и без звука.
- **Отметка о прочтении по действию** вместо мгновенного прочтения чата.
- **Streamer Mode** — окна приложения исключаются из захвата экрана.

### История сообщений и фильтры

- **История удалённых и изменённых сообщений**, которая хранится локально в базе данных.
- **Сохранение вложений** с правилами для разных типов чатов, лимитами размера и папкой на выбор.
- **Экспорт и импорт базы данных**, а также локальные даты прочтения и последнего онлайна.
- **Regex-фильтры сообщений** с общими и отдельными для чатов правилами, фильтрацией заблокированных и быстрыми действиями.
- **Message Shot** — аккуратный скриншот выбранных сообщений с выбором темы.
- **Пересылка и повтор сообщений**, включая форматированный текст.

### Чаты и оформление

- **Переводчик** с провайдерами Telegram, Google, Yandex, Microsoft и системным переводчиком.
- **Выбор шрифтов** для интерфейса и моноширинного текста.
- **Локальный Telegram Premium** для косметических возможностей.
- **Кастомизация**: скругление аватаров и пузырей, переключатели в стиле MD3, скрытие историй, рекламы, реакций и премиум-статусов, счётчиков уведомлений, элементов трея и меню, выбор иконки приложения.
- **Подробности сообщений**: просмотры, репосты, даты изменения, метаданные медиа, платформа, битрейт и дата-центр.
- **Полезные переключатели**: плавная прокрутка, закреплённые вкладки чатов, предупреждения о ссылках, приветственные стикеры, недавние стикеры и быстрые действия администратора.

### Что добавил Exteraless

- Собственный брендинг, сервер обновлений и база данных сообщений.
- Аппаратное ускорение AES для MTProto, Passport и локального кеша на поддерживаемых процессорах.
- Подсветка синтаксиса в блоках кода и актуальные исправления безопасности и отрисовки из Telegram Desktop.

> Плагины Android-клиента exteraless в Exteraless Desktop пока не поддерживаются.

## Загрузка

Готовые сборки публикуются в [GitHub Releases](https://github.com/Exteraless-Desktop/exteralessDesktop/releases). Скачивайте приложение только из этого репозитория: сборки из других источников не поддерживаются.

## Сборка

Инструкции:

- [Linux через Docker](docs/building-linux.md)
- [macOS](docs/building-mac.md)
- [Windows](docs/building-win.md)
- [Получение API-ключей](docs/api_credentials.md)

Понадобятся CMake 3.25+, Ninja, компилятор с поддержкой C++20, Qt 6 и собственные `api_id` и `api_hash` с [my.telegram.org](https://my.telegram.org/auth).

Минимальная сборка в Docker для Linux:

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

Бинарник появится в `out/Release/ExteralessDesktop` (для отладочной сборки добавьте `-e CONFIG=Debug`). В CI также собираются Debug- и Release-артефакты для Linux, Windows и macOS.

## Участие в разработке

Читайте [CONTRIBUTING.md](.github/CONTRIBUTING.md). Баги и пожелания оставляйте в [Issues](https://github.com/Exteraless-Desktop/exteralessDesktop/issues).

## Благодарности

- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop)
- [exteraless](https://github.com/exteraless/exteraless)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop), [64Gram](https://github.com/TDesktop-x64/tdesktop), [Forkgram](https://github.com/forkgram/tdesktop)

## Лицензия

GPL-3.0 с исключением для линковки с OpenSSL. См. [LICENSE](LICENSE) и [LEGAL](LEGAL).
