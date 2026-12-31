/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <QtCore/QRect>
#include <QtGui/QColor>
#include <QtGui/QPainter>
#include <QtGui/QPen>

#include <algorithm>

namespace Window::Vim {

inline void PaintCursor(
		QPainter &p,
		const QRect &geometry,
		QColor accent,
		bool round) {
	const auto rect = geometry.adjusted(1, 1, -1, -1);
	if (rect.width() < 2 || rect.height() < 2) {
		return;
	}
	accent.setAlpha(24);
	auto border = accent;
	border.setAlpha(128);
	p.save();
	p.setRenderHint(QPainter::Antialiasing, true);
	p.setBrush(accent);
	p.setPen(QPen(border, 1.5));
	if (round) {
		const auto size = std::min(rect.width(), rect.height());
		const auto left = rect.x() + (rect.width() - size) / 2;
		const auto top = rect.y() + (rect.height() - size) / 2;
		p.drawEllipse(QRect(left, top, size, size));
	} else {
		const auto radius = std::min(
			10,
			std::min(rect.width(), rect.height()) / 2);
		p.drawRoundedRect(rect, radius, radius);
	}
	p.restore();
}

} // namespace Window::Vim
