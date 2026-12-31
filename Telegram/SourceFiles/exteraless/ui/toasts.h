#pragma once

#include "ui/toast/toast.h"

namespace Exteraless::Ui {

void ShowToastWithAction(
	::Ui::Toast::Config &&config,
	const QString &buttonText,
	Fn<void()> callback);

} // namespace Exteraless::Ui
