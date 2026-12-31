// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/ui/settings/settings_general.h"

#include "lang_auto.h"
#include "exteraless/ui/settings/exteraless_builder.h"
#include "exteraless/ui/settings/settings_exteraless_utils.h"
#include "exteraless/ui/settings/settings_main.h"
#include "exteraless/exteraless_settings.h"
#include "base/platform/base_platform_info.h"
#include "base/weak_ptr.h"
#include "core/application.h"
#include "core/file_utilities.h"
#include "lang/lang_text_entity.h"
#include "platform/platform_translate_provider.h"
#include "settings/config_backup.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ui/boxes/confirm_box.h"
#include "ui/boxes/single_choice_box.h"
#include "ui/toast/toast.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"

#include <QtCore/QStandardPaths>

#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

namespace Settings {

using namespace Builder;
using namespace ExteralessBuilder;

namespace {

constexpr auto kNativeTranslateAboutDuration = 6 * crl::time(1000);

void ExportConfig(not_null<Window::SessionController*> controller) {
	const auto initial = QStandardPaths::writableLocation(
		QStandardPaths::DocumentsLocation) + u"/exteraless-config.json"_q;
	const auto weak = base::make_weak(controller);
	FileDialog::GetWritePath(
		Core::App().getFileDialogParent(),
		tr::lng_exteraless_ExportConfig(tr::now),
		u"Exteraless config (*.json)"_q,
		initial,
		[weak](QString &&path) {
			auto error = QString();
			const auto ok = ConfigBackup::SaveToFile(path, &error);
			if (!ok) {
				LOG(("Config export error: %1").arg(error));
			}
			if (const auto strong = weak.get()) {
				strong->showToast(ok
					? tr::lng_exteraless_ConfigExported(tr::now)
					: tr::lng_exteraless_ConfigExportFailed(tr::now));
			}
		});
}

void ImportConfig(not_null<Window::SessionController*> controller) {
	const auto weak = base::make_weak(controller);
	FileDialog::GetOpenPath(
		Core::App().getFileDialogParent(),
		tr::lng_exteraless_ImportConfig(tr::now),
		u"Exteraless config (*.json)"_q,
		[weak](FileDialog::OpenResult &&result) {
			if (result.paths.isEmpty()) {
				return;
			}
			const auto path = result.paths.front();
			const auto strong = weak.get();
			if (!strong) {
				return;
			}
			strong->show(Ui::MakeConfirmBox({
				.text = tr::lng_exteraless_ConfigImportConfirm(),
				.confirmed = [weak, path] {
					auto error = QString();
					const auto ok = ConfigBackup::LoadFromFile(path, &error);
					if (!ok) {
						LOG(("Config import error: %1").arg(error));
						if (const auto current = weak.get()) {
							current->showToast(
								tr::lng_exteraless_ConfigImportFailed(tr::now));
						}
						return;
					}
					Core::Restart();
				},
				.confirmText = tr::lng_exteraless_ImportConfig(),
				.cancelText = tr::lng_cancel(),
			}));
		});
}

void BuildTranslator(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_context_translate());

	const auto settings = &ExteralessSettings::getInstance();

	const auto options = std::vector{
		std::pair(TranslationProvider::Telegram, u"Telegram"_q),
		std::pair(TranslationProvider::Google, u"Google"_q),
		std::pair(TranslationProvider::Yandex, u"Yandex"_q),
		std::pair(TranslationProvider::Microsoft, u"Microsoft"_q),
	};
	const auto nativeAvailable = Platform::IsTranslateProviderAvailable();
	auto availableOptions = options;
	if (nativeAvailable) {
		availableOptions.push_back(std::pair(
			TranslationProvider::Native,
			[] {
				if constexpr (Platform::IsMac()) {
					return u"macOS"_q;
				} else if constexpr (Platform::IsWindows()) {
					return u"Windows"_q;
				} else {
					return u"Linux"_q;
				}
			}()));
	}
	auto optionLabels = std::vector<QString>();
	optionLabels.reserve(availableOptions.size());
	for (const auto &option : availableOptions) {
		optionLabels.push_back(option.second);
	}

	const auto getIndex = [=](TranslationProvider val) {
		const auto i = ranges::find(
			availableOptions,
			val,
			&std::pair<TranslationProvider, QString>::first);
		return (i != end(availableOptions))
			? int(i - begin(availableOptions))
			: 0;
	};

	auto currentVal = ExteralessSettings::getInstance().translationProviderValue()
		| rpl::map(getIndex)
		| rpl::map([=](int val) { return availableOptions[val].second; });

	const auto controller = builder.controller();
	const auto button = builder.addButton({
		.id = u"exteraless/translationProvider"_q,
		.title = tr::lng_exteraless_TranslationProvider(),
		.st = &st::settingsButtonNoIcon,
		.label = std::move(currentVal),
		.onClick = [=] {
			controller->show(Box([=](not_null<Ui::GenericBox*> box) {
				const auto save = [=](int index) {
					const auto option = availableOptions[index].first;
					ExteralessSettings::getInstance().setTranslationProvider(option);

					if constexpr (Platform::IsMac()) {
						if (option == TranslationProvider::Native) {
							controller->showToast(Ui::Toast::Config{
								.text = tr::lng_translate_settings_use_platform_mac_about(
									tr::now,
									tr::rich),
								.duration = kNativeTranslateAboutDuration,
							});
						}
					}
				};
				SingleChoiceBox(box, {
					.title = tr::lng_exteraless_TranslationProvider(),
					.options = optionLabels,
					.initialSelection = getIndex(
						settings->translationProvider()),
					.callback = save,
				});
			}));
		},
	});
	if (button) {
		exteraless.addBetaBadge(button);
	}
}

void BuildShowPeerId(SectionBuilder &builder) {
	const auto settings = &ExteralessSettings::getInstance();

	const auto options = std::vector{
		tr::lng_exteraless_SettingsShowID_Hide(tr::now),
		u"Telegram API"_q,
		u"Bot API"_q,
	};

	auto currentVal = ExteralessSettings::getInstance().showPeerIdValue()
		| rpl::map([=](PeerIdDisplay val) {
			return OptionAt(options, static_cast<int>(val));
		});

	const auto controller = builder.controller();
	builder.addButton({
		.id = u"exteraless/showPeerId"_q,
		.altIds = { u"exteraless/showIdAndDc"_q },
		.title = tr::lng_exteraless_SettingsShowID(),
		.st = &st::settingsButtonNoIcon,
		.label = std::move(currentVal),
		.onClick = [=] {
			controller->show(Box(
				[=](not_null<Ui::GenericBox*> box) {
					const auto save = [=](int index) {
						ExteralessSettings::getInstance().setShowPeerId(
							static_cast<PeerIdDisplay>(index));
					};
					SingleChoiceBox(box, {
						.title = tr::lng_exteraless_SettingsShowID(),
						.options = options,
						.initialSelection = static_cast<int>(settings->showPeerId()),
						.callback = save,
					});
				}));
		},
	});
}

void BuildQoLToggles(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	const auto settings = &ExteralessSettings::getInstance();

	BuildTranslator(builder, exteraless);
	exteraless.addSectionDivider();

	builder.addSubsectionTitle(tr::lng_exteraless_CategoryGeneral());

	const auto controller = builder.controller();
	exteraless.addToggle({
		.id = u"exteraless/disableStories"_q,
		.altIds = { u"exteraless/hideStories"_q },
		.title = tr::lng_exteraless_DisableStories(),
		.getter = [=] { return settings->disableStories(); },
		.setter = [=](bool enabled) {
			ExteralessSettings::getInstance().setDisableStories(enabled);
			ShowRestartPrompt(controller);
		},
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/disableOpenLinkWarning"_q,
		.title = tr::lng_exteraless_DisableOpenLinkWarning(),
		.getter = &ExteralessSettings::disableOpenLinkWarning,
		.setter = &ExteralessSettings::setDisableOpenLinkWarning,
	});

	exteraless.addCollapsibleToggle({
		.id = u"exteraless/similarChannels"_q,
		.title = tr::lng_exteraless_DisableSimilarChannels(),
		.checkboxes = {
			NestedEntry{
				tr::lng_exteraless_CollapseSimilarChannels(tr::now),
				[] { return ExteralessSettings::getInstance().collapseSimilarChannels(); },
				[](bool v) { ExteralessSettings::getInstance().setCollapseSimilarChannels(v); }
			},
			NestedEntry{
				tr::lng_exteraless_HideSimilarChannelsTab(tr::now),
				[] { return ExteralessSettings::getInstance().hideSimilarChannels(); },
				[](bool v) { ExteralessSettings::getInstance().setHideSimilarChannels(v); }
			}
		},
		.toggledWhenAll = true,
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/disableNotificationsDelay"_q,
		.title = tr::lng_exteraless_DisableNotificationsDelay(),
		.getter = &ExteralessSettings::disableNotificationsDelay,
		.setter = &ExteralessSettings::setDisableNotificationsDelay,
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/vimNavigation"_q,
		.title = tr::lng_exteraless_VimNavigation(),
		.getter = &ExteralessSettings::vimNavigation,
		.setter = &ExteralessSettings::setVimNavigation,
		.keywords = { u"vim"_q, u"keyboard"_q, u"navigation"_q, u"hjkl"_q },
	});

	exteraless.addSectionDivider();

	const auto zalgoButton = builder.addButton({
		.id = u"exteraless/filterZalgo"_q,
		.title = tr::lng_exteraless_FilterZalgo(),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(settings->filterZalgo()),
	});
	if (zalgoButton) {
		zalgoButton->toggledValue(
		) | rpl::filter([=](bool enabled) {
			return (enabled != settings->filterZalgo());
		}) | rpl::on_next([=](bool enabled) {
			ExteralessSettings::getInstance().setFilterZalgo(enabled);
			ShowRestartPrompt(controller);
		}, zalgoButton->lifetime());
		exteraless.addBetaBadge(zalgoButton);
	}

	exteraless.addSettingToggle({
		.id = u"exteraless/improveLinkPreviews"_q,
		.title = tr::lng_exteraless_ImproveLinkPreviews(),
		.getter = &ExteralessSettings::improveLinkPreviews,
		.setter = &ExteralessSettings::setImproveLinkPreviews,
	});
	exteraless.addCollapsibleToggle({
		.id = u"exteraless/confirmations"_q,
		.title = tr::lng_exteraless_ConfirmationsTitle(),
		.checkboxes = {
			NestedEntry{
				tr::lng_exteraless_StickerConfirmation(tr::now),
				[] { return ExteralessSettings::getInstance().stickerConfirmation(); },
				[](bool v) { ExteralessSettings::getInstance().setStickerConfirmation(v); }
			},
			NestedEntry{
				tr::lng_exteraless_GIFConfirmation(tr::now),
				[] { return ExteralessSettings::getInstance().gifConfirmation(); },
				[](bool v) { ExteralessSettings::getInstance().setGifConfirmation(v); }
			},
			NestedEntry{
				tr::lng_exteraless_VoiceConfirmation(tr::now),
				[] { return ExteralessSettings::getInstance().voiceConfirmation(); },
				[](bool v) { ExteralessSettings::getInstance().setVoiceConfirmation(v); }
			},
			NestedEntry{
				tr::lng_exteraless_RoundConfirmation(tr::now),
				[] { return ExteralessSettings::getInstance().roundConfirmation(); },
				[](bool v) { ExteralessSettings::getInstance().setRoundConfirmation(v); }
			}
		},
		.toggledWhenAll = false,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showMessageSeconds"_q,
		.altIds = { u"exteraless/formatTimeWithSeconds"_q },
		.title = tr::lng_exteraless_SettingsShowMessageSeconds(),
		.getter = &ExteralessSettings::showMessageSeconds,
		.setter = &ExteralessSettings::setShowMessageSeconds,
	});

	BuildShowPeerId(builder);

	exteraless.addSectionDivider();

	builder.addSubsectionTitle(rpl::single(u"Webview"_q));

	exteraless.addSettingToggle({
		.id = u"exteraless/spoofWebviewAsAndroid"_q,
		.title = tr::lng_exteraless_SettingsSpoofWebviewAsAndroid(),
		.getter = &ExteralessSettings::spoofWebviewAsAndroid,
		.setter = &ExteralessSettings::setSpoofWebviewAsAndroid,
	});

	exteraless.addCollapsibleToggle({
		.id = u"exteraless/biggerWindow"_q,
		.title = tr::lng_exteraless_SettingsBiggerWindow(),
		.checkboxes = {
			NestedEntry{
				tr::lng_exteraless_SettingsIncreaseWebviewHeight(tr::now),
				[] { return ExteralessSettings::getInstance().increaseWebviewHeight(); },
				[](bool v) { ExteralessSettings::getInstance().setIncreaseWebviewHeight(v); }
			},
			NestedEntry{
				tr::lng_exteraless_SettingsIncreaseWebviewWidth(tr::now),
				[] { return ExteralessSettings::getInstance().increaseWebviewWidth(); },
				[](bool v) { ExteralessSettings::getInstance().setIncreaseWebviewWidth(v); }
			}
		},
		.toggledWhenAll = false,
	});

	builder.addSubsectionTitle(tr::lng_exteraless_ConfigSection());
	builder.addButton({
		.id = u"exteraless/exportConfig"_q,
		.title = tr::lng_exteraless_ExportConfig(),
		.st = &st::settingsButtonNoIcon,
		.onClick = [=] { ExportConfig(controller); },
	});
	builder.addButton({
		.id = u"exteraless/importConfig"_q,
		.title = tr::lng_exteraless_ImportConfig(),
		.st = &st::settingsButtonNoIcon,
		.onClick = [=] { ImportConfig(controller); },
	});
}

const auto kMeta = BuildHelper({
	.id = ExteralessGeneral::Id(),
	.parentId = ExteralessMain::Id(),
	.title = &tr::lng_exteraless_CategoryGeneral,
	.icon = &st::menuIconShowAll,
}, [](SectionBuilder &builder) {
	auto exteraless = ExteralessSectionBuilder(builder);

	builder.addSkip();
	BuildQoLToggles(builder, exteraless);
	builder.addSkip();
});

} // namespace

rpl::producer<QString> ExteralessGeneral::title() {
	return tr::lng_exteraless_CategoryGeneral();
}

ExteralessGeneral::ExteralessGeneral(
		QWidget *parent,
		not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void ExteralessGeneral::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type ExteralessGeneralId() {
	return ExteralessGeneral::Id();
}

} // namespace Settings
