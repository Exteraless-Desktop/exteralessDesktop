/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <algorithm>
#include <cstdint>

namespace Window::Vim {

[[nodiscard]] constexpr int StepCursor(int index, int delta, int count) {
	return (count <= 0) ? -1 : std::clamp(index + delta, 0, count - 1);
}

enum class Key : unsigned char {
	None,
	J,
	K,
	H,
	L,
	G,
	I,
	D,
	U,
	Slash,
	BracketLeft,
	BracketRight,
	R,
	F,
	Y,
	E,
	P,
	S,
	M,
	X,
};

struct KeyInput {
	Key key = Key::None;
	bool shifted = false;
};

// Accepts a lowercase character so Latin and Cyrillic layouts use the same
// physical key positions.
[[nodiscard]] inline KeyInput ParseCharacter(char32_t code, bool upper) {
	switch (code) {
	case U'j':
	case U'\u043E': return { Key::J, upper };
	case U'k':
	case U'\u043B': return { Key::K, upper };
	case U'h':
	case U'\u0440': return { Key::H, upper };
	case U'l':
	case U'\u0434': return { Key::L, upper };
	case U'g':
	case U'\u043F': return { Key::G, upper };
	case U'i':
	case U'\u0448': return { Key::I, upper };
	case U'd':
	case U'\u0432': return { Key::D, upper };
	case U'u':
	case U'\u0433': return { Key::U, upper };
	case U'/': return { Key::Slash, upper };
	case U'[':
	case U'\u0445': return { Key::BracketLeft, upper };
	case U']':
	case U'\u044A': return { Key::BracketRight, upper };
	case U'r':
	case U'\u043A': return { Key::R, upper };
	case U'f':
	case U'\u0430': return { Key::F, upper };
	case U'y':
	case U'\u043D': return { Key::Y, upper };
	case U'e':
	case U'\u0443': return { Key::E, upper };
	case U'p':
	case U'\u0437': return { Key::P, upper };
	case U's':
	case U'\u044B': return { Key::S, upper };
	case U'm':
	case U'\u044C': return { Key::M, upper };
	case U'x':
	case U'\u0447': return { Key::X, upper };
	default: return {};
	}
}

} // namespace Window::Vim
