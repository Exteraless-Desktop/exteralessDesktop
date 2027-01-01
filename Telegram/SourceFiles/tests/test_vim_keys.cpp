/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_vim_keys.h"

#include <cstdio>

namespace {

int Failures = 0;

void Check(bool ok, const char *name) {
	if (!ok) {
		std::fprintf(stderr, "FAIL: %s\n", name);
		++Failures;
	}
}

[[nodiscard]] bool Matches(
		char32_t code,
		bool upper,
		Window::Vim::Key key) {
	const auto parsed = Window::Vim::ParseCharacter(code, upper);
	return parsed.key == key && parsed.shifted == upper;
}

} // namespace

int main() {
	using namespace Window::Vim;
	Check(Matches(U'j', false, Key::J), "latin j");
	Check(Matches(U'j', true, Key::J), "shifted latin j");
	Check(Matches(0x043E, false, Key::J), "cyrillic o maps to j");
	Check(Matches(0x043E, true, Key::J), "shifted cyrillic o maps to J");
	Check(Matches(0x043B, false, Key::K), "cyrillic l maps to k");
	Check(Matches(0x0440, true, Key::H), "shifted cyrillic r maps to H");
	Check(Matches(0x0434, false, Key::L), "cyrillic d maps to l");
	Check(Matches(0x043F, false, Key::G), "cyrillic p maps to g");
	Check(Matches(0x0432, true, Key::D), "shifted cyrillic v maps to D");
	Check(Matches(0x0433, false, Key::U), "cyrillic g maps to u");
	Check(Matches(0x0448, false, Key::I), "cyrillic sh maps to i");
	Check(Matches(0x0445, false, Key::BracketLeft), "cyrillic h maps to [");
	Check(Matches(0x044A, false, Key::BracketRight), "cyrillic hard sign maps to ]");
	Check(Matches(U'/', false, Key::Slash), "slash");
	Check(Matches(U'[', false, Key::BracketLeft), "bracket left");
	Check(Matches(U'r', false, Key::R), "latin r");
	Check(Matches(0x043A, false, Key::R), "cyrillic k maps to r");
	Check(Matches(0x043A, true, Key::R), "shifted cyrillic k maps to R");
	Check(Matches(U'f', false, Key::F), "latin f");
	Check(Matches(0x0430, false, Key::F), "cyrillic a maps to f");
	Check(Matches(U'y', false, Key::Y), "latin y");
	Check(Matches(0x043D, false, Key::Y), "cyrillic n maps to y");
	Check(Matches(U'e', false, Key::E), "latin e");
	Check(Matches(0x0443, false, Key::E), "cyrillic u maps to e");
	Check(Matches(U'p', false, Key::P), "latin p");
	Check(Matches(0x0437, false, Key::P), "cyrillic z maps to p");
	Check(Matches(U's', false, Key::S), "latin s");
	Check(Matches(0x044B, false, Key::S), "cyrillic yery maps to s");
	Check(Matches(U'm', false, Key::M), "latin m");
	Check(Matches(0x044C, false, Key::M), "cyrillic soft sign maps to m");
	Check(Matches(U'x', false, Key::X), "latin x");
	Check(Matches(0x0447, false, Key::X), "cyrillic che maps to x");
	Check(Matches(0x0451, false, Key::None), "unmapped cyrillic yo");
	Check(Matches(U'z', false, Key::None), "unmapped latin z");
	Check(StepCursor(0, -1, 0) == -1, "empty list has no cursor row");
	Check(StepCursor(0, -1, 4) == 0, "up stops at first message");
	Check(StepCursor(1, 1, 4) == 2, "down moves to the next message");
	Check(StepCursor(2, 8, 4) == 3, "page down stops at last message");
	return Failures ? 1 : 0;
}
