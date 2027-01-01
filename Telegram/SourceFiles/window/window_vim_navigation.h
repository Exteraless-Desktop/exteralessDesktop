/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/event_filter.h"
#include "base/unique_qptr.h"
#include "window/window_vim_keys.h"

class HistoryWidget;
class QKeyEvent;
class QWidget;

namespace Dialogs {
class Widget;
} // namespace Dialogs

namespace Window {

class SessionController;

class VimNavigation final {
public:
	VimNavigation(
		QWidget *mainWidget,
		SessionController *controller,
		Dialogs::Widget *dialogs,
		HistoryWidget *history);
	~VimNavigation();

private:
	enum class Region {
		None,
		Dialogs,
		History,
	};

	[[nodiscard]] base::EventFilterResult filterEvent(QEvent *event);
	[[nodiscard]] bool handleKeyPress(QKeyEvent *event);
	template <typename Chat, typename Messages>
	[[nodiscard]] bool handleKeyPress(
		QKeyEvent *event,
		QWidget *focused,
		Region region,
		Chat *chat,
		Messages *messages);
	[[nodiscard]] Region regionFor(QWidget *focused) const;
	void switchFolder(bool next);
	void focusCurrentChat();

	QWidget *_mainWidget = nullptr;
	SessionController *_controller = nullptr;
	Dialogs::Widget *_dialogs = nullptr;
	HistoryWidget *_history = nullptr;

	base::unique_qptr<QObject> _filter;
	bool _gPending = false;

};

} // namespace Window
