// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/exteraless_infra.h"

#include "exteraless/data/exteraless_database.h"
#include "exteraless/features/translator/exteraless_translator.h"
#include "exteraless/ui/exteraless_logo.h"
#include "exteraless/utils/rc_manager.h"
#include "exteraless/exteraless_lang.h"
#include "exteraless/exteraless_settings.h"
#include "exteraless/exteraless_ui_settings.h"
#include "exteraless/exteraless_worker.h"
#include "lang/lang_instance.h"
#include "ui/chat/chat_style_radius.h"

#ifdef Q_OS_WIN
#include "exteraless/utils/windows_utils.h"
#endif // Q_OS_WIN

namespace ExteralessInfra {
namespace {

void InitLang() {
	const auto id = Lang::GetInstance().id();
	const auto baseId = Lang::GetInstance().baseId();
	if (id.isEmpty()) {
		LOG(("Language is not loaded"));
		return;
	}
	ExteralessLanguage::init();
	ExteralessLanguage::currentInstance()->fetchLanguage(id, baseId);
}

void InitUiSettings() {
	const auto &settings = ExteralessSettings::getInstance();

	ExteralessUiSettings::setMonoFont(settings.monoFont());
	ExteralessUiSettings::setWideMultiplier(settings.wideMultiplier());
	ExteralessUiSettings::setMaterialSwitches(settings.materialSwitches());
	ExteralessUiSettings::setAvatarCorners(settings.avatarCorners());
	Ui::SetAppliedBubbleRadius(settings.messageBubbleRadius());
}

void InitDatabase() {
	ExteralessDatabase::initialize();
}

void InitWorker() {
	ExteralessWorker::initialize();
}

void InitRCManager() {
	RCManager::getInstance().start();
}

void InitTranslator() {
	Exteraless::Translator::TranslateManager::init();
}

void InitIcon() {
#ifdef Q_OS_WIN
	ExteralessAssets::loadAppIco();
	reloadAppIconFromTaskBar();
#endif
}

} // namespace

void init() {
	InitLang();
	InitDatabase();
	InitUiSettings();
	InitIcon();
	InitWorker();
	InitRCManager();
	InitTranslator();
}

} // namespace ExteralessInfra
