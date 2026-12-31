// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include "exteraless/utils/metadata_parsers.h"

namespace Window {
class SessionController;
} // namespace Window

namespace Ui {

class GenericBox;

void ShowPluginInfoBox(
	not_null<Window::SessionController*> controller,
	const QString &pluginPath,
	ExteralessMetadata::PluginMetadata metadata);

} // namespace Ui
