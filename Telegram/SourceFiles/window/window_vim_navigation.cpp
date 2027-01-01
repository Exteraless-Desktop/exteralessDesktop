/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_vim_navigation.h"

#include "exteraless/exteraless_settings.h"
#include "chat_helpers/tabbed_selector.h"
#include "dialogs/dialogs_widget.h"
#include "history/history_widget.h"
#include "history/view/history_view_chat_section.h"
#include "history/view/history_view_list_widget.h"
#include "ui/screen_reader_mode.h"
#include "ui/ui_utility.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"

#include <QtGui/QKeyEvent>
#include <QtWidgets/QAbstractSpinBox>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

namespace Window {
namespace {

[[nodiscard]] Vim::Key PhysicalKey(QKeyEvent *e) {
#if defined(Q_OS_WIN)
	switch (e->nativeScanCode()) {
	case 0x24: return Vim::Key::J;
	case 0x25: return Vim::Key::K;
	case 0x23: return Vim::Key::H;
	case 0x26: return Vim::Key::L;
	case 0x22: return Vim::Key::G;
	case 0x17: return Vim::Key::I;
	case 0x20: return Vim::Key::D;
	case 0x16: return Vim::Key::U;
	case 0x35: return Vim::Key::Slash;
	case 0x1A: return Vim::Key::BracketLeft;
	case 0x1B: return Vim::Key::BracketRight;
	case 0x13: return Vim::Key::R;
	case 0x21: return Vim::Key::F;
	case 0x15: return Vim::Key::Y;
	case 0x12: return Vim::Key::E;
	case 0x19: return Vim::Key::P;
	case 0x1F: return Vim::Key::S;
	case 0x32: return Vim::Key::M;
	case 0x2D: return Vim::Key::X;
	default: return Vim::Key::None;
	}
#elif defined(Q_OS_MACOS)
	switch (e->nativeVirtualKey()) {
	case 0x26: return Vim::Key::J;
	case 0x28: return Vim::Key::K;
	case 0x04: return Vim::Key::H;
	case 0x25: return Vim::Key::L;
	case 0x05: return Vim::Key::G;
	case 0x22: return Vim::Key::I;
	case 0x02: return Vim::Key::D;
	case 0x20: return Vim::Key::U;
	case 0x2C: return Vim::Key::Slash;
	case 0x21: return Vim::Key::BracketLeft;
	case 0x1E: return Vim::Key::BracketRight;
	case 0x0F: return Vim::Key::R;
	case 0x03: return Vim::Key::F;
	case 0x10: return Vim::Key::Y;
	case 0x0E: return Vim::Key::E;
	case 0x23: return Vim::Key::P;
	case 0x01: return Vim::Key::S;
	case 0x2E: return Vim::Key::M;
	case 0x07: return Vim::Key::X;
	default: return Vim::Key::None;
	}
#elif defined(Q_OS_LINUX)
	// X11 keycodes and Wayland evdev keycodes share the +8 offset.
	switch (e->nativeScanCode()) {
	case 44: return Vim::Key::J;
	case 45: return Vim::Key::K;
	case 43: return Vim::Key::H;
	case 46: return Vim::Key::L;
	case 42: return Vim::Key::G;
	case 31: return Vim::Key::I;
	case 40: return Vim::Key::D;
	case 30: return Vim::Key::U;
	case 61: return Vim::Key::Slash;
	case 34: return Vim::Key::BracketLeft;
	case 35: return Vim::Key::BracketRight;
	case 27: return Vim::Key::R;
	case 41: return Vim::Key::F;
	case 29: return Vim::Key::Y;
	case 26: return Vim::Key::E;
	case 33: return Vim::Key::P;
	case 39: return Vim::Key::S;
	case 58: return Vim::Key::M;
	case 53: return Vim::Key::X;
	default: return Vim::Key::None;
	}
#else
	return Vim::Key::None;
#endif
}

[[nodiscard]] Vim::KeyInput ParseKey(QKeyEvent *e, bool shift) {
	const auto text = e->text();
	if (text.size() == 1) {
		const auto ch = text.at(0);
		const auto lower = ch.toLower().unicode();
		const auto parsed = Vim::ParseCharacter(
			char32_t(lower),
			ch.isUpper() || shift);
		if (parsed.key != Vim::Key::None) {
			return parsed;
		}
	}
	const auto qtKey = e->key();
	auto code = char32_t(0);
	if (qtKey >= Qt::Key_A && qtKey <= Qt::Key_Z) {
		code = char32_t('a' + (qtKey - Qt::Key_A));
	} else if (qtKey == Qt::Key_BracketLeft) {
		code = U'[';
	} else if (qtKey == Qt::Key_BracketRight) {
		code = U']';
	}
	if (code) {
		const auto parsed = Vim::ParseCharacter(code, shift);
		if (parsed.key != Vim::Key::None) {
			return parsed;
		}
	}
	const auto physical = PhysicalKey(e);
	if (physical != Vim::Key::None) {
		return { physical, shift };
	}
	return {};
}

[[nodiscard]] bool IsTextInput(QWidget *widget) {
	return widget
		&& (qobject_cast<QTextEdit*>(widget)
			|| qobject_cast<QPlainTextEdit*>(widget)
			|| qobject_cast<QLineEdit*>(widget)
			|| qobject_cast<QAbstractSpinBox*>(widget));
}

[[nodiscard]] bool IsSwallowableNormalKey(QKeyEvent *e) {
	const auto key = e->key();
	if (key == Qt::Key_Tab
		|| key == Qt::Key_Backtab
		|| key == Qt::Key_Return
		|| key == Qt::Key_Enter
		|| key == Qt::Key_Backspace
		|| key == Qt::Key_Delete
		|| key == Qt::Key_Space) {
		return true;
	}
	const auto text = e->text();
	return (text.size() == 1) && text.at(0).isPrint();
}

} // namespace

VimNavigation::VimNavigation(
	QWidget *mainWidget,
	SessionController *controller,
	Dialogs::Widget *dialogs,
	HistoryWidget *history)
: _mainWidget(mainWidget)
, _controller(controller)
, _dialogs(dialogs)
, _history(history) {
	_filter.reset(base::install_event_filter(qApp, [this](not_null<QEvent*> e) {
		return filterEvent(e.get());
	}));
}

VimNavigation::~VimNavigation() {
	_filter.reset();
}

base::EventFilterResult VimNavigation::filterEvent(QEvent *event) {
	if (event->type() == QEvent::MouseButtonPress) {
		_gPending = false;
		return base::EventFilterResult::Continue;
	} else if (event->type() != QEvent::KeyPress) {
		return base::EventFilterResult::Continue;
	}
	return handleKeyPress(static_cast<QKeyEvent*>(event))
		? base::EventFilterResult::Cancel
		: base::EventFilterResult::Continue;
}

bool VimNavigation::handleKeyPress(QKeyEvent *e) {
	if (!ExteralessSettings::getInstance().vimNavigation()
		|| Ui::ScreenReaderModeActive()
		|| !_mainWidget
		|| !_controller
		|| !_history) {
		return false;
	}
	if (!Ui::AppInFocus()
		|| !_mainWidget->window()->isActiveWindow()
		|| _controller->isLayerShown()
		|| _controller->window().locked()
		|| QApplication::activePopupWidget()
		|| QApplication::activeModalWidget()) {
		return false;
	}
	auto *focused = QApplication::focusWidget();
	if (!focused
		|| (focused != _mainWidget
			&& !_mainWidget->isAncestorOf(focused))) {
		return false;
	}
	for (auto parent = focused;
		parent && parent != _mainWidget;
		parent = parent->parentWidget()) {
		if (const auto chat = dynamic_cast<HistoryView::ChatWidget*>(parent)) {
			return handleKeyPress(
				e, focused, Region::History, chat, chat->vimList());
		}
	}
	return handleKeyPress(e, focused, regionFor(focused), _history, _history);
}

template <typename Chat, typename Messages>
bool VimNavigation::handleKeyPress(
		QKeyEvent *e,
		QWidget *focused,
		Region region,
		Chat *chat,
		Messages *messages) {
	const auto modifiers = e->modifiers()
		& ~(Qt::KeypadModifier | Qt::GroupSwitchModifier);
	const auto ctrl = modifiers.testFlag(Qt::ControlModifier);
	const auto shift = modifiers.testFlag(Qt::ShiftModifier);
	if (modifiers & (Qt::AltModifier | Qt::MetaModifier)) {
		_gPending = false;
		return false;
	}
	if (ctrl && e->key() == Qt::Key_F) {
		_gPending = false;
		focusCurrentChat();
		return true;
	}
	const auto isEscape = (e->key() == Qt::Key_Escape);
	const auto inField = (region == Region::History)
		&& chat->vimFieldContains(focused);
	if (inField || IsTextInput(focused)) {
		if (isEscape && inField && !ctrl) {
			_gPending = false;
			return e->isAutoRepeat() || chat->vimLeaveFieldOnEscape(focused);
		}
		_gPending = false;
		return false;
	}
	if (region == Region::History && !chat->vimAcceptsKey(focused)) {
		_gPending = false;
		return false;
	}
	if (region == Region::None) {
		_gPending = false;
		return false;
	}
	if (isEscape) {
		if (ctrl) {
			return false;
		}
		_gPending = false;
		if (e->isAutoRepeat()) {
			return true;
		}
		if (region == Region::Dialogs) {
			_dialogs->vimEscape();
		} else {
			chat->vimEscape();
		}
		return true;
	}
	if (e->key() == Qt::Key_Space && !ctrl) {
		_gPending = false;
		if (region == Region::History) {
			messages->vimToggleSelect();
		}
		return true;
	}
	if (!ctrl
		&& !shift
		&& e->key() >= Qt::Key_1
		&& e->key() <= Qt::Key_8) {
		_gPending = false;
		if (_dialogs) {
			_dialogs->vimOpenPinned(int(e->key() - Qt::Key_1));
		}
		return true;
	}
	const auto parsed = ParseKey(e, shift);
	if (ctrl) {
		_gPending = false;
		if (parsed.key == Vim::Key::D && !parsed.shifted) {
			if (region == Region::Dialogs) {
				_dialogs->vimSelectPage(1);
			} else {
				messages->vimMoveCursorPage(1);
			}
			return true;
		} else if (parsed.key == Vim::Key::U && !parsed.shifted) {
			if (region == Region::Dialogs) {
				_dialogs->vimSelectPage(-1);
			} else {
				messages->vimMoveCursorPage(-1);
			}
			return true;
		}
		return false;
	}
	const auto isEnter = (e->key() == Qt::Key_Return
		|| e->key() == Qt::Key_Enter);
	if (isEnter) {
		_gPending = false;
		if (region == Region::Dialogs) {
			_dialogs->vimOpenSelected();
		} else {
			messages->vimOpenMessageMenu();
		}
		return true;
	}
	if (parsed.key == Vim::Key::None) {
		_gPending = false;
		return IsSwallowableNormalKey(e);
	}
	if (parsed.key == Vim::Key::G && !parsed.shifted) {
		if (_gPending) {
			_gPending = false;
			if (region == Region::Dialogs) {
				_dialogs->vimSelectEdge(false);
			} else {
				messages->vimMoveCursorEdge(false);
			}
		} else {
			_gPending = true;
		}
		return true;
	}
	_gPending = false;
	if (parsed.key == Vim::Key::G && parsed.shifted) {
		if (region == Region::Dialogs) {
			_dialogs->vimSelectEdge(true);
		} else {
			messages->vimMoveCursorEdge(true);
		}
		return true;
	} else if (parsed.key == Vim::Key::H && parsed.shifted) {
		switchFolder(false);
		return true;
	} else if (parsed.key == Vim::Key::L && parsed.shifted) {
		switchFolder(true);
		return true;
	} else if (parsed.key == Vim::Key::BracketLeft && !parsed.shifted) {
		switchFolder(false);
		return true;
	} else if (parsed.key == Vim::Key::BracketRight && !parsed.shifted) {
		switchFolder(true);
		return true;
	} else if (parsed.key == Vim::Key::J && !parsed.shifted) {
		if (region == Region::Dialogs) {
			_dialogs->vimSelect(1);
		} else {
			messages->vimMoveCursor(1);
		}
		return true;
	} else if (parsed.key == Vim::Key::K && !parsed.shifted) {
		if (region == Region::Dialogs) {
			_dialogs->vimSelect(-1);
		} else {
			messages->vimMoveCursor(-1);
		}
		return true;
	} else if (parsed.key == Vim::Key::R && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimToggleReaction();
		}
		return true;
	} else if (parsed.key == Vim::Key::R && parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimReply();
		}
		return true;
	} else if (parsed.key == Vim::Key::F && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimForward();
		}
		return true;
	} else if (parsed.key == Vim::Key::Y && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimCopy();
		}
		return true;
	} else if (parsed.key == Vim::Key::E && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimEdit();
		}
		return true;
	} else if (parsed.key == Vim::Key::D && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimDelete();
		}
		return true;
	} else if (parsed.key == Vim::Key::P && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			messages->vimPin();
		}
		return true;
	} else if (parsed.key == Vim::Key::P && parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			if (const auto peer = _controller->activeChatCurrent().peer()) {
				_controller->showPeerInfo(peer);
			}
		}
		return true;
	} else if (parsed.key == Vim::Key::S && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			chat->vimOpenTabbedSelector(ChatHelpers::SelectorTab::Stickers);
		}
		return true;
	} else if (parsed.key == Vim::Key::M && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			chat->vimOpenTabbedSelector(ChatHelpers::SelectorTab::Emoji);
		}
		return true;
	} else if (parsed.key == Vim::Key::X && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			chat->vimOpenTabbedSelector(ChatHelpers::SelectorTab::Gifs);
		}
		return true;
	} else if (parsed.key == Vim::Key::I && !parsed.shifted) {
		if (region == Region::History && !e->isAutoRepeat()) {
			chat->vimFocusInput();
		}
		return true;
	} else if (parsed.key == Vim::Key::H && !parsed.shifted) {
		if (region == Region::History && _dialogs) {
			_dialogs->vimFocusList();
		}
		return true;
	} else if (parsed.key == Vim::Key::L && !parsed.shifted) {
		if (region == Region::Dialogs && !e->isAutoRepeat()) {
			_dialogs->vimOpenSelected();
		}
		return true;
	} else if (parsed.key == Vim::Key::Slash && !parsed.shifted) {
		if (region == Region::Dialogs) {
			_dialogs->vimFocusSearch();
		} else {
			chat->vimFocusSearch();
		}
		return true;
	}
	return true;
}

VimNavigation::Region VimNavigation::regionFor(QWidget *focused) const {
	if (_dialogs
		&& (focused == _dialogs || _dialogs->isAncestorOf(focused))) {
		return Region::Dialogs;
	} else if (focused == _history || _history->isAncestorOf(focused)) {
		return Region::History;
	}
	return Region::None;
}

void VimNavigation::switchFolder(bool next) {
	Window::CheckAndJumpToNearChatsFilter(_controller, next, true);
}

void VimNavigation::focusCurrentChat() {
	for (const auto child : _mainWidget->findChildren<QWidget*>()) {
		if (const auto chat = dynamic_cast<HistoryView::ChatWidget*>(child)) {
			if (chat->isVisible()) {
				chat->vimFocusList();
				return;
			}
		}
	}
	if (_history) {
		_history->vimFocusList();
	}
}

} // namespace Window
