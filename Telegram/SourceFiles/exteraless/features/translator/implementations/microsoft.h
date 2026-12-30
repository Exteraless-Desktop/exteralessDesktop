// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include "exteraless/features/translator/implementations/base.h"

#include <QtCore/QObject>
#include <QtCore/QPointer>
#include <QtCore/QSet>
#include <QtCore/QString>

namespace Exteraless::Translator {

class MicrosoftTranslator final : public MultiThreadTranslator {
	Q_OBJECT

public:
	static MicrosoftTranslator &Instance();

	// all languages
	[[nodiscard]] QSet<QString> supportedLanguages() const override { return {}; }

	[[nodiscard]] QPointer<QNetworkReply> startSingleTranslation(
		const MultiThreadArgs &args) override;

private:
	explicit MicrosoftTranslator(QObject *parent = nullptr);

	QNetworkAccessManager _nam;

};

} // namespace Exteraless::Translator
