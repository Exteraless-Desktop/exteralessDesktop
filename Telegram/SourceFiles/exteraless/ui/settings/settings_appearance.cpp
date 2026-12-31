// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/ui/settings/settings_appearance.h"

#include "lang_auto.h"
#include "api/api_news_feed.h"
#include "exteraless/ui/boxes/font_selector.h"
#include "exteraless/ui/components/avatar_corners_preview.h"
#include "exteraless/ui/components/icon_picker.h"
#include "exteraless/ui/settings/exteraless_builder.h"
#include "exteraless/ui/settings/settings_exteraless_utils.h"
#include "exteraless/ui/settings/settings_main.h"
#include "exteraless/exteraless_settings.h"
#include "exteraless/exteraless_ui_settings.h"
#include "inline_bots/bot_attach_web_view.h"
#include "main/main_app_config.h"
#include "main/main_session.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/padding_wrap.h"
#include "ui/wrap/vertical_layout.h"
#include "ui/painter.h"
#include "window/window_session_controller.h"

#include "styles/style_exteraless_icons.h"
#include "styles/style_exteraless_styles.h"
#include "styles/style_dialogs.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "styles/style_wallet.h"

namespace Settings {

using namespace Builder;
using namespace ExteralessBuilder;

namespace {

bool HasDrawerBots(not_null<Window::SessionController*> controller) {
	// todo: maybe iterate through all accounts
	const auto bots = &controller->session().attachWebView();
	for (const auto &bot : bots->attachBots()) {
		if (!bot.inMainMenu || !bot.media) {
			continue;
		}
		return true;
	}
	return false;
}

void BuildAppIcon(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle({
		.id = u"exteraless/appIcon"_q,
		.title = tr::lng_exteraless_AppIconHeader(),
	});

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<IconPicker>(ctx.container),
			.margin = st::settingsButtonNoIcon.padding,
		};
	});

#if defined Q_OS_WIN || defined Q_OS_MAC
	builder.addDivider();
	builder.addSkip();
	exteraless.addSettingToggle({
		.id = u"exteraless/hideNotificationBadge"_q,
		.title = tr::lng_exteraless_HideNotificationBadge(),
		.getter = &ExteralessSettings::hideNotificationBadge,
		.setter = &ExteralessSettings::setHideNotificationBadge,
	});
	builder.addSkip();
	builder.addDividerText(tr::lng_exteraless_HideNotificationBadgeDescription());
	builder.addSkip();
#else // Q_OS_WIN || Q_OS_MAC
	builder.addDivider();
	builder.addSkip();
#endif // Q_OS_WIN || Q_OS_MAC
}

void BuildAvatarCorners(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	const auto settings = &ExteralessSettings::getInstance();
	const auto controller = builder.controller();

	const auto mapRadius = [](int val) {
		if (val == 0) {
			return tr::lng_exteraless_AvatarCornersSquare(tr::now).toUpper();
		} else if (val == ExteralessUiSettings::kMaxAvatarCorners) {
			return tr::lng_exteraless_AvatarCornersCircle(tr::now).toUpper();
		}
		return QString::number(val);
	};

	builder.add([=](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		const auto container = ctx.container;
		auto title = object_ptr<Ui::FlatLabel>(
			container,
			tr::lng_exteraless_AvatarCorners(),
			st::defaultSubsectionTitle);
		const auto titleRaw = title.data();

		const auto badge = Ui::CreateChild<Ui::PaddingWrap<Ui::FlatLabel>>(
			container,
			object_ptr<Ui::FlatLabel>(
				container,
				settings->avatarCornersValue() | rpl::map(mapRadius),
				st::settingsPremiumNewBadge),
			st::exteralessBetaBadgePadding);
		badge->show();
		badge->setAttribute(Qt::WA_TransparentForMouseEvents);
		badge->paintRequest() | rpl::on_next([=] {
			auto p = QPainter(badge);
			auto hq = PainterHighQualityEnabler(p);
			p.setPen(Qt::NoPen);
			p.setBrush(st::windowBgActive);
			const auto r = st::exteralessBetaBadgePadding.left();
			p.drawRoundedRect(badge->rect(), r, r);
		}, badge->lifetime());

		titleRaw->geometryValue() | rpl::on_next([=](QRect geometry) {
			badge->moveToLeft(
				geometry.x()
					+ titleRaw->textMaxWidth()
					+ st::settingsPremiumNewBadgePosition.x(),
				geometry.y()
					+ (geometry.height() - badge->height()) / 2);
		}, badge->lifetime());

		return {
			.widget = std::move(title),
			.margin = st::defaultSubsectionTitlePadding,
		};
	}, [] {
		return SearchEntry{
			.id = u"exteraless/avatarCorners"_q,
			.title = tr::lng_exteraless_AvatarCorners(tr::now),
		};
	});

	auto previewRaw = static_cast<AvatarCornersPreview*>(nullptr);
	builder.add([&](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		auto preview = object_ptr<AvatarCornersPreview>(
			ctx.container,
			controller);
		previewRaw = preview.data();
		const auto vMargin = st::settingsButtonNoIcon.padding
			- st::defaultDialogRow.padding;
		return {
			.widget = std::move(preview),
			.margin = QMargins(0, vMargin.top(), 0, vMargin.bottom()),
		};
	});

	exteraless.addSlider({
		.id = u"exteraless/avatarCornersSlider"_q,
		.title = rpl::single(QString()),
		.showTitle = false,
		.steps = ExteralessUiSettings::kMaxAvatarCorners + 1,
		.current = settings->avatarCorners(),
		.onChanged = [=](int val) {
			ExteralessSettings::getInstance().setAvatarCorners(val);
			if (previewRaw) {
				previewRaw->update();
			}
		},
		.onFinalChanged = [=](int val) {
			ExteralessSettings::getInstance().setAvatarCorners(val);
			ShowRestartPrompt(controller);
		},
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/singleCornerRadius"_q,
		.title = tr::lng_exteraless_SingleCornerRadius(),
		.getter = &ExteralessSettings::singleCornerRadius,
		.setter = &ExteralessSettings::setSingleCornerRadius,
	});

	builder.addSkip();
	builder.addDividerText(tr::lng_exteraless_SingleCornerRadiusDescription());
	builder.addSkip();
}

void BuildAppearance(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	const auto settings = &ExteralessSettings::getInstance();

	builder.addSubsectionTitle(tr::lng_exteraless_CategoryAppearance());

	exteraless.addSettingToggle({
		.id = u"exteraless/materialSwitches"_q,
		.altIds = { u"exteraless/newSwitchStyle"_q },
		.title = tr::lng_exteraless_MaterialSwitches(),
		.getter = &ExteralessSettings::materialSwitches,
		.setter = &ExteralessSettings::setMaterialSwitches,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/disableCustomBackgrounds"_q,
		.altIds = { u"exteraless/customThemes"_q },
		.title = tr::lng_exteraless_DisableCustomBackgrounds(),
		.getter = &ExteralessSettings::disableCustomBackgrounds,
		.setter = &ExteralessSettings::setDisableCustomBackgrounds,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/hidePremiumStatuses"_q,
		.title = tr::lng_exteraless_HidePremiumStatuses(),
		.getter = &ExteralessSettings::hidePremiumStatuses,
		.setter = &ExteralessSettings::setHidePremiumStatuses,
	});

	const auto controller = builder.controller();
	builder.addButton({
		.id = u"exteraless/monoFont"_q,
		.title = tr::lng_exteraless_MonospaceFont(),
		.st = &st::settingsButtonNoIcon,
		.label = rpl::combine(
			settings->monoFontValue(),
			tr::lng_exteraless_FontDefault()
		) | rpl::map([](const QString &font, const QString &fallback) {
			return font.isEmpty() ? fallback : font;
		}),
		.onClick = [=] {
			ExteralessUi::FontSelectorBox::Show(
				controller,
				[=](const QString &font) {
					ExteralessSettings::getInstance().setMonoFont(font);
				});
		},
	});

	exteraless.addSectionDivider();
}

void BuildChatFolders(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_exteraless_ChatFoldersHeader());

	exteraless.addSettingToggle({
		.id = u"exteraless/hideNotificationCounters"_q,
		.altIds = { u"exteraless/tabCounter"_q },
		.title = tr::lng_exteraless_HideNotificationCounters(),
		.getter = &ExteralessSettings::hideNotificationCounters,
		.setter = &ExteralessSettings::setHideNotificationCounters,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/hideAllChatsFolder"_q,
		.altIds = { u"exteraless/hideAllChats"_q },
		.title = tr::lng_exteraless_HideAllChats(),
		.getter = &ExteralessSettings::hideAllChatsFolder,
		.setter = &ExteralessSettings::setHideAllChatsFolder,
	});

	exteraless.addSectionDivider();
}

void BuildTrayElements(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_exteraless_TrayElementsHeader());

	exteraless.addSettingToggle({
		.id = u"exteraless/showGhostToggleInTray"_q,
		.title = tr::lng_exteraless_EnableGhostModeTray(),
		.getter = &ExteralessSettings::showGhostToggleInTray,
		.setter = &ExteralessSettings::setShowGhostToggleInTray,
	});

#if defined Q_OS_WIN || defined Q_OS_MAC
	exteraless.addSettingToggle({
		.id = u"exteraless/showStreamerToggleInTray"_q,
		.title = tr::lng_exteraless_EnableStreamerModeTray(),
		.getter = &ExteralessSettings::showStreamerToggleInTray,
		.setter = &ExteralessSettings::setShowStreamerToggleInTray,
	});
#endif // Q_OS_WIN || Q_OS_MAC

	exteraless.addSectionDivider();
}

void BuildDrawerElements(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_exteraless_DrawerElementsHeader());

	exteraless.addSettingToggle({
		.id = u"exteraless/showMyProfileInDrawer"_q,
		.title = tr::lng_menu_my_profile(),
		.getter = &ExteralessSettings::showMyProfileInDrawer,
		.setter = &ExteralessSettings::setShowMyProfileInDrawer,
		.icon = { &st::menuIconProfile },
	});

	const auto controller = builder.controller();
	if (controller && HasDrawerBots(controller)) {
		exteraless.addSettingToggle({
			.id = u"exteraless/showBotsInDrawer"_q,
			.title = tr::lng_filters_type_bots(),
			.getter = &ExteralessSettings::showBotsInDrawer,
			.setter = &ExteralessSettings::setShowBotsInDrawer,
			.icon = { &st::menuIconBot },
		});
	}

	exteraless.addSettingToggle({
		.id = u"exteraless/showNewGroupInDrawer"_q,
		.title = tr::lng_create_group_title(),
		.getter = &ExteralessSettings::showNewGroupInDrawer,
		.setter = &ExteralessSettings::setShowNewGroupInDrawer,
		.icon = { &st::menuIconGroups },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showNewChannelInDrawer"_q,
		.title = tr::lng_create_channel_title(),
		.getter = &ExteralessSettings::showNewChannelInDrawer,
		.setter = &ExteralessSettings::setShowNewChannelInDrawer,
		.icon = { &st::menuIconChannel },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showContactsInDrawer"_q,
		.title = tr::lng_menu_contacts(),
		.getter = &ExteralessSettings::showContactsInDrawer,
		.setter = &ExteralessSettings::setShowContactsInDrawer,
		.icon = { &st::menuIconUserShow },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showCallsInDrawer"_q,
		.title = tr::lng_menu_calls(),
		.getter = &ExteralessSettings::showCallsInDrawer,
		.setter = &ExteralessSettings::setShowCallsInDrawer,
		.icon = { &st::menuIconPhone },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showSavedMessagesInDrawer"_q,
		.title = tr::lng_saved_messages(),
		.getter = &ExteralessSettings::showSavedMessagesInDrawer,
		.setter = &ExteralessSettings::setShowSavedMessagesInDrawer,
		.icon = { &st::menuIconSavedMessages },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showLReadToggleInDrawer"_q,
		.title = tr::lng_exteraless_LReadMessages(),
		.getter = &ExteralessSettings::showLReadToggleInDrawer,
		.setter = &ExteralessSettings::setShowLReadToggleInDrawer,
		.icon = { &st::exteralessLReadMenuIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showSReadToggleInDrawer"_q,
		.title = tr::lng_exteraless_SReadMessages(),
		.getter = &ExteralessSettings::showSReadToggleInDrawer,
		.setter = &ExteralessSettings::setShowSReadToggleInDrawer,
		.icon = { &st::exteralessSReadMenuIcon },
	});
	if (controller && controller->session().appConfig().walletAvailable()) {
		exteraless.addSettingToggle({
			.id = u"exteraless/showMoneyInDrawer"_q,
			.title = tr::lng_wallet_menu(),
			.getter = &ExteralessSettings::showMoneyInDrawer,
			.setter = &ExteralessSettings::setShowMoneyInDrawer,
			.icon = { &st::walletMenuIcon },
		});
	}
	if (controller && Api::NewsAvailable(&controller->session())) {
		exteraless.addSettingToggle({
			.id = u"exteraless/showNewsInDrawer"_q,
			.title = tr::lng_menu_news(),
			.getter = &ExteralessSettings::showNewsInDrawer,
			.setter = &ExteralessSettings::setShowNewsInDrawer,
			.icon = { &st::menuIconNews },
		});
	}
	exteraless.addSettingToggle({
		.id = u"exteraless/showNightModeToggleInDrawer"_q,
		.title = tr::lng_menu_night_mode(),
		.getter = &ExteralessSettings::showNightModeToggleInDrawer,
		.setter = &ExteralessSettings::setShowNightModeToggleInDrawer,
		.icon = { &st::menuIconNightMode },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showGhostToggleInDrawer"_q,
		.title = tr::lng_exteraless_GhostModeToggle(),
		.getter = &ExteralessSettings::showGhostToggleInDrawer,
		.setter = &ExteralessSettings::setShowGhostToggleInDrawer,
		.icon = { &st::exteralessGhostIcon },
	});

#if defined Q_OS_WIN || defined Q_OS_MAC
	exteraless.addSettingToggle({
		.id = u"exteraless/showStreamerToggleInDrawer"_q,
		.title = tr::lng_exteraless_StreamerModeToggle(),
		.getter = &ExteralessSettings::showStreamerToggleInDrawer,
		.setter = &ExteralessSettings::setShowStreamerToggleInDrawer,
		.icon = { &st::exteralessStreamerModeMenuIcon },
	});
#endif // Q_OS_WIN || Q_OS_MAC

	builder.addSkip();
}

const auto kMeta = BuildHelper({
	.id = ExteralessAppearance::Id(),
	.parentId = ExteralessMain::Id(),
	.title = &tr::lng_exteraless_CategoryAppearance,
	.icon = &st::menuIconPalette,
}, [](SectionBuilder &builder) {
	auto exteraless = ExteralessSectionBuilder(builder);

	builder.addSkip();
	BuildAppIcon(builder, exteraless);
	BuildAvatarCorners(builder, exteraless);
	BuildAppearance(builder, exteraless);
	BuildChatFolders(builder, exteraless);
	BuildTrayElements(builder, exteraless);
	BuildDrawerElements(builder, exteraless);
	builder.addSkip();
});

} // namespace

rpl::producer<QString> ExteralessAppearance::title() {
	return tr::lng_exteraless_CategoryAppearance();
}

ExteralessAppearance::ExteralessAppearance(
		QWidget *parent,
		not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void ExteralessAppearance::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type ExteralessAppearanceId() {
	return ExteralessAppearance::Id();
}

} // namespace Settings
